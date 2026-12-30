# ComfoAir CA350 / CC Luxe: RS485-Sniffer und Busknoten mit ESP32

Dieses Projekt liest die Kommunikation zwischen einer Zehnder/StorkAir ComfoAir CA350 und dem Bedienteil CC Luxe mit und zeigt sie dekodiert im Browser an. Der Busknoten kann außerdem **experimentell** Befehle senden, zum Beispiel die Lüftungsstufe umschalten.

> ⚠️ Inoffizielles Hobbyprojekt ohne Verbindung zum Hersteller. Das Protokoll wurde durch Mitschnitte erschlossen und ist nicht vollständig geklärt. Nutzung auf eigene Gefahr. Eingriffe in die Anlage können die Garantie berühren.

## Funktionen

- Live-Log aller Frames im Browser (dekodiert oder als Hex), mit Filtern und Export
- Anzeige von Lüftungsstufe, Ventilatoren, Temperaturen und ComfoCool-Status
- Byte-Karte im Web-UI, die belegte und offene Deutungen trennt
- Firmware-Update über WLAN (OTA)
- Nur Busknoten: Prüfsummenkontrolle, 07-Entschachtelung und Senden in Buspausen

## Dateien

| Datei | Inhalt |
|---|---|
| `ESP32_BusNode.ino` | Aktiver Busknoten über ein MAX3485-Modul |
| `ESP32_Sniffer.ino` | Passiver Mithörer mit zwei UARTs (je Richtung einer) |
| `index_html.h` | Web-Oberfläche, von beiden Sketches eingebunden |
| `comfoair_1780249537341.txt` | Beispielmitschnitt (ca. 14 Minuten) |

## Hardware

### Variante A: Busknoten

Benötigt werden ein ESP32 und ein MAX3485-Modul mit automatischer Flussrichtung (kein DE/RE-Pin). Das Modul hängt als dritter Teilnehmer parallel am A/B-Bus.

| MAX3485 | Anschluss |
|---|---|
| TXD | ESP32 GPIO 17 (RX) |
| RXD | ESP32 GPIO 16 (TX) |
| VCC | 3V3 |
| GND (Stiftleiste) | ESP32 GND |
| A / B / GND (Klemme) | A / B / GND des Busses |

Die Beschriftung TXD/RXD ist je nach Modul unterschiedlich. Kommt nichts an, die Belegung am Datenblatt prüfen.

## Installation

1. Arduino IDE mit dem **ESP32-Boardpaket** installieren.
2. Die Bibliothek **WebSockets** von Markus Sattler installieren (liefert `WebSocketsServer.h`).
3. Die Arduino IDE erwartet jeden Sketch in einem gleichnamigen Ordner:
   ```
   ESP32_BusNode/
     ESP32_BusNode.ino
     index_html.h
  ```
4. Eine Header-Datei 'config.h' erstellen 
   ```cpp
   #define STASSID  "DEIN_WLAN";
   #define STAPSK   "DEIN_PASSWORT";
   ```
5. Flashen und den seriellen Monitor mit 115200 Baud öffnen. Dort erscheint die IP-Adresse.
6. `http://<IP-Adresse>/` im Browser aufrufen.

Der Bus läuft mit **9600 Baud, 8N1**. Der WebSocket nutzt Port 81.

## Senden
Die Knöpfe **Stufe 1 bis 3** senden das Kommando `00 A0`. Im Feld für Rohbefehle wird `cmd0 cmd1 [Daten…]` in Hex eingegeben, zum Beispiel `00 A0 04 0C 59`. Länge, Prüfsumme und Rahmen ergänzt der ESP32 selbst.

Der Sketch versteht über den WebSocket zusätzlich `level N` (1 bis 4). Das nutzt `00 99` und ist ungetestet.

Zu beachten:

- Der CC Luxe ist Busmaster. Kollisionen sind trotz Wartezeit (150 ms Busruhe) möglich.
- Der CC Luxe wiederholt sein `00 A0` alle paar Sekunden und überschreibt damit die gesendete Stufe wieder.
- Im Sniffer haben die Sende-Knöpfe keine Wirkung.

## Protokoll

```
07 F0 | cmd0 cmd1 len daten... chk | 07 0F     Frame
07 F3                                          Quittung (ACK)
```

- **Prüfsumme:** `(cmd0 + cmd1 + len + Datenbytes + 0xAD) & 0xFF`
- **Byte-Stuffing:** Ein `07` in den Nutzdaten wird als `07 07` übertragen.
- **Antworten:** Antwortkommando = Anfragekommando minus 1
- **Temperaturen:** `°C = Byte / 2 - 20`

| Anfrage | Antwort | Inhalt |
|---|---|---|
| `00 83` | `00 82` | Eingänge |
| `00 85` | `00 84` | Temperaturen |
| `00 87` | `00 86` | Ventilatoren (%) |
| `00 89` | `00 88` | Stufenvorgaben |
| `00 8B` | `00 8A` | Parameter |
| `00 90` | `00 8F` | Konfiguration |
| `00 92` | `00 91` | Aktuelle Lüftungsstufe |
| `00 AB` | `00 AA` | ComfoCool |
| `00 AD` | `00 AC` | unbekannt |
| `00 AF` | `00 AE` | unbekannt |
| `00 A0` | nur ACK | Stufe setzen |

| Stufe | Meldung in `00 91` | Setzen mit `00 A0` |
|---|---|---|
| 1 | `02` | `02` |
| 2 | `03` | `83` |
| 3 | `04` | `04` |

Details zu den einzelnen Bytes stehen im Web-UI unter **Byte-Karte**.

## Sicherheit

**Das Gerät gehört nur in ein vertrauenswürdiges Netz und niemals per Portfreigabe ins Internet.**

- Der OTA-Login (`admin`/`admin`) wird nur im Browser geprüft. `/serverIndex` und `/update` sind ohne Anmeldung erreichbar.
- Weboberfläche und WebSocket haben keine Authentifizierung. Beim Busknoten kann jeder im Netz Befehle senden.
- Die OTA-Seite lädt jQuery von einem Google-CDN und braucht dafür Internetzugang im Browser.

## Offene Punkte

- [ ] Bedeutung von Bit 7 bei Stufe 2 in `00 A0`
- [ ] Umrechnung der Ventilator-Periodenwerte in Drehzahl
- [ ] Deutung der Konfigurationsframes
- [ ] Echte Authentifizierung für OTA und WebSocket

## Lizenz

Noch keine Lizenz festgelegt.
