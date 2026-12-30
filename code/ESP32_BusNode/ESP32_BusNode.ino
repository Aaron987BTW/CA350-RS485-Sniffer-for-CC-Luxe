// ─────────────────────────────────────────────────────────────────────────────
//  CA350 / CC-Luxe  –  ESP32 als aktiver RS485-Busknoten (Option A)
//  MAX3485 haengt parallel (dritter Knoten) am A/B-Bus zwischen CC Luxe & CA350.
//
//  Hardware: MAX3485-Modul MIT automatischer Flussrichtung (REALPOY, 4 Pins:
//  VCC TXD RXD GND + Schraubklemme GND B A). Kein DE/RE-Pin noetig — die
//  Umschaltung macht das Modul selbst. Eigene TX-Bytes erscheinen als Echo
//  auf RXD und werden nach dem Senden verworfen.
//
//  Unterschiede zum reinen Sniffer:
//   • EIN Half-Duplex-UART ueber MAX3485 (Auto-Direction, ohne DE/RE)
//   • sauberes Frame-Parsing inkl. 0x07-Entschachtelung  (07 07 → 07)
//   • Pruefsumme wird verifiziert:  (Σ(cmd0,cmd1,len,data…) + 0xAD) & 0xFF
//   • Richtung wird aus der Buspause abgeleitet (tx = Anfrage / rx = Antwort)
//   • Aktives Senden: korrekt geschachtelte + gepruefte Frames, nur in Buspausen
//
//  ⚠ SENDEN IST EXPERIMENTELL. Der CC Luxe ist Master. Wir spielen nur in die
//    langen Idle-Luecken (~900 ms/Zyklus) hinein. Kollisionsrisiko bleibt.
//    Default: nur Mithoeren. Senden erst nach bewusster Aktion im Web-UI.
// ─────────────────────────────────────────────────────────────────────────────
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <Update.h>
#include "index_html.h"
#include "config.h"

// ── Konfiguration ──────────────────────────────────────────────
const char* SSID     = STASSID;
const char* PASSWORD = STAPSK;


// MAX3485-Modul (Auto-Direction) an UART1
#define PIN_RX   17 // TXD -> RX on ESP
#define PIN_TX   16 // RXD -> TX on ESP

#define RS485_BAUD         9600
#define MAX_PACKET_LEN     512
#define FRAME_TIMEOUT_MS   15      // unfertiger Frame → verwerfen
#define TURN_GAP_MS        80      // Pause davor > 80 ms ⇒ neue Anfrage (Master/tx)
#define TX_IDLE_GUARD_MS   150     // so lange muss der Bus still sein, bevor wir senden
#define ACK_WINDOW_MS      120     // so lange ACKen wir die Antwort auf unsere Anfrage
#define HEAP_CHECK_MS      5000
#define HEAP_MIN_BYTES     20000

// ── Protokoll-Konstanten ───────────────────────────────────────
static const uint8_t SYM_ESC  = 0x07;   // Steuer-/Escape-Symbol
static const uint8_t SYM_START = 0xF0;   // 07 F0  = Frame-Start
static const uint8_t SYM_END   = 0x0F;   // 07 0F  = Frame-Ende
static const uint8_t SYM_ACK   = 0xF3;   // 07 F3  = ACK
static const uint8_t CHK_MAGIC = 0xAD;   // 173, Pruefsummen-Offset

// ── Globals ────────────────────────────────────────────────────
WebServer        httpServer(80);
WebSocketsServer wsServer(81);
HardwareSerial   rs485(1);

uint32_t lastHeapCheck = 0;

// RX-Parser
enum RxState { WAIT_START, IN_FRAME };
RxState  rxState  = WAIT_START;
bool     prev07   = false;
uint8_t  payload[MAX_PACKET_LEN];   // entschachtelte Nutzdaten: cmd0 cmd1 len data… chk
uint16_t payLen   = 0;
uint32_t lastByteMs   = 0;          // Zeit des zuletzt empfangenen Bytes
uint32_t curFrameGap  = 0;          // Buspause direkt vor dem aktuellen Frame

// aktives Senden
volatile bool txPending = false;
uint8_t  txCmd0, txCmd1, txData[32], txDataLen = 0;
uint32_t ackWindowUntil = 0;        // bis wann eine rx-Antwort von uns ge-ACKt wird

// ── kleine Helfer ──────────────────────────────────────────────
// Das Auto-Direction-Modul spiegelt eigene TX-Bytes als Echo auf RXD.
// Direkt nach flush() liegen sie schon im RX-FIFO — kurz warten und verwerfen.
// Die echte Antwort des CA350 kommt fruehestens ~10 ms spaeter.
static void discardEcho() {
  delay(3);
  while (rs485.available()) rs485.read();
}

