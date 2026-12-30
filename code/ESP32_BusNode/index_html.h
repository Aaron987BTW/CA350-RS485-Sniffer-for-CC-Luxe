#pragma once
#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>CA350 / CC Luxe</title>
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{background:#0d0d0d;color:#ccc;font-family:monospace;font-size:13px}
#bar{background:#1a1a1a;padding:8px 14px;display:flex;align-items:center;gap:8px;border-bottom:1px solid #2a2a2a;flex-wrap:wrap}
#bar h2{color:#fff;font-size:.95rem;font-weight:500;margin-right:4px}
.pill{font-size:11px;padding:2px 8px;border-radius:4px;border:1px solid #333;color:#888;font-family:sans-serif}
.pill.ok{background:#0a1f0a;border-color:#0a0;color:#0f0}
.pill.err{background:#1f0a0a;border-color:#600;color:#f44}
.pill.warn{background:#1a1200;border-color:#660;color:#fa0}
#btns{margin-left:auto;display:flex;gap:6px}
button{background:#222;color:#aaa;border:1px solid #333;padding:3px 10px;border-radius:4px;cursor:pointer;font-size:12px;font-family:sans-serif}
button:hover{background:#2a2a2a;color:#fff}
#sensors{display:grid;grid-template-columns:repeat(auto-fit,minmax(104px,1fr));gap:8px;padding:10px 14px;border-bottom:1px solid #2a2a2a}
.card{background:#161616;border:1px solid #2a2a2a;border-radius:6px;padding:8px 10px}
.card.gu{border-color:#332a1a}
.card-label{font-size:10px;color:#555;margin-bottom:4px;font-family:sans-serif}
.card-val{font-size:19px;font-weight:500;color:#0f0}
.card-val.na{color:#333;font-size:14px}
.card-val.temp{color:#7df}
.card-val.fan{color:#fa0}
.card-val.lvl{color:#fff}
.card-val.on{color:#0f0}
.card-val.off{color:#555}
#tmprow{display:grid;grid-template-columns:repeat(auto-fit,minmax(88px,1fr));gap:6px;padding:0 14px 10px;border-bottom:1px solid #2a2a2a}
.tcard{background:#111;border:1px solid #1e1e1e;border-radius:5px;padding:5px 8px}
.tcard .card-label{font-size:9px;color:#4a4a4a}
.tcard .card-val{font-size:14px;color:#7df}
#filter-bar{padding:7px 14px;border-bottom:1px solid #2a2a2a;display:flex;flex-wrap:wrap;gap:5px;align-items:center}
#filter-bar span.lbl{font-family:sans-serif;font-size:11px;color:#555;margin-right:2px}
.cat-btn{font-family:sans-serif;font-size:11px;padding:2px 8px;border-radius:4px;border:1px solid #333;color:#666;cursor:pointer;user-select:none;background:transparent}
.cat-btn[data-state="both"]{border-color:#4af;color:#4af;background:#071520}
.cat-btn[data-state="off"]{border-color:#333;color:#333;background:transparent}
.cat-btn[data-key="ack"][data-state="both"]{color:#0a0;border-color:#0a0;background:#071520}
.fchk{display:none}
.flabel{font-family:sans-serif;font-size:11px;padding:2px 8px;border-radius:4px;border:1px solid #333;color:#666;cursor:pointer;user-select:none}
.fchk:checked+.flabel{border-color:#0a0;color:#0a0;background:#071207}
#cmd-row{padding:6px 14px;border-bottom:1px solid #2a2a2a;display:flex;flex-wrap:wrap;gap:4px;align-items:center}
#cmd-row span.lbl{font-family:sans-serif;font-size:11px;color:#555;margin-right:4px}
.cmd-btn{font-family:sans-serif;font-size:10px;padding:1px 7px;border-radius:4px;border:1px solid #2a2a2a;color:#444;cursor:pointer;user-select:none;background:transparent}
.cmd-btn[data-state="both"]{border-color:#666;color:#ccc;background:#1e1e1e}
.cmd-btn[data-state="off"]{border-color:#1a1a1a;color:#2a2a2a}
#tabs{display:flex;border-bottom:1px solid #2a2a2a;padding:0 14px}
.tab{font-size:12px;padding:6px 14px;cursor:pointer;border-bottom:2px solid transparent;color:#555;margin-bottom:-1px;font-family:sans-serif}
.tab.active{color:#ccc;border-bottom-color:#ccc}
#log{overflow-y:auto;padding:4px 0}
.row{display:grid;grid-template-columns:70px 34px 18px 132px 1fr;gap:6px;padding:3px 14px;border-bottom:1px solid #141414;align-items:start}
.row:hover{background:#111}
.ts{color:#444;font-size:11px}
.len{color:#444;font-size:11px;text-align:right}
.dir{font-size:11px;font-weight:bold}
.dir.tx{color:#4af}
.dir.rx{color:#fa0}
.cmd{font-size:11px;font-weight:500;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.cmd.ack{color:#0a0}.cmd.req{color:#4af}.cmd.res{color:#fa0}.cmd.unk{color:#444}
.data-cell{font-size:11px;word-break:break-all;line-height:1.6;color:#888}
.data-cell .kv{display:inline-block;margin-right:8px;white-space:nowrap}
.data-cell .k{color:#555}
.data-cell .v{color:#0f0}
.data-cell .v.temp{color:#7df}
.data-cell .v.fan{color:#fa0}
.data-cell .v.flag{color:#c8f}
.data-cell .v.gu{color:#8a7a55}
.hb{display:inline-block;padding:0 1px}
.h-start{color:#333}.h-cmd{color:#4af;font-weight:bold}.h-len{color:#666}
.h-data{color:#0f0}.h-chk{color:#fa0}.h-end{color:#333}.h-ack{color:#0a0;font-weight:bold}
#map{display:none;overflow-y:auto;padding:12px 14px;font-size:12px;line-height:1.65}
#map h3{font-family:sans-serif;font-size:13px;color:#fff;font-weight:500;margin:16px 0 6px}
#map h3:first-child{margin-top:0}
#map p{color:#777;margin-bottom:8px;max-width:70em}
#map code{color:#7df;background:#151515;padding:1px 4px;border-radius:3px}
#map table{border-collapse:collapse;width:100%;max-width:70em;margin-bottom:6px}
#map th{text-align:left;font-family:sans-serif;font-size:10px;color:#555;font-weight:400;padding:4px 8px 4px 0;border-bottom:1px solid #222}
#map td{padding:3px 8px 3px 0;border-bottom:1px solid #141414;vertical-align:top;color:#999}
#map td.f{color:#4af;white-space:nowrap}
#map td.b{color:#0f0;white-space:nowrap}
.ok-b{color:#0a0;font-family:sans-serif;font-size:10px;border:1px solid #0a0;border-radius:3px;padding:0 4px;white-space:nowrap}
.gu-b{color:#a80;font-family:sans-serif;font-size:10px;border:1px solid #660;border-radius:3px;padding:0 4px;white-space:nowrap}
</style>
</head><body>

<div id="bar">
  <h2>CA350 / CC Luxe</h2>
  <span class="pill err" id="ws-pill">disconnected</span>
  <span class="pill ok" id="heap-pill" style="display:none">heap: -</span>
  <div id="btns">
    <button onclick="togglePause()" id="btn-pause">pause</button>
    <button onclick="clearLog()">clear</button>
    <button onclick="exportLog()">export</button>
  </div>
</div>

<div id="sensors">
  <div class="card"><div class="card-label">Luftungsstufe</div><div class="card-val na lvl" id="s-lvl">-</div></div>
  <div class="card"><div class="card-label">Zuluft-Vent.</div><div class="card-val na fan" id="s-fan-s">-</div></div>
  <div class="card"><div class="card-label">Abluft-Vent.</div><div class="card-val na fan" id="s-fan-e">-</div></div>
  <div class="card"><div class="card-label">CC kalte Seite</div><div class="card-val na temp" id="s-cc-cold">-</div></div>
  <div class="card"><div class="card-label">CC heisse Seite</div><div class="card-val na temp" id="s-cc-hot">-</div></div>
  <div class="card"><div class="card-label">Kompressor</div><div class="card-val na" id="s-comp">-</div></div>
</div>

<div id="tmprow">
  <div class="tcard"><div class="card-label">Aussenluft</div><div class="card-val na" id="s-out">-</div></div>
  <div class="tcard"><div class="card-label">Zuluft</div><div class="card-val na" id="s-sup">-</div></div>
  <div class="tcard"><div class="card-label">Abluft</div><div class="card-val na" id="s-ext">-</div></div>
  <div class="tcard"><div class="card-label">Fortluft</div><div class="card-val na" id="s-exh">-</div></div>
  <div class="tcard"><div class="card-label">EWT</div><div class="card-val na" id="s-ewt">-</div></div>
</div>

<div id="control-bar" style="padding:7px 14px;border-bottom:1px solid #2a2a2a;display:flex;flex-wrap:wrap;gap:6px;align-items:center;background:#12100a">
  <span class="lbl" style="font-family:sans-serif;font-size:11px;color:#a80;margin-right:2px">Senden (00 A0):</span>
  <button onclick="sendLevel(1)" style="border-color:#553;color:#cb6">Stufe&nbsp;1</button>
  <button onclick="sendLevel(2)" style="border-color:#553;color:#cb6">Stufe&nbsp;2</button>
  <button onclick="sendLevel(3)" style="border-color:#553;color:#cb6">Stufe&nbsp;3</button>
  <span style="width:1px;height:18px;background:#2a2a2a;margin:0 4px"></span>
  <input id="raw-tx" placeholder="roh: 00 A0 04 0C 59" spellcheck="false"
    style="background:#161616;border:1px solid #333;color:#ccc;font-family:monospace;font-size:12px;padding:3px 8px;border-radius:4px;width:170px">
  <button onclick="sendRaw()" style="border-color:#553;color:#cb6">senden</button>
  <span id="tx-hint" style="font-family:sans-serif;font-size:10px;color:#555"></span>
</div>

<div id="filter-bar">
  <span class="lbl">Kategorien:</span>
  <button class="cat-btn" data-key="ack" data-state="off" onclick="toggleAck(this)">ACK</button>
  <button class="cat-btn" data-key="all" data-state="both" onclick="toggleReqRes(this)">Req + Res</button>
  <input class="fchk" type="checkbox" id="f-unk" checked>
  <label class="flabel" for="f-unk">Unbekannt</label>
</div>

<div id="cmd-row">
  <span class="lbl">Kommandos:</span>
  <div id="cmd-filters" style="display:flex;flex-wrap:wrap;gap:4px"></div>
  <button onclick="toggleAllCmds('both')" style="margin-left:6px;padding:2px 6px;font-size:10px">alle an</button>
  <button onclick="toggleAllCmds('off')" style="padding:2px 6px;font-size:10px">alle aus</button>
</div>

<div id="tabs">
  <div class="tab active" data-t="decoded" onclick="setTab('decoded')">decoded</div>
  <div class="tab" data-t="hex" onclick="setTab('hex')">raw hex</div>
  <div class="tab" data-t="map" onclick="setTab('map')">Byte-Karte</div>
</div>
<div id="log"></div>

<div id="map">
  <h3>Rahmen und Prufsumme</h3>
  <p>Jeder Frame lautet <code>07 F0 | cmd0 cmd1 len data... chk | 07 0F</code>. Ein einzelnes
  <code>07</code> in den Nutzdaten wird auf der Leitung verdoppelt, im Log steht es bereits entschachtelt.
  Die Prufsumme ist <code>(Summe uber cmd0, cmd1, len und alle Datenbytes + 0xAD) &amp; 0xFF</code>.
  Quittung ist <code>07 F3</code>. Antwortkommando ist immer Anfragekommando minus eins.</p>
  <p>Temperaturen sind durchgehend als <code>Grad C = Byte / 2 - 20</code> kodiert.
  Das ergibt bei allen gepruften Werten glatte Halbgrad-Schritte.</p>

  <h3>Luftungsstufe</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 91</td><td class="b">d0</td><td>Aktuelle Stufe: <code>02</code> = Stufe 1, <code>03</code> = Stufe 2, <code>04</code> = Stufe 3</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d0</td><td>Stufe setzen: <code>02</code> = Stufe 1, <code>83</code> = Stufe 2, <code>04</code> = Stufe 3</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d1</td><td>Statusbits, beobachtet <code>0C</code> und <code>0E</code>, unabhangig von der Stufe</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d2</td><td>Konstant <code>59</code>, als Temperatur 24,5 Grad, vermutlich Komfort-Sollwert</td><td><span class="gu-b">offen</span></td></tr>
  </table>
  <p>Nachgewiesen durch die Tastenfolge Stufe 2, 3, 2, 1, 2, 3 am CC Luxe: die Bytefolge
  <code>83 04 83 02 83 04</code> im Kommando <code>00 A0</code> deckt sich Schritt fur Schritt damit,
  und die Ruckmeldung in <code>00 91</code> zieht jeweils ein bis zehn Sekunden spater nach.
  <code>00 A0</code> ist als einziges Kommando ein reiner Schreibbefehl, es bekommt nur ein ACK und keine Datenantwort.
  Warum bei Stufe 2 zusatzlich Bit 7 gesetzt ist, geht aus den bisherigen Logs nicht hervor.</p>
  <p>Der CC Luxe wiederholt sein <code>00 A0</code> alle vier bis zwolf Sekunden. Ein abweichender
  Wert von hier wird also beim nachsten Turnus wieder uberschrieben.</p>

  <h3>ComfoCool</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 AA</td><td class="b">d2</td><td>Kompressor / heisse Seite, Temperatur</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d3</td><td>Kalte Seite, Temperatur</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d6</td><td>Kompressor lauft: <code>00</code> aus, <code>01</code> an</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d0</td><td>Konstant <code>FF</code></td><td><span class="gu-b">offen</span></td></tr>
  </table>
  <p>Bei stehendem Kompressor lagen beide Temperaturen dicht beieinander bei Raumtemperatur
  (26,0 und 24,5 Grad). Mit dem Umspringen von d6 auf <code>01</code> spreizten sie sich auf
  48,5 gegen 12,5 Grad und liefen weiter auseinander. Das identifiziert zugleich d6 als Statusbit.</p>

  <h3>Luftermessung</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 86</td><td class="b">d0</td><td>Zuluftventilator, Prozent</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 86</td><td class="b">d1</td><td>Abluftventilator, Prozent</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 86</td><td class="b">d2, d3</td><td>Laufen gegenlaufig zur Drehzahl, also Periodenwerte. Umrechnung in Umdrehungen noch offen</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 88</td><td class="b">d3 bis d6</td><td>Stufenvorgaben <code>0F 28 46 5A</code> = 15 / 40 / 70 / 90 Prozent</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 88</td><td class="b">d7 bis d10</td><td>Zweiter, identischer Satz Vorgaben fur den anderen Ventilator</td><td><span class="ok-b">belegt</span></td></tr>
  </table>
  <p>Die Prozentwerte in <code>00 86</code> treffen die Vorgaben aus <code>00 88</code> exakt:
  in Stufe 1 wurden 40 Prozent gemessen, in Stufe 2 genau 70 Prozent. Der Abluftventilator lauft
  dabei durchgehend rund funf Punkte niedriger als der Zuluftventilator.
  Die Bytes d2 und d3 bewegen sich genau gegenlaufig, in Stufe 1 auf 82 und 96, in Stufe 3 auf 40 und 44.</p>

  <h3>Querverweise zwischen Frames</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 AB</td><td class="b">d0 bis d2</td><td>Identisch mit <code>00 84</code> d3 bis d5, also Aussenluft, Abluft, Fortluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d4, d5</td><td>Identisch mit <code>00 86</code> d2, d3</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d7</td><td>Identisch mit <code>00 84</code> d2, also Zuluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d8</td><td>Konstant <code>8C</code>, als Temperatur 50 Grad</td><td><span class="gu-b">offen</span></td></tr>
  </table>
  <p>Der CC Luxe spiegelt in seiner Anfrage <code>00 AB</code> Messwerte, die er zuvor selbst
  uber <code>00 85</code> und <code>00 87</code> abgefragt hat. Das ist praktisch: es bestatigt
  unabhangig, dass die Bytepositionen in <code>00 84</code> und <code>00 86</code> richtig abgezahlt sind.</p>

  <h3>Temperaturen in 00 84</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 84</td><td class="b">d2</td><td>Zuluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d3</td><td>Aussenluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d4</td><td>Abluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d5</td><td>Fortluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d6</td><td>EWT</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d1, d7</td><td>Konstant <code>28</code> = 0 Grad, typisch fur nicht angeschlossene Fuhler</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d0, d8, d9</td><td>Konstant je Aufzeichnung, vermutlich Fuhler-Bitmaske und Status</td><td><span class="gu-b">offen</span></td></tr>
  </table>
  <p>Diese Zuordnung wurde am Gerat selbst mehrfach gegengepruft. Aus den Logs allein ware
  sie nicht zu entscheiden gewesen, weil dort alle funf Werte innerhalb eines Grades lagen.</p>
  <p>Zwei Beobachtungen decken sich damit: d3 und d6 tragen in jeder Aufzeichnung exakt
  denselben Wert, was zu einer Anlage ohne Erdwarmetauscher passt, bei der die EWT-Position
  die Aussentemperatur zuruckmeldet. Und die vom CC Luxe in <code>00 AB</code> gespiegelten
  Bytes erben die Benennung direkt, siehe Querverweise.</p>

  <h3>Frames ohne Deutung</h3>
  <p>Diese Antworten waren uber alle Aufzeichnungen hinweg unverandert, tragen also
  Konfiguration statt Messwerten: <code>00 8A</code> mit <code>00 50 00 0A 1E 00 00 0A 00 10</code>,
  <code>00 8F</code> mit <code>03 03 01 01 00 64 00 64 32 32</code>, <code>00 82</code> mit
  <code>03 14 03 14 01</code>, <code>00 AC</code> mit <code>14 00 00 00 00</code> und
  <code>00 AE</code> mit <code>46 00 00 00 00 00 00 00 00 00</code>. Sie andern sich vermutlich
  erst, wenn im Servicemenu des CC Luxe etwas verstellt wird.</p>
</div>

<script>
var MAX_ROWS = 200;

function setLogHeight() {
  var box = currentTab==='map' ? document.getElementById('map') : document.getElementById('log');
  var top = box.getBoundingClientRect().top;
  box.style.height = Math.max(window.innerHeight - top - 8, 120) + 'px';
}
window.addEventListener('resize', setLogHeight);

// Kommandopaare wie tatsaechlich auf dem Bus beobachtet.
// Antwort = Anfrage minus eins. [req, label, res|null]
var CMD_PAIRS = [
  ['0085','Temperaturen',    '0084'],
  ['0087','Lueftermessung',  '0086'],
  ['0089','Stufenvorgaben',  '0088'],
  ['008B','Parameter',       '008A'],
  ['0090','Konfiguration',   '008F'],
  ['0092','Luftungsstufe',   '0091'],
  ['00AB','ComfoCool',       '00AA'],
  ['00AD','Unbekannt AC',    '00AC'],
  ['00AF','Unbekannt AE',    '00AE'],
  ['0083','Eingaenge',       '0082'],
  ['00A0','Stufe setzen',    null   ]
];

var CMDS = {}, KEY_TO_PAIR = {};
CMD_PAIRS.forEach(function(p, idx) {
  CMDS[p[0]] = p[1] + (p[2] ? ' abrufen' : '');
  KEY_TO_PAIR[p[0]] = idx;
  if (p[2]) { CMDS[p[2]] = p[1]; KEY_TO_PAIR[p[2]] = idx; }
});

var pairState = {};
CMD_PAIRS.forEach(function(p, idx) { pairState[idx] = 'both'; });
var catAck = 'off', catReqRes = 'both';

function toggleAck(btn){ catAck = (catAck==='both')?'off':'both'; btn.dataset.state=catAck; rebuildLog(); }
function toggleReqRes(btn){ catReqRes = (catReqRes==='both')?'off':'both'; btn.dataset.state=catReqRes; rebuildLog(); }

var cmdFilterBar = document.getElementById('cmd-filters');
CMD_PAIRS.forEach(function(p, idx) {
  var btn = document.createElement('button');
  btn.className='cmd-btn'; btn.dataset.state='both'; btn.dataset.idx=idx;
  btn.title = p[0] + (p[2] ? ' / '+p[2] : ' (nur ACK)');
  btn.textContent = p[1];
  btn.onclick = function(){
    pairState[idx] = (pairState[idx]==='off') ? 'both' : 'off';
    btn.dataset.state = pairState[idx];
    rebuildLog();
  };
  cmdFilterBar.appendChild(btn);
});

function toggleAllCmds(state) {
  CMD_PAIRS.forEach(function(p, idx) {
    pairState[idx]=state;
    var b=cmdFilterBar.querySelector('[data-idx="'+idx+'"]');
    if(b) b.dataset.state=state;
  });
  rebuildLog();
}

// Echo-Deduplizierung
var DEDUP_MS=200, seenHex={};
function tsToMs(ts){ var p=ts.split(':'), sm=(p[1]||'0.0').split('.');
  return parseInt(p[0]||0)*60000+parseInt(sm[0]||0)*1000+parseInt(sm[1]||0); }
function cleanSeen(now){ Object.keys(seenHex).forEach(function(k){ if(now-seenHex[k].ms>DEDUP_MS) delete seenHex[k]; }); }
var rebuildPending=false;
function schedRebuild(){ if(!rebuildPending){rebuildPending=true;setTimeout(function(){rebuildPending=false;rebuildLog();},60);} }
function dedup(entry, idx){
  var now=tsToMs(entry.ts); cleanSeen(now);
  var k=entry.hex;
  if(seenHex[k]){
    var prev=seenHex[k];
    if(entry.dir==='rx'&&prev.dir==='tx') return true;
    if(entry.dir==='tx'&&prev.dir==='rx'){
      rawLog.splice(prev.logIndex,1);
      seenHex[k]={ms:now,dir:'tx',logIndex:idx};
      schedRebuild(); return false;
    }
  }
  seenHex[k]={ms:now,dir:entry.dir,logIndex:idx};
  return false;
}

// Temperatur: Grad C = Byte/2 - 20
function T(b){ return (b===0xFF||b===undefined) ? null : ((b/2)-20).toFixed(1)+'C'; }
function hx(b){ return '0x'+b.toString(16).padStart(2,'0').toUpperCase(); }
function kv(k,v,cls){ return '<span class="kv"><span class="k">'+k+':</span> <span class="v'+(cls?' '+cls:'')+'">'+v+'</span></span>'; }

// Stufenkodierung. 00 91 meldet 02/03/04, 00 A0 setzt 02/83/04.
var LEVEL_NAME = {1:'Abwesend',2:'Stufe 1',3:'Stufe 2',4:'Stufe 3'};
var A0_CODE    = {1:'02', 2:'83', 3:'04'};
function levelName(n){ return LEVEL_NAME[n] || ('? '+n); }

// Letzte vom CC Luxe gesendeten A0-Bytes 1 und 2, damit wir beim
// Senden seine aktuellen Werte spiegeln statt feste zu raten.
var lastA0 = ['0C','59'];

var DECODERS = {
  // Aktuelle Stufe. d0 belegt, Rest konstant null.
  '0091': function(d){
    var r='';
    if(d.length>0) r+=kv('Stufe', levelName(d[0])+' ('+hx(d[0])+')','flag');
    return r;
  },
  // Schreibbefehl Stufe. Bit 7 bei Stufe 2 ungeklaert.
  '00A0': function(d){
    var r='';
    if(d.length>0){
      r+=kv('setze', levelName(d[0]&0x0F)+' ('+hx(d[0])+')','flag');
      if(d[0]&0x80) r+=kv('Bit7','gesetzt','gu');
    }
    if(d.length>1) r+=kv('d1', hx(d[1]),'gu');
    if(d.length>2) r+=kv('d2', T(d[2])+' ?','gu');
    return r;
  },
  // ComfoCool. d2/d3/d6 belegt.
  '00AA': function(d){
    var r='';
    if(d.length>2) r+=kv('heiss', T(d[2]),'temp');
    if(d.length>3) r+=kv('kalt',  T(d[3]),'temp');
    if(d.length>6) r+=kv('Kompressor', d[6]?'an':'aus','flag');
    if(d.length>4 && d[4]) r+=kv('d4', hx(d[4]),'gu');
    return r;
  },
  // Lueftermessung. d0/d1 Prozent belegt, d2/d3 gegenlaeufig zur Drehzahl.
  '0086': function(d){
    var r='';
    if(d.length>0) r+=kv('Zuluft', d[0]+'%','fan');
    if(d.length>1) r+=kv('Abluft', d[1]+'%','fan');
    if(d.length>2) r+=kv('P-Zu', d[2]+'','gu');
    if(d.length>3) r+=kv('P-Ab', d[3]+'','gu');
    return r;
  },
  // Stufenvorgaben in Prozent, zwei identische Saetze.
  '0088': function(d){
    var r='';
    if(d.length>6) r+=kv('Abluft', d[3]+'/'+d[4]+'/'+d[5]+'/'+d[6]+'%','fan');
    if(d.length>10) r+=kv('Zuluft', d[7]+'/'+d[8]+'/'+d[9]+'/'+d[10]+'%','fan');
    return r;
  },
  // Temperaturen. Zuordnung am Geraet mehrfach nachgeprueft.
  '0084': function(d){
    var r='';
    if(d.length>2) r+=kv('Zuluft',   T(d[2]),'temp');
    if(d.length>3) r+=kv('Aussen',   T(d[3]),'temp');
    if(d.length>4) r+=kv('Abluft',   T(d[4]),'temp');
    if(d.length>5) r+=kv('Fortluft', T(d[5]),'temp');
    if(d.length>6 && d[6]!==0xFF) r+=kv('EWT', T(d[6]),'temp');
    return r;
  },
  // Anfrage des CC Luxe. Spiegelt Messwerte aus 0084 und 0086,
  // die Benennung folgt daher der dort gepruften Zuordnung.
  '00AB': function(d){
    var r='';
    if(d.length>0) r+=kv('Aussen',   T(d[0]),'temp');
    if(d.length>1) r+=kv('Abluft',   T(d[1]),'temp');
    if(d.length>2) r+=kv('Fortluft', T(d[2]),'temp');
    if(d.length>7) r+=kv('Zuluft',   T(d[7]),'temp');
    if(d.length>5) r+=kv('P', d[4]+'/'+d[5],'gu');
    return r;
  }
};

function updateSensors(cmdKey, d) {
  if (cmdKey==='0091' && d.length>0) setSensor('s-lvl', levelName(d[0]), 'lvl');
  if (cmdKey==='0086' && d.length>1) {
    setSensor('s-fan-s', d[0]+'%', 'fan');
    setSensor('s-fan-e', d[1]+'%', 'fan');
  }
  if (cmdKey==='00AA' && d.length>6) {
    setSensor('s-cc-hot',  T(d[2]), 'temp');
    setSensor('s-cc-cold', T(d[3]), 'temp');
    setSensor('s-comp', d[6]?'an':'aus', d[6]?'on':'off');
  }
  if (cmdKey==='0084' && d.length>5) {
    setSensor('s-sup', T(d[2]), '');
    setSensor('s-out', T(d[3]), '');
    setSensor('s-ext', T(d[4]), '');
    setSensor('s-exh', T(d[5]), '');
    if (d.length>6) setSensor('s-ewt', T(d[6]), '');
  }
  if (cmdKey==='00A0' && d.length>2) {
    lastA0 = [d[1].toString(16).padStart(2,'0').toUpperCase(),
              d[2].toString(16).padStart(2,'0').toUpperCase()];
  }
}

function setSensor(id, val, cls) {
  var el=document.getElementById(id); if(!el) return;
  if(!val){ el.textContent='-'; el.className='card-val na'; }
  else { el.textContent=val; el.className='card-val'+(cls?' '+cls:''); }
}

function formatHex(bytes, type) {
  if(type==='ack')
    return bytes.map(function(b){return '<span class="hb h-ack">'+b.toString(16).padStart(2,'0').toUpperCase()+'</span>';}).join(' ');
  if(type==='full'&&bytes.length>=7){
    var o='';
    o+='<span class="hb h-start">'+bytes[0].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-start">'+bytes[1].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-cmd">'+bytes[2].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-cmd">'+bytes[3].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-len">'+bytes[4].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    var n=bytes[4];
    for(var i=5;i<5+n&&i<bytes.length-3;i++)
      o+='<span class="hb h-data">'+bytes[i].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-chk">'+bytes[bytes.length-3].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-end">'+bytes[bytes.length-2].toString(16).padStart(2,'0').toUpperCase()+'</span> ';
    o+='<span class="hb h-end">'+bytes[bytes.length-1].toString(16).padStart(2,'0').toUpperCase()+'</span>';
    return o;
  }
  return bytes.map(function(b){return '<span class="hb h-data">'+b.toString(16).padStart(2,'0').toUpperCase()+'</span>';}).join(' ');
}

function passesFilter(obj) {
  if (obj.isAck) return catAck==='both';
  var bytes=obj.bytes;
  if (bytes.length>=7&&bytes[0]===0x07&&bytes[1]===0xF0) {
    var cmdKey=(bytes[2].toString(16).padStart(2,'0')+bytes[3].toString(16).padStart(2,'0')).toUpperCase();
    var pairIdx=KEY_TO_PAIR[cmdKey];
    if (pairIdx===undefined) return document.getElementById('f-unk').checked;
    if (catReqRes==='off') return false;
    return pairState[pairIdx]!=='off';
  }
  return document.getElementById('f-unk').checked;
}

function buildRow(obj) {
  var bytes=obj.bytes, dir=obj.dir;
  var cmdClass='unk', cmdLabel='?', cmdKey='', dataHtml='';

  if (obj.isAck) {
    cmdClass='ack'; cmdLabel='ACK';
    dataHtml = currentTab==='hex' ? formatHex(bytes,'ack')
             : '<span class="kv"><span class="v">Empfangsbestaetigung</span></span>';
  } else if (bytes.length>=7&&bytes[0]===0x07&&bytes[1]===0xF0) {
    cmdKey=(bytes[2].toString(16).padStart(2,'0')+bytes[3].toString(16).padStart(2,'0')).toUpperCase();
    var n=bytes[4];
    var data=bytes.slice(5,5+n);
    cmdLabel=CMDS[cmdKey]||('0x'+cmdKey);
    cmdClass=(dir==='tx')?'req':'res';
    updateSensors(cmdKey,data);

    if (currentTab==='hex') {
      dataHtml=formatHex(bytes,'full');
    } else {
      var dec=DECODERS[cmdKey];
      if (dec && data.length>0) {
        dataHtml=dec(data);
      } else if (data.length===0) {
        dataHtml='<span class="kv"><span class="v" style="color:#444">keine Daten</span></span>';
      } else {
        dataHtml=data.map(function(b,i){ return kv('d'+i, hx(b),'gu'); }).join('');
      }
    }
  } else {
    dataHtml = currentTab==='hex'
      ? bytes.map(function(b){return '<span class="hb h-data">'+b.toString(16).padStart(2,'0').toUpperCase()+'</span>';}).join(' ')
      : '<span class="kv"><span class="v" style="color:#444">unbekanntes Format</span></span>';
  }

  var row=document.createElement('div');
  row.className='row';
  row.innerHTML=
    '<span class="ts">'+obj.ts+'</span>'+
    '<span class="len">'+bytes.length+'B</span>'+
    '<span class="dir '+dir+'">'+(dir==='tx'?'&rarr;':'&larr;')+'</span>'+
    '<span class="cmd '+cmdClass+'">'+cmdLabel+'</span>'+
    '<span class="data-cell">'+dataHtml+'</span>';
  return row;
}

var paused=false, rawLog=[], currentTab='decoded';

function appendRow(obj) {
  if(currentTab==='map') return;
  if(!passesFilter(obj)) return;
  var log=document.getElementById('log');
  log.appendChild(buildRow(obj));
  while(log.children.length>MAX_ROWS) log.removeChild(log.firstChild);
  log.scrollTop=log.scrollHeight;
}

function rebuildLog() {
  if(currentTab==='map') return;
  var log=document.getElementById('log');
  log.innerHTML='';
  var filtered=rawLog.filter(function(o){ return passesFilter(o); });
  var start=Math.max(0,filtered.length-MAX_ROWS);
  for(var i=start;i<filtered.length;i++) log.appendChild(buildRow(filtered[i]));
  log.scrollTop=log.scrollHeight;
}

document.getElementById('f-unk').addEventListener('change', rebuildLog);

function setTab(t) {
  currentTab=t;
  document.querySelectorAll('.tab').forEach(function(el){ el.classList.toggle('active', el.dataset.t===t); });
  var isMap = (t==='map');
  document.getElementById('log').style.display = isMap ? 'none' : '';
  document.getElementById('map').style.display = isMap ? 'block' : 'none';
  if(!isMap) rebuildLog();
  setLogHeight();
}

var ws=new WebSocket('ws://'+location.hostname+':81');
ws.onopen=function(){
  document.getElementById('ws-pill').textContent='connected';
  document.getElementById('ws-pill').className='pill ok';
  document.getElementById('heap-pill').style.display='';
};
ws.onclose=function(){
  document.getElementById('ws-pill').textContent='disconnected';
  document.getElementById('ws-pill').className='pill err';
};
ws.onmessage=function(e){
  var obj; try{obj=JSON.parse(e.data);}catch(ex){return;}
  if(obj.type==='heap'){
    var kb=Math.round(obj.free/1024);
    var p=document.getElementById('heap-pill');
    p.textContent='heap: '+kb+'k';
    p.className=kb<20?'pill warn':'pill ok';
    return;
  }
  if(obj.type==='pkt'&&!paused){
    var bytes=(obj.hex.match(/.{1,2}/g)||[]).map(function(h){return parseInt(h,16);});
    var isAck=bytes.length===2&&bytes[0]===0x07&&bytes[1]===0xF3;
    var entry={ts:obj.ts,bytes:bytes,isAck:isAck,dir:obj.dir,hex:obj.hex};
    var logIndex=rawLog.length;
    if(dedup(entry,logIndex)) return;
    rawLog.push(entry);
    appendRow(entry);
  }
};

function togglePause(){
  paused=!paused;
  document.getElementById('btn-pause').textContent=paused?'resume':'pause';
}
function clearLog(){ document.getElementById('log').innerHTML=''; rawLog=[]; seenHex={}; }
function exportLog(){
  var txt=rawLog.map(function(o){
    return '['+o.ts+'] '+(o.dir==='tx'?'->':'<-')+' '+
      o.bytes.map(function(b){return b.toString(16).padStart(2,'0').toUpperCase();}).join(' ');
  }).join('\n');
  var a=document.createElement('a');
  a.href='data:text/plain,'+encodeURIComponent(txt);
  a.download='comfoair_'+Date.now()+'.txt'; a.click();
}

function txSend(str){
  if(!ws || ws.readyState!==1){ txHint('WS nicht verbunden'); return; }
  ws.send(str); txHint('gesendet: '+str);
}
// Spielt den aufgezeichneten 00 A0 Frame zurueck, mit den zuletzt vom
// CC Luxe gesendeten Bytes 1 und 2, damit nichts anderes mitverstellt wird.
function sendLevel(stufe){
  var code=A0_CODE[stufe];
  if(!code){ txHint('nur Stufe 1 bis 3'); return; }
  txSend('tx 00 A0 '+code+' '+lastA0[0]+' '+lastA0[1]);
}
function sendRaw(){
  var v=document.getElementById('raw-tx').value.trim();
  if(v.length<4){ txHint('mind. cmd0 cmd1, z.B. 00 A0 04 0C 59'); return; }
  txSend('tx '+v);
}
function txHint(t){
  var el=document.getElementById('tx-hint'); if(!el) return;
  el.textContent=t; setTimeout(function(){ if(el.textContent===t) el.textContent=''; },3000);
}

setLogHeight();
</script>
</body></html>
)rawliteral";
