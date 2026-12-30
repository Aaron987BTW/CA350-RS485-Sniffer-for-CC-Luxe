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
.card-val.lvl{color:#fff;font-size:14px;line-height:1.5}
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
.ab-b{color:#7df;font-family:sans-serif;font-size:10px;border:1px solid #357;border-radius:3px;padding:0 4px;white-space:nowrap}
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
  <div class="card"><div class="card-label">Lüftungsstufe</div><div class="card-val na lvl" id="s-lvl">-</div></div>
  <div class="card gu" title="Aus 00 A0 d1 Bit 5 abgeleitet, siehe Byte-Karte"><div class="card-label">Betriebsart (abgeleitet)</div><div class="card-val na lvl" id="s-auto">-</div></div>
  <div class="card"><div class="card-label">Lüfter-Modus</div><div class="card-val na lvl" id="s-mode">-</div></div>
  <div class="card"><div class="card-label">Zuluft-Vent.</div><div class="card-val na fan" id="s-fan-s">-</div></div>
  <div class="card"><div class="card-label">Abluft-Vent.</div><div class="card-val na fan" id="s-fan-e">-</div></div>
  <div class="card"><div class="card-label">CC kalte Seite</div><div class="card-val na temp" id="s-cc-cold">-</div></div>
  <div class="card"><div class="card-label">CC heiße Seite</div><div class="card-val na temp" id="s-cc-hot">-</div></div>
  <div class="card"><div class="card-label">Kompressor</div><div class="card-val na" id="s-comp">-</div></div>
  <div class="card"><div class="card-label">CC-Wunsch Luxe</div><div class="card-val na" id="s-ccreq">-</div></div>
  <div class="card"><div class="card-label">Bad-Boost</div><div class="card-val na" id="s-boost">-</div></div>
  <div class="card"><div class="card-label">Filter Restwochen</div><div class="card-val na lvl" id="s-filter">-</div></div>
</div>

<div id="tmprow">
  <div class="tcard"><div class="card-label">Außenluft (nach EWT)</div><div class="card-val na" id="s-out">-</div></div>
  <div class="tcard"><div class="card-label">Zuluft</div><div class="card-val na" id="s-sup">-</div></div>
  <div class="tcard"><div class="card-label">Abluft</div><div class="card-val na" id="s-ext">-</div></div>
  <div class="tcard"><div class="card-label">Fortluft</div><div class="card-val na" id="s-exh">-</div></div>
  <div class="tcard"><div class="card-label">EWT</div><div class="card-val na" id="s-ewt">-</div></div>
  <div class="tcard"><div class="card-label">Komfort-Sollwert</div><div class="card-val na" id="s-set">-</div></div>
  <div class="tcard" title="Aus 00 A0 d2 vermutet, nicht am Display bestätigt"><div class="card-label">Raum (vermutet)</div><div class="card-val na" id="s-room">-</div></div>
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
  <h3>Lesart</h3>
  <p><span class="ok-b">belegt</span> heißt am Display abgelesen oder in den Mitschnitten eindeutig nachgewiesen.
  <span class="ab-b">abgeleitet</span> heißt aus Mitschnitten erschlossen, am Gerät noch nicht gegengeprüft.
  <span class="gu-b">offen</span> heißt vermutet oder unbekannt. Bytes werden ab d0 gezählt.</p>

  <h3>Rahmen und Prüfsumme</h3>
  <p>Jeder Frame lautet <code>07 F0 | cmd0 cmd1 len data... chk | 07 0F</code>. Ein einzelnes
  <code>07</code> in den Nutzdaten wird auf der Leitung verdoppelt, im Log steht es bereits entschachtelt.
  Die Prüfsumme ist <code>(Summe über cmd0, cmd1, len und alle Datenbytes + 0xAD) &amp; 0xFF</code>.
  Quittung ist <code>07 F3</code>. Bei Abfragen ist das Antwortkommando das Anfragekommando minus eins.
  Schreibbefehle wie <code>00 A0</code>, <code>00 8D</code> und <code>00 8C</code> bekommen nur ein ACK.</p>
  <p>Temperaturen sind als <code>Grad C = Byte / 2 - 20</code> kodiert. <code>00</code> bedeutet
  nicht vorhanden oder nicht eingestellt und wird als Strich angezeigt.</p>

  <h3>Lüftungsstufe, Betriebsart und Lüfter-Modus</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 91</td><td class="b">d0</td><td>Aktuelle Stufe: <code>01</code> = A (Abwesend), <code>02</code> = 1, <code>03</code> = 2, <code>04</code> = 3</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 91</td><td class="b">d1 bis d9</td><td>Bisher immer <code>00</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d0 Bit 0 bis 3</td><td>Stufe, gleiche Kodierung wie <code>00 91</code></td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d0 Bit 7</td><td>Wechselbit: kippt bei jeder Stufenwahl von Hand, bleibt beim Wechsel auf Auto stehen</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d1 Bit 5</td><td>Betriebsart: gesetzt = Auto (Wochenprogramm), gelöscht = Hand</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d1 Bit 3, Bit 2</td><td>Lüfter-Modus: beide gesetzt = Zu- und Abluft, nur Bit 2 = nur Zuluft, nur Bit 3 = nur Abluft, keines = beide aus</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d1 Bit 1, Bit 0</td><td>Kurzzeitig nach einer Bedienung gesetzt, danach wieder gelöscht</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 A0</td><td class="b">d2</td><td>Temperatur, vermutlich Raumtemperatur am CC Luxe</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 99</td><td class="b">d0</td><td>Stufe setzen, <code>01</code> bis <code>04</code> wie oben. In den Mitschnitten nicht enthalten, laut Home-Assistant-Doku erfolgreich getestet</td><td><span class="ok-b">belegt</span></td></tr>
  </table>
  <p>Die Home-Assistant-Doku deutet Bit 7 in d0 als Auto-Flag. Dagegen spricht die Tastenfolge
  A, Auto, 1, Auto, 3, Auto, 3 im Mitschnitt: d0 lautet dabei <code>81 83 02 03 84 83 04</code>, d1 trägt Bit 5
  genau in den drei Auto-Schritten. Über alle Mitschnitte kippte Bit 7 bei neun von neun Stufenwahlen von Hand
  und bei keinem von sechs Wechseln auf Auto. Einmal kippte es zudem sechs Sekunden
  nach dem Verlassen von Auto bei gleicher Stufe. Das erklärt auch die ältere Folge <code>83 04 83 02 83 04</code>.</p>
  <p>Dieselbe Doku nennt d2 einen Tachowert. Vom CC Luxe selbst kommen aber nur Werte zwischen 23 und 27,5 Grad,
  unabhängig vom Tacho. Den Tacho schreibt die Home-Assistant-Bridge in ihre eigenen <code>00 A0</code>. Solche Frames
  werden im Log gekennzeichnet und verändern die Anzeigen für Betriebsart, Lüfter-Modus und Raum nicht.</p>
  <p>Der CC Luxe wiederholt sein <code>00 A0</code> etwa alle zehn Sekunden. Ein abweichender
  Wert von hier wird also beim nächsten Turnus wieder überschrieben.</p>

  <h3>ComfoCool</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 AA</td><td class="b">d2</td><td>Heiße Seite (Kondensator), Temperatur</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d3</td><td>Kalte Seite (Einblasluft), Temperatur</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d6 Bit 0</td><td>Kompressor läuft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d6 Bit 1</td><td>Kurz vor dem Anlauf gesehen (<code>02</code>, dann <code>01</code>). Laut Home-Assistant-Doku zählt <code>03</code> nicht als aktiv</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d7</td><td>Fast immer <code>00</code>, vereinzelt für Sekunden <code>08</code> oder <code>0E</code>. Kandidat für Störungsmeldungen</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 AA</td><td class="b">d0</td><td>Konstant <code>FF</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d3</td><td>Wunsch des CC Luxe: <code>01</code> = ComfoCool ein, <code>00</code> = aus</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d8</td><td>Zustandscode, gesehen <code>82 8C 96 A0 AA</code></td><td><span class="gu-b">offen</span></td></tr>
  </table>
  <p>Eingeschaltet heißt nicht, dass der Kompressor läuft: das entscheidet die Anlage anhand des Komfort-Sollwerts.
  In einem Mitschnitt stand d3 durchgehend auf <code>01</code>, der Kompressor blieb aus.</p>
  <p>Die Home-Assistant-Doku liest <code>82</code> in <code>00 AB</code> d8 als Sperre und <code>8C</code> als Freigabe.
  Im Mitschnitt springt der Wert ohne Bedienung im Sekundentakt zwischen beiden, die Deutung ist daher nicht gesichert.
  Mit <code>8C</code> sendet auch die Home-Assistant-Bridge ihren Aus-Befehl.</p>

  <h3>Lüftermessung und Stufenvorgaben</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 86</td><td class="b">d0, d1</td><td>Sollwert Zuluft und Abluft, Prozent</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 86</td><td class="b">d2, d3</td><td>Tacho Zuluft und Abluft als Periodenwert. Umrechnung vermutlich <code>U/min = 117187,5 / Byte</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 86</td><td class="b">d4</td><td>Bad-Boost: <code>41</code> = aktiv. Sonst <code>00</code> oder <code>04</code></td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 86</td><td class="b">d6</td><td>In älteren Mitschnitten <code>40</code>, später <code>00</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 86</td><td class="b">d8</td><td>Einmal <code>02</code> bei Störung EA2 (Enthalpiefühler), sonst <code>00</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 88</td><td class="b">d3 bis d6</td><td>Vorgaben Stufe A / 1 / 2 / 3, beobachtet 15 / 40 / 70 / 90 Prozent, vermutlich Zuluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 88</td><td class="b">d7 bis d10</td><td>Zweiter Satz für den anderen Ventilator, vermutlich Abluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 8C</td><td class="b">alle</td><td>Schreibt die Stufenvorgaben, Aufbau wie <code>00 88</code></td><td><span class="ab-b">abgeleitet</span></td></tr>
  </table>
  <p>Die Sollwerte in <code>00 86</code> treffen die Vorgaben aus <code>00 88</code>, je nach Mitschnitt liegt
  die Abluft um bis zu fünf Punkte niedriger. Bei nur Zuluft oder nur Abluft fällt der andere Sollwert auf 0.
  Da beide Vorgabensätze bisher gleich waren, ist ihre Zuordnung zu den Ventilatoren nicht entschieden.</p>

  <h3>Parameter und Komfort-Sollwert</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 8A</td><td class="b">d1</td><td>Komfort-Sollwert, Temperatur</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 8A</td><td class="b">d2</td><td>Dauer Bad-Boost. <code>1E</code> bei 30 Minuten, aber <code>1D</code> bei eingestellten 35 Minuten</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 8A</td><td class="b">d3, d4</td><td>Lange <code>0A 1E</code>, am 30.12.2026 <code>00 00</code>. Passt zu P25 und P26, Nachlauf Stufe 3 mit 10 und 30 Minuten</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 8A</td><td class="b">d7</td><td>Lange <code>0A</code>, am 30.12.2026 <code>00</code>. Bedeutung unbekannt</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 8A</td><td class="b">d9</td><td>Filterintervall in Wochen (P24)</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 8D</td><td class="b">alle</td><td>Schreibt die Parameter, Aufbau wie <code>00 8A</code></td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d6</td><td>Komfort-Sollwert in ganzen Grad, Nachkommastelle entfällt</td><td><span class="ok-b">belegt</span></td></tr>
  </table>
  <p>Die Home-Assistant-Doku deutet d3, d4 und d7 als Schwellen für Erdwärmetauscher und Frostschutz. Als Temperatur
  ergäben sie -15, -5 und -15 Grad, was außerhalb der einstellbaren Bereiche für den Erdwärmetauscher liegt.
  Die Werkseinstellungen der Zeitvorgaben passen dagegen genau. Die Werte werden daher roh angezeigt.</p>

  <h3>Temperaturen und Filter in 00 84</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 84</td><td class="b">d0</td><td>Restwochen bis zum Filterwechsel, zählt etwa alle 166 Stunden herunter</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d2</td><td>Zuluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d3</td><td>Außenluft, gemessen nach dem Erdwärmetauscher</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d4</td><td>Abluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d5</td><td>Fortluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d6</td><td>Erdwärmetauscher</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d1, d7</td><td>Konstant <code>28</code> = 0 Grad, typisch für nicht angeschlossene Fühler</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d8</td><td>Gesehen <code>00</code> und <code>04</code>. Kein Stufencode, denn der Wert folgt der Stufe nicht</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 84</td><td class="b">d9</td><td>Konstant <code>40</code></td><td><span class="gu-b">offen</span></td></tr>
  </table>
  <p>Die Temperaturzuordnung wurde am Gerät selbst mehrfach gegengeprüft. d3 und d6 tragen in jeder Aufzeichnung
  denselben Wert, weil der Außenluftfühler hinter dem Erdwärmetauscher sitzt.</p>
  <p>d0 kann kurzzeitig 0 melden. Fällig ist der Filterwechsel nur, wenn die 0 bestehen bleibt.
  Ein Bit für den Bypass ist bisher nicht gefunden, d0 ist es nicht.</p>

  <h3>Querverweise zwischen Frames</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 AB</td><td class="b">d0 bis d2</td><td>Identisch mit <code>00 84</code> d3 bis d5, also Außenluft, Abluft, Fortluft</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d4, d5</td><td>Identisch mit <code>00 86</code> d2, d3</td><td><span class="ok-b">belegt</span></td></tr>
  <tr><td class="f">00 AB</td><td class="b">d7</td><td>Identisch mit <code>00 84</code> d2, also Zuluft</td><td><span class="ok-b">belegt</span></td></tr>
  </table>
  <p>Der CC Luxe spiegelt in seiner Anfrage <code>00 AB</code> Messwerte, die er zuvor selbst
  über <code>00 85</code> und <code>00 87</code> abgefragt hat. Das bestätigt unabhängig, dass die
  Bytepositionen in <code>00 84</code> und <code>00 86</code> richtig abgezählt sind.</p>

  <h3>Weitere Kommandos</h3>
  <table><tr><th>Frame</th><th>Byte</th><th>Bedeutung</th><th>Status</th></tr>
  <tr><td class="f">00 82</td><td class="b">d0 bis d4</td><td>Eingänge, konstant <code>03 14 03 14 01</code>. Die Anfrage <code>00 83</code> trägt <code>03 07</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 8F</td><td class="b">d0 bis d9</td><td>Konstant <code>03 03 01 01 00 64 00 64 32 32</code>. Vermutung Betriebsstunden, bisher ohne Beleg</td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 AC</td><td class="b">d0</td><td>Erdwärmetauscher und Nachheizung, konstant <code>14 00 00 00 00</code></td><td><span class="gu-b">offen</span></td></tr>
  <tr><td class="f">00 AE</td><td class="b">d0</td><td>Modulkennung, konstant <code>46</code>, nur bei geöffnetem ComfoCool-Menü abgefragt</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 9B</td><td class="b"></td><td>Lebenszeichen des CC Luxe, wird nie beantwortet</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 C0, 00 C1</td><td class="b"></td><td>Lebenszeichen und Antwort darauf, laut Home-Assistant-Doku</td><td><span class="ab-b">abgeleitet</span></td></tr>
  <tr><td class="f">00 B1, 00 C8</td><td class="b"></td><td>Nur während Bedienungen am CC Luxe gesehen, <code>C8</code> mit <code>0F</code></td><td><span class="gu-b">offen</span></td></tr>
  </table>
</div>

<script>
var MAX_ROWS = 200;

function setLogHeight() {
  var box = currentTab==='map' ? document.getElementById('map') : document.getElementById('log');
  var top = box.getBoundingClientRect().top;
  box.style.height = Math.max(window.innerHeight - top - 8, 120) + 'px';
}
window.addEventListener('resize', setLogHeight);

// Kommandopaare wie auf dem Bus beobachtet: [req, label, res|null, reqLabel?]
// Bei Abfragen ist die Antwort = Anfrage minus eins. Schreibbefehle haben nur ein ACK.
var CMD_PAIRS = [
  ['0085','Temperaturen',    '0084'],
  ['0087','Lueftermessung',  '0086'],
  ['0089','Stufenvorgaben',  '0088'],
  ['008C','Vorgaben setzen', null   ],
  ['008B','Parameter',       '008A'],
  ['008D','Parameter setzen',null   ],
  ['0090','Status 8F',       '008F'],
  ['0092','Lueftungsstufe',  '0091'],
  ['00A0','Stufe/Modus setzen', null],
  ['0099','Stufe setzen',    null   ],
  ['00AB','ComfoCool',       '00AA', 'ComfoCool Abgleich'],
  ['00AD','EWT/Nachheizung', '00AC'],
  ['00AF','Modulkennung',    '00AE'],
  ['0083','Eingaenge',       '0082'],
  ['009B','Lebenszeichen 9B',null   ],
  ['00C0','Lebenszeichen C0','00C1', 'Lebenszeichen C0']
];

var CMDS = {}, KEY_TO_PAIR = {};
CMD_PAIRS.forEach(function(p, idx) {
  CMDS[p[0]] = p[3] || p[1] + (p[2] ? ' abrufen' : '');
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
  btn.title = p[0] + (p[2] ? ' / '+p[2] : ' (ohne Datenantwort)');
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

// Temperatur: Grad C = Byte/2 - 20. 00 und FF = nicht vorhanden.
function T(b){ return (b===0x00||b===0xFF||b===undefined) ? null : ((b/2)-20).toFixed(1)+'C'; }
function hx(b){ return '0x'+b.toString(16).padStart(2,'0').toUpperCase(); }
function kv(k,v,cls){ return '<span class="kv"><span class="k">'+k+':</span> <span class="v'+(cls?' '+cls:'')+'">'+(v===null?'-':v)+'</span></span>'; }

// Stufenkodierung, gleich in 00 91 d0 und 00 A0 d0 (Bit 0 bis 3).
var LEVEL_NAME = {1:'A (Abwesend)',2:'Stufe 1',3:'Stufe 2',4:'Stufe 3'};
// Zum Senden die aufgezeichneten Werte. Das gesetzte Bit 7 bei Stufe 2 ist
// vermutlich nur das Wechselbit und kein Teil der Stufe.
var A0_CODE    = {1:'02', 2:'83', 3:'04'};
function levelName(n){ return LEVEL_NAME[n] || ('? '+n); }

// 00 A0 d1: Bit 3 = Abluft, Bit 2 = Zuluft, Bit 5 = Auto (abgeleitet).
function fanMode(b){ return ['beide aus','nur Zuluft','nur Abluft','Zu+Abluft'][(b>>2)&3]; }
function isAuto(b){ return !!(b&0x20); }
// 00 AA d6: Bit 0 = Kompressor laeuft, mit Bit 1 zusammen nicht aktiv.
function compOn(b){ return (b&0x03)===0x01; }
// Tacho ist ein Periodenwert, Umrechnung ist Hypothese.
function rpm(b){ return b ? '~'+Math.round(117187.5/b)+'/min ?' : null; }

// Letzte vom CC Luxe gesendeten A0-Bytes 1 und 2, damit wir beim
// Senden seine aktuellen Werte spiegeln statt feste zu raten.
var lastA0 = ['0C','59'];

// Die Home-Assistant-Bridge sendet eigene 00 A0 und setzt in d2 den Tacho der
// Zuluft statt einer Temperatur ein. Daran wird sie erkannt, sonst wuerden ihre
// Frames die Anzeigen und lastA0 verfaelschen.
var tachoSeen = [];
function noteTacho(b){ if(b && tachoSeen[0]!==b) tachoSeen=[b].concat(tachoSeen).slice(0,2); }
function isBridgeA0(d){ return d.length>2 && tachoSeen.indexOf(d[2])>=0; }

function decLevels(d){            // 00 88 lesen, 00 8C schreiben
  var r='';
  if(d.length>6) r+=kv('Zuluft', d[3]+'/'+d[4]+'/'+d[5]+'/'+d[6]+'% ?','fan');
  if(d.length>10) r+=kv('Abluft', d[7]+'/'+d[8]+'/'+d[9]+'/'+d[10]+'% ?','fan');
  return r;
}
function decParams(d){            // 00 8A lesen, 00 8D schreiben
  var r='';
  if(d.length>1) r+=kv('Komfort-Soll', T(d[1]),'temp');
  if(d.length>9) r+=kv('Filterintervall', d[9]+' Wo.','flag');
  if(d.length>2) r+=kv('Boost-Dauer', d[2]+' min ?','gu');
  [0,3,4,5,6,7,8].forEach(function(i){ if(d.length>i && d[i]) r+=kv('d'+i, hx(d[i]),'gu'); });
  return r;
}

// Klasse 'gu' und ein Fragezeichen kennzeichnen unsichere Deutungen.
// Belege stehen in der Byte-Karte.
var DECODERS = {
  '0091': function(d){
    var r='';
    if(d.length>0) r+=kv('Stufe', levelName(d[0])+' ('+hx(d[0])+')','flag');
    for(var i=1;i<d.length;i++) if(d[i]) r+=kv('d'+i, hx(d[i]),'gu');
    return r;
  },
  '0099': function(d){ return kv('setze', levelName(d[0]),'flag'); },
  '00A0': function(d){
    var r='';
    if(d.length>0) r+=kv('setze', levelName(d[0]&0x0F)+' ('+hx(d[0])+')','flag');
    if(d.length>1){
      r+=kv('Modus', fanMode(d[1]),'flag');
      r+=kv('Betrieb', isAuto(d[1])?'Auto':'Hand','flag');
    }
    r+=kv('Wechselbit', d[0]>>7,'gu');
    if(d.length>1 && (d[1]&0x03)) r+=kv('Bedienung', hx(d[1]&0x03),'gu');
    if(isBridgeA0(d)) r+=kv('d2', hx(d[2])+' = Tacho, vermutlich Home Assistant','gu');
    else if(d.length>2) r+=kv('Raum', T(d[2])+' ?','gu');
    return r;
  },
  '00AA': function(d){
    var r='';
    if(d.length>2) r+=kv('heiss', T(d[2]),'temp');
    if(d.length>3) r+=kv('kalt',  T(d[3]),'temp');
    if(d.length>6){
      r+=kv('Kompressor', compOn(d[6])?'an':'aus','flag');
      if(d[6]>1) r+=kv('d6', hx(d[6]),'gu');
    }
    if(d.length>7 && d[7]) r+=kv('Stoercode?', hx(d[7]),'gu');
    if(d.length>4 && d[4]) r+=kv('d4', hx(d[4]),'gu');
    return r;
  },
  '0086': function(d){
    var r='';
    if(d.length>0) r+=kv('Zuluft', d[0]+'%','fan');
    if(d.length>1) r+=kv('Abluft', d[1]+'%','fan');
    if(d.length>2) r+=kv('n-Zu', rpm(d[2]),'gu');
    if(d.length>3) r+=kv('n-Ab', rpm(d[3]),'gu');
    if(d.length>4 && d[4]===0x41) r+=kv('Bad-Boost','aktiv','flag');
    if(d.length>8 && d[8]) r+=kv('Stoerung?', hx(d[8])+(d[8]===0x02?' EA2':''),'gu');
    return r;
  },
  '0088': decLevels,
  '008C': decLevels,
  '008A': decParams,
  '008D': decParams,
  '0084': function(d){
    var r='';
    if(d.length>2) r+=kv('Zuluft',   T(d[2]),'temp');
    if(d.length>3) r+=kv('Aussen',   T(d[3]),'temp');
    if(d.length>4) r+=kv('Abluft',   T(d[4]),'temp');
    if(d.length>5) r+=kv('Fortluft', T(d[5]),'temp');
    if(d.length>6 && d[6]!==0xFF) r+=kv('EWT', T(d[6]),'temp');
    if(d.length>0) r+=kv('Filter', d[0]+' Wo.','flag');
    if(d.length>8) r+=kv('d8', hx(d[8]),'gu');
    return r;
  },
  // Anfrage des CC Luxe: gespiegelte Messwerte, Sollwert und ComfoCool-Wunsch.
  '00AB': function(d){
    var r='';
    if(d.length>0) r+=kv('Aussen',   T(d[0]),'temp');
    if(d.length>1) r+=kv('Abluft',   T(d[1]),'temp');
    if(d.length>2) r+=kv('Fortluft', T(d[2]),'temp');
    if(d.length>7) r+=kv('Zuluft',   T(d[7]),'temp');
    if(d.length>3) r+=kv('CC-Wunsch', (d[3]&1)?'ein':'aus','flag');
    if(d.length>6) r+=kv('Soll', d[6]+'C','temp');
    if(d.length>5) r+=kv('Tacho', d[4]+'/'+d[5],'gu');
    if(d.length>8) r+=kv('d8', hx(d[8]),'gu');
    return r;
  }
};

function updateSensors(cmdKey, d) {
  if (cmdKey==='0086' && d.length>2) noteTacho(d[2]);
  if (cmdKey==='00AB' && d.length>4) noteTacho(d[4]);
  if (cmdKey==='0091' && d.length>0) setSensor('s-lvl', levelName(d[0]), 'lvl');
  if (cmdKey==='0086' && d.length>1) {
    setSensor('s-fan-s', d[0]+'%', 'fan');
    setSensor('s-fan-e', d[1]+'%', 'fan');
    if (d.length>4) setSensor('s-boost', d[4]===0x41?'aktiv':'aus', d[4]===0x41?'on':'off');
  }
  if (cmdKey==='00AA' && d.length>6) {
    setSensor('s-cc-hot',  T(d[2]), 'temp');
    setSensor('s-cc-cold', T(d[3]), 'temp');
    setSensor('s-comp', compOn(d[6])?'an':'aus', compOn(d[6])?'on':'off');
  }
  if (cmdKey==='0084' && d.length>5) {
    setSensor('s-sup', T(d[2]), '');
    setSensor('s-out', T(d[3]), '');
    setSensor('s-ext', T(d[4]), '');
    setSensor('s-exh', T(d[5]), '');
    if (d.length>6) setSensor('s-ewt', T(d[6]), '');
    setSensor('s-filter', d[0]+' Wo.', 'lvl');
  }
  // d8=8C mit d3=00 sendet auch die Bridge, der Wunsch bleibt dann unveraendert.
  if (cmdKey==='00AB' && d.length>8 && !(d[3]===0 && d[8]===0x8C)) setSensor('s-ccreq', (d[3]&1)?'ein':'aus', (d[3]&1)?'on':'off');
  if ((cmdKey==='008A' || cmdKey==='008D') && d.length>1) setSensor('s-set', T(d[1]), '');
  if (cmdKey==='00A0' && d.length>2 && !isBridgeA0(d)) {
    setSensor('s-auto', isAuto(d[1])?'Auto':'Hand', 'lvl');
    setSensor('s-mode', fanMode(d[1]), 'lvl');
    setSensor('s-room', T(d[2]), '');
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