void wsSendPacketHex(const char* dir, const uint8_t* bytes, uint16_t n) {
  String hex; hex.reserve(n * 2);
  for (uint16_t i = 0; i < n; i++) {
    if (bytes[i] < 0x10) hex += '0';
    hex += String(bytes[i], HEX);
  }
  hex.toUpperCase();
  uint32_t t = millis();
  char ts[12];
  snprintf(ts, sizeof(ts), "%02lu:%02lu.%03lu",
           (t/60000)%60, (t/1000)%60, t%1000);
  String json = "{\"type\":\"pkt\",\"dir\":\"" + String(dir) +
                "\",\"ts\":\""  + String(ts)  +
                "\",\"hex\":\"" + hex + "\"}";
  wsServer.broadcastTXT(json);
}

// vollstaendigen (entschachtelten) Frame ins Web-UI schieben:
//  Format wie erwartet:  07 F0 | cmd0 cmd1 len data… chk | 07 0F
void reportFrame(const char* dir) {
  if (payLen < 4) return;                    // cmd0 cmd1 len chk = min. 4
  uint8_t out[MAX_PACKET_LEN + 4];
  uint16_t n = 0;
  out[n++] = SYM_ESC; out[n++] = SYM_START;
  for (uint16_t i = 0; i < payLen; i++) out[n++] = payload[i];
  out[n++] = SYM_ESC; out[n++] = SYM_END;
  wsSendPacketHex(dir, out, n);
}

void reportAck(const char* dir) {
  uint8_t a[2] = { SYM_ESC, SYM_ACK };
  wsSendPacketHex(dir, a, 2);
}

bool checksumOk() {
  if (payLen < 4) return false;
  uint16_t sum = 0;
  for (uint16_t i = 0; i < payLen - 1; i++) sum += payload[i];   // ohne chk-Byte
  return ((uint8_t)((sum + CHK_MAGIC) & 0xFF)) == payload[payLen - 1];
}

// ── kompletten Frame abschliessen & auswerten ──────────────────
void finishFrame() {
  const char* dir = (curFrameGap > TURN_GAP_MS) ? "tx" : "rx";
  if (checksumOk()) {
    reportFrame(dir);
    // Antwort auf UNSERE Anfrage? → bestaetigen wie es der Master tut.
    if (strcmp(dir, "rx") == 0 && ackWindowUntil && millis() < ackWindowUntil) {
      sendRawAck();
      ackWindowUntil = 0;
    }
  } else {
    Serial.printf("CHK FAIL len=%u\n", payLen);
  }
}

// ── Byte-Stream-Parser mit 07-Entschachtelung ──────────────────
void handleByte(uint8_t b) {
  uint32_t now = millis();
  uint32_t gap = now - lastByteMs;
  lastByteMs = now;

  if (rxState == WAIT_START) {
    if (prev07) {
      prev07 = false;
      if      (b == SYM_START) { rxState = IN_FRAME; payLen = 0; }     // 07 F0
      else if (b == SYM_ACK)   {                                        // 07 F3
        const char* dir = (curFrameGap > TURN_GAP_MS) ? "tx" : "rx";
        reportAck(dir);
      }
      // 07 0F ohne Start o.ae. → ignorieren
    } else if (b == SYM_ESC) {
      prev07 = true;
      curFrameGap = gap;        // Pause direkt vor diesem (evtl.) Frame merken
    }
    return;
  }

  // IN_FRAME
  if (prev07) {
    prev07 = false;
    if      (b == SYM_ESC)   { if (payLen < MAX_PACKET_LEN) payload[payLen++] = SYM_ESC; } // 07 07 → 07
    else if (b == SYM_END)   { finishFrame(); rxState = WAIT_START; }                       // 07 0F
    else if (b == SYM_START) { payLen = 0; }                                                // Resync
    else if (b == SYM_ACK)   { const char* d=(curFrameGap>TURN_GAP_MS)?"tx":"rx"; reportAck(d); rxState = WAIT_START; }
    else                     { rxState = WAIT_START; }                                      // Protokollfehler
  } else if (b == SYM_ESC) {
    prev07 = true;
  } else {
    if (payLen < MAX_PACKET_LEN) payload[payLen++] = b;
  }
}

// ── Senden ─────────────────────────────────────────────────────
void sendRawAck() {
  uint8_t a[2] = { SYM_ESC, SYM_ACK };
  rs485.write(a, 2);
  rs485.flush();          // wartet bis alle Bytes den UART verlassen haben
  discardEcho();
  reportAck("tx");        // im Log sichtbar machen (unsere ACK)
}

// baut Frame mit Escaping + Pruefsumme und sendet ihn (Half-Duplex)
void sendCommand(uint8_t cmd0, uint8_t cmd1, const uint8_t* data, uint8_t len) {
  uint16_t sum = cmd0 + cmd1 + len;
  for (uint8_t i = 0; i < len; i++) sum += data[i];
  uint8_t chk = (uint8_t)((sum + CHK_MAGIC) & 0xFF);

  uint8_t wire[80]; uint16_t n = 0;
  wire[n++] = SYM_ESC; wire[n++] = SYM_START;
  auto emit = [&](uint8_t x){
    wire[n++] = x;
    if (x == SYM_ESC) wire[n++] = SYM_ESC;    // 07 verdoppeln
  };
  emit(cmd0); emit(cmd1); emit(len);
  for (uint8_t i = 0; i < len; i++) emit(data[i]);
  emit(chk);
  wire[n++] = SYM_ESC; wire[n++] = SYM_END;

  rs485.write(wire, n);
  rs485.flush();
  discardEcho();

  // fuer die Anzeige den entschachtelten Frame ins UI spiegeln
  payLen = 0;
  payload[payLen++]=cmd0; payload[payLen++]=cmd1; payload[payLen++]=len;
  for (uint8_t i=0;i<len;i++) payload[payLen++]=data[i];
  payload[payLen++]=chk;
  reportFrame("tx");

  ackWindowUntil = millis() + ACK_WINDOW_MS;   // die kommende Antwort bestaetigen wir
}

// ── WebSocket-Kommandos aus dem Browser ────────────────────────
//  "level N"        → 1..4  (00 99 0N)  ⚠ experimentell (Standard-ComfoAir-SetLevel)
//  "tx AA BB CC …"  → Rohkommando: cmd0 cmd1 [data…] (Hex, Leerzeichen egal)
uint8_t hexNibble(char c){
  if (c>='0'&&c<='9') return c-'0';
  if (c>='a'&&c<='f') return c-'a'+10;
  if (c>='A'&&c<='F') return c-'A'+10;
  return 0xFF;
}
void queueTxFromText(const String& msg) {
  String s = msg; s.trim();
  if (s.startsWith("level")) {
    int lvl = s.substring(5).toInt();
    if (lvl < 1) lvl = 1; if (lvl > 4) lvl = 4;
    txCmd0 = 0x00; txCmd1 = 0x99; txData[0] = (uint8_t)lvl; txDataLen = 1;
    txPending = true;
    Serial.printf("TX queued: SetLevel %d\n", lvl);
    return;
  }
  if (s.startsWith("tx")) s = s.substring(2);
  // Hex-Bytes einsammeln
  uint8_t bytes[34]; uint8_t bn = 0; int hi = -1;
  for (uint16_t i = 0; i < s.length() && bn < 34; i++) {
    uint8_t v = hexNibble(s[i]);
    if (v == 0xFF) { hi = -1; continue; }
    if (hi < 0) hi = v;
    else { bytes[bn++] = (uint8_t)((hi<<4)|v); hi = -1; }
  }
  if (bn < 2) return;                    // mind. cmd0 cmd1
  txCmd0 = bytes[0]; txCmd1 = bytes[1];
  txDataLen = bn - 2;
  for (uint8_t i = 0; i < txDataLen && i < 32; i++) txData[i] = bytes[2+i];
  txPending = true;
  Serial.printf("TX queued: %02X %02X + %u data\n", txCmd0, txCmd1, txDataLen);
}

// ── OTA-Seiten ─────────────────────────────────────────────────
const char* loginIndex =
  "<form name='loginForm'>"
  "<table width='20%' bgcolor='A09F9F' align='center'>"
  "<tr><td colspan=2><center><font size=4><b>ESP32 OTA Update</b></font></center><br></td></tr>"
  "<tr><td>Username:</td><td><input type='text' size=25 name='userid'><br></td></tr>"
  "<tr><td>Password:</td><td><input type='Password' size=25 name='pwd'><br></td></tr>"
  "<tr><td><input type='submit' onclick='check(this.form)' value='Login'></td></tr>"
  "</table></form>"
  "<script>function check(form){"
  "if(form.userid.value=='admin'&&form.pwd.value=='admin'){"
  "window.open('/serverIndex')}else{alert('Wrong credentials')}}"
  "</script>";

const char* serverIndex =
  "<script src='https://ajax.googleapis.com/ajax/libs/jquery/3.2.1/jquery.min.js'></script>"
  "<form method='POST' action='#' enctype='multipart/form-data' id='upload_form'>"
  "<input type='file' name='update'><input type='submit' value='Update'></form>"
  "<div id='prg'>progress: 0%</div>"
  "<script>$('form').submit(function(e){e.preventDefault();"
  "var data=new FormData($('#upload_form')[0]);"
  "$.ajax({url:'/update',type:'POST',data:data,contentType:false,processData:false,"
  "xhr:function(){var xhr=new window.XMLHttpRequest();"
  "xhr.upload.addEventListener('progress',function(evt){"
  "if(evt.lengthComputable)$('#prg').html('progress: '+Math.round(evt.loaded/evt.total*100)+'%');"
  "},false);return xhr;},"
  "success:function(){console.log('OK')},error:function(){}});});"
  "</script>";

// ── WLAN ───────────────────────────────────────────────────────
void reconnectWifi() {
  Serial.println("WiFi verloren - reconnect...");
  WiFi.disconnect();
  WiFi.begin(SSID, PASSWORD);
  uint32_t t = millis();
  while (WiFi.status() != WL_CONNECTED && millis()-t < 10000) delay(300);
  if (WiFi.status() != WL_CONNECTED) ESP.restart();
}

void sendHeap() {
  uint32_t freeHeap = ESP.getFreeHeap();
  wsServer.broadcastTXT("{\"type\":\"heap\",\"free\":" + String(freeHeap) + "}");
  if (freeHeap < HEAP_MIN_BYTES) {
    Serial.printf("HEAP KRITISCH: %u Bytes - Neustart\n", freeHeap);
    delay(200); ESP.restart();
  }
}

// ── Setup ──────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  Serial.printf("BusNode Startup. Free heap: %u\n", ESP.getFreeHeap());

  rs485.begin(RS485_BAUD, SERIAL_8N1, PIN_RX, PIN_TX);

  WiFi.begin(SSID, PASSWORD);
  Serial.print("WiFi...");
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print('.'); }
  Serial.println("\nIP: " + WiFi.localIP().toString());

  httpServer.on("/", []() { httpServer.send_P(200, "text/html", INDEX_HTML); });
  httpServer.on("/login", HTTP_GET, []() {
    httpServer.sendHeader("Connection", "close");
    httpServer.send(200, "text/html", loginIndex);
  });
  httpServer.on("/serverIndex", HTTP_GET, []() {
    httpServer.sendHeader("Connection", "close");
    httpServer.send(200, "text/html", serverIndex);
  });
  httpServer.on("/update", HTTP_POST,
    []() {
      httpServer.sendHeader("Connection", "close");
      httpServer.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
      ESP.restart();
    },
    []() {
      HTTPUpload& upload = httpServer.upload();
      if (upload.status == UPLOAD_FILE_START) {
        Serial.printf("OTA: %s\n", upload.filename.c_str());
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize)
          Update.printError(Serial);
      } else if (upload.status == UPLOAD_FILE_END) {
        if (Update.end(true)) Serial.printf("OTA OK: %u bytes\n", upload.totalSize);
        else Update.printError(Serial);
      }
    }
  );

  httpServer.begin();
  wsServer.begin();
  wsServer.onEvent([](uint8_t c, WStype_t t, uint8_t* p, size_t l) {
    if (t == WStype_TEXT) {
      String msg = String((char*)p).substring(0, l);
      queueTxFromText(msg);
    }
  });
}

// ── Loop ───────────────────────────────────────────────────────
void loop() {
  if (WiFi.status() != WL_CONNECTED) reconnectWifi();
  httpServer.handleClient();
  wsServer.loop();

  // eingehende Bytes parsen
  while (rs485.available()) handleByte((uint8_t)rs485.read());

  // unfertigen Frame nach Timeout verwerfen
  if (rxState == IN_FRAME && millis() - lastByteMs > FRAME_TIMEOUT_MS) {
    rxState = WAIT_START; prev07 = false; payLen = 0;
  }

  // aktives Senden: nur wenn Bus lange genug still ist
  if (txPending && rxState == WAIT_START && !prev07 &&
      (millis() - lastByteMs > TX_IDLE_GUARD_MS)) {
    txPending = false;
    sendCommand(txCmd0, txCmd1, txData, txDataLen);
  }

  uint32_t now = millis();
  if (now - lastHeapCheck > HEAP_CHECK_MS) { lastHeapCheck = now; sendHeap(); }
}
