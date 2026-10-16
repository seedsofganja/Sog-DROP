#pragma once
#include <Arduino.h>

// Pagina web servita dall'ESP32 (http://192.168.4.1)
// Anteprima nel browser del PC, senza hardware: node tools/preview.js
const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="it"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>SOG-Drop</title>
<style>
:root{--bg:#f4f6f3;--card:#fff;--fg:#1c2620;--mut:#6b746d;--acc:#2f7d4a;--acc2:#e6f1e9;--err:#c0392b;--warn:#b7791f;--bd:#e2e7e1}
@media (prefers-color-scheme:dark){:root{--bg:#0f1411;--card:#171f19;--fg:#e4ebe5;--mut:#909c93;--acc:#5cbf7f;--acc2:#1d3124;--err:#e5675a;--warn:#e0a84a;--bd:#29342c}}
*{box-sizing:border-box}
body{margin:0;font:15px/1.45 system-ui,-apple-system,"Segoe UI",sans-serif;background:var(--bg);color:var(--fg);-webkit-tap-highlight-color:transparent}
header{background:var(--card);border-bottom:1px solid var(--bd)}
.hd{display:flex;align-items:center;gap:8px;max-width:900px;margin:auto;padding:12px 16px;font-size:17px}
.pill{margin-left:auto;font-size:12px;font-weight:600;padding:4px 10px;border-radius:99px;background:var(--acc2);color:var(--acc)}
.pill.run{background:var(--acc);color:#fff}
nav{position:sticky;top:0;z-index:1;background:var(--bg);padding:10px 16px 4px}
.seg{display:flex;gap:4px;max-width:868px;margin:auto;padding:4px;background:var(--bd);border-radius:12px}
nav button{flex:1;border:0;background:none;padding:8px 4px;border-radius:9px;color:var(--mut);font:inherit;font-weight:500;cursor:pointer}
nav button.on{background:var(--card);color:var(--fg);box-shadow:0 1px 3px rgba(0,0,0,.08)}
main{padding:8px 16px 24px;max-width:900px;margin:auto}
section{display:none}section.on{display:block}
.card{background:var(--card);border:1px solid var(--bd);border-radius:14px;padding:16px;margin-bottom:12px}
h3{margin:0 0 10px;font-size:12px;font-weight:600;letter-spacing:.06em;text-transform:uppercase;color:var(--mut)}
.row{display:flex;gap:8px;align-items:center;flex-wrap:wrap;margin:10px 0 0}
label{display:inline-flex;align-items:center;gap:6px}
.big{font-size:28px;font-weight:600;font-variant-numeric:tabular-nums}
.t1{font-size:17px;font-weight:600}.mut{color:var(--mut);font-size:13px}
.b{border:0;border-radius:10px;padding:10px 16px;background:var(--acc);color:#fff;font:inherit;font-weight:600;cursor:pointer}
.b:active{opacity:.8}.b2{background:var(--acc2);color:var(--acc)}.stop{background:var(--err);color:#fff}
.sm{padding:6px 12px;font-size:14px}
input,select{font:inherit;padding:7px 9px;border:1px solid var(--bd);border-radius:8px;background:var(--card);color:var(--fg);min-width:0}
input[type=number]{width:76px}input[type=checkbox]{width:18px;height:18px;accent-color:var(--acc);margin:0}
.kv{display:flex;justify-content:space-between;gap:12px;padding:8px 0;border-bottom:1px solid var(--bd)}.kv:last-child{border:0}
.kv span:first-child{color:var(--mut)}
.bar{height:8px;background:var(--bd);border-radius:99px;overflow:hidden;margin:6px 0 2px}
.bar i{display:block;height:100%;background:var(--acc);border-radius:inherit;transition:width .6s}
.al{padding:8px 10px;border-radius:8px;margin:6px 0;font-size:13px;border-left:3px solid var(--warn);background:rgba(214,158,46,.12)}
.al.e{border-color:var(--err);background:rgba(192,57,43,.1)}
.orow{display:flex;gap:8px;align-items:center;flex-wrap:wrap;padding:8px 0;border-bottom:1px solid var(--bd)}.orow:last-child{border:0}
.dot{width:8px;height:8px;border-radius:50%;background:var(--bd);flex:none}.dot.on{background:var(--acc);box-shadow:0 0 0 3px var(--acc2)}
.tw{overflow-x:auto;margin:0 -4px}table{border-collapse:collapse;font-size:14px}
td,th{padding:6px 4px;border-bottom:1px solid var(--bd);text-align:center;white-space:nowrap}
th{font-size:12px;font-weight:500;color:var(--mut)}td input[type=number]{width:62px}
pre{white-space:pre-wrap;font:12px/1.5 ui-monospace,Consolas,monospace;max-height:70vh;overflow:auto;margin:10px 0 0;padding:10px;background:var(--bg);border-radius:8px}
.ok{color:var(--acc);font-weight:600}.ko{color:var(--err);font-weight:600}
</style></head><body>
<header><div class="hd"><svg width="22" height="22" viewBox="0 0 24 24"><path d="M12 2.5C8 7.5 5.5 11 5.5 14.5a6.5 6.5 0 0 0 13 0C18.5 11 16 7.5 12 2.5z" fill="var(--acc)"/></svg>
<b>SOG-Drop</b><span id="hPh" class="pill">--</span></div></header>
<nav><div class="seg"><button data-t="st" class="on">Stato</button><button data-t="pl">Piano</button><button data-t="ma">Manuale</button><button data-t="lg">Registro</button></div></nav>
<main>
<section id="st" class="on">
 <div class="card"><h3>Orologio</h3><div class="big" id="time">--</div><div id="clockWarn" class="ko"></div>
  <div class="row"><button class="b b2 sm" onclick="syncTime()">Sincronizza ora dal telefono</button></div></div>
 <div class="card"><h3>Programma</h3><div id="sched"></div>
  <div class="row"><button class="b" onclick="runNow()">Irriga ora</button><button class="b b2" id="skipBtn" onclick="skip()">Salta prossima</button><button class="b stop" onclick="stopAll()">STOP</button></div></div>
 <div class="card"><h3>Impianto</h3><div id="plant"></div></div>
 <div class="card"><h3>Avvisi</h3><div id="alerts"></div>
  <div class="row"><button class="b b2 sm" onclick="post('/api/alerts/clear').then(load)">Cancella avvisi</button></div></div>
</section>

<section id="pl">
 <div class="card"><h3>Programmi salvati</h3>
  <div class="row" style="margin:0"><select id="libSel" style="flex:1"></select><button class="b b2 sm" onclick="libLoad()">Apri</button><button class="b b2 sm" onclick="libDel()">Elimina</button></div>
  <div class="row"><button class="b b2 sm" onclick="libSave()">Salva una copia del piano qui sotto</button><span id="libMsg" class="mut"></span></div>
  <div class="mut" style="margin-top:10px">"Apri" carica un programma nell'editor per guardarlo o modificarlo. Diventa quello in uso solo quando premi <b>Salva piano</b>. Una copia con lo stesso nome viene sovrascritta.</div></div>
 <div class="card"><h3>Piano di coltivazione</h3>
  <div class="row"><label>Nome <input id="pName" maxlength="30"></label><label><input type="checkbox" id="pActive"> Attivo</label></div>
  <div class="row"><label>Inizio <input type="date" id="pStart"></label><label>Ora irrigazione <input type="time" id="pTime"></label></div>
  <div class="row"><label>Fertilizzanti <select id="pNumF"><option>1</option><option>2</option><option>3</option><option>4</option><option>5</option></select></label></div>
  <div class="row" id="fNames"></div>
  <div class="row" id="plantsOn"></div>
 </div>
 <div class="card"><h3>Settimane</h3>
  <div class="mut">Litri per pianta nell'intera settimana, divisi tra i giorni spuntati. Fertilizzanti in ml per litro d'acqua.</div>
  <div class="tw"><table id="weeks"></table></div>
  <div class="row"><button class="b b2 sm" onclick="addWeek()">+ Aggiungi settimana</button></div></div>
 <div class="card"><h3>Riepilogo</h3><div id="summary"></div></div>
 <div class="row"><button class="b" onclick="savePlan()">Salva piano</button><span id="planMsg" class="mut"></span></div>
</section>

<section id="ma">
 <div class="card"><h3>Comandi manuali</h3><div class="mut">Disponibili solo quando non c'è un'irrigazione in corso.</div><div id="outs"></div>
  <div class="row"><button class="b stop" onclick="stopAll()">Spegni tutto</button></div></div>
 <div class="card"><h3>Bilancia</h3><div id="scaleInfo"></div>
  <div class="row"><button class="b b2 sm" onclick="tare()">1. Tara (vasca vuota)</button></div>
  <div class="row"><input type="number" id="calG" value="1000"> g <button class="b b2 sm" onclick="calScale()">2. Calibra con peso noto</button></div>
  <div class="mut" style="margin-top:10px">Svuota la vasca e premi Tara. Poi versa una quantità d'acqua pesata con una bilancia da cucina (es. 1000 g) e premi Calibra.</div></div>
 <div class="card"><h3>Calibrazione pompe fertilizzanti</h3>
  <div class="mut">Riempi prima il tubo. Metti l'uscita in un misurino, premi "Avvia 30 s", scrivi i ml raccolti e premi Salva.</div>
  <div id="fcal"></div>
  <div class="row"><label>Tempo di miscelazione <input type="number" id="mixS" min="0" max="120"> s</label><button class="b b2 sm" onclick="saveMix()">Salva</button></div></div>
</section>

<section id="lg"><div class="card"><h3>Registro</h3>
 <div class="row" style="margin:0"><button class="b b2 sm" onclick="loadLog()">Aggiorna</button><button class="b b2 sm" onclick="loadLog(1)">Registro precedente</button></div>
 <pre id="log"></pre></div></section>
</main>
<script>
const $=id=>document.getElementById(id);
const DAYS=['L','M','M','G','V','S','D'];
let S={},P=null,C=null,built=false;
document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>{
 document.querySelectorAll('nav button,section').forEach(e=>e.classList.remove('on'));
 b.classList.add('on');$(b.dataset.t).classList.add('on');if(b.dataset.t=='lg')loadLog()});
async function api(u,o){const r=await fetch(u,o);const j=await r.json().catch(()=>({}));if(!r.ok)throw new Error(j.error||r.status);return j}
const post=(u,b)=>api(u,{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(b||{})});
const fmt=(n,d=2)=>(+n).toFixed(d).replace('.',',');
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const popc=x=>{let c=0;for(;x;x>>=1)c+=x&1;return c};
const fail=e=>alert(e.message);
const kv=(k,v)=>`<div class="kv"><span>${k}</span><span>${v}</span></div>`;
const bar=f=>`<div class="bar"><i style="width:${Math.max(0,Math.min(100,f*100))}%"></i></div>`;

async function load(){
 try{S=await api('/api/status')}catch(e){$('time').textContent='Non connesso';$('hPh').textContent='offline';return}
 $('hPh').textContent=S.phase;$('hPh').className='pill'+(S.busy?' run':'');
 $('time').textContent=S.clockOk?S.time:'Ora non impostata';
 $('clockWarn').textContent=S.clockOk?'':'Imposta l\'ora: senza ora corretta le irrigazioni programmate non partono.';
 const s=S.schedule;let h='';
 if(!s.planActive)h='<div class="ko">Piano non attivo</div>';
 else{h=`<div class="t1">${esc(s.planName)}</div>`;
  if(s.week>0)h+=`<div class="mut">Settimana ${s.week} di ${s.numWeeks}</div>${bar(s.week/s.numWeeks)}`;
  else if(s.week==0)h+='<div class="mut">Il piano non è ancora iniziato</div>';
  else if(s.week<0)h+='<div class="ko">Piano terminato</div>';
  h+=s.next?`<div style="margin-top:8px">Prossima irrigazione <b>${s.next}</b> · ${fmt(s.nextL)} L per pianta</div>`:'<div class="mut" style="margin-top:8px">Nessuna irrigazione in programma</div>'}
 if(S.skipNext)h+='<div class="ko">La prossima irrigazione verrà saltata</div>';
 $('sched').innerHTML=h;$('skipBtn').textContent=S.skipNext?'Annulla salto':'Salta prossima';
 let p=kv('Fase',`<b>${S.phase}</b>`)
  +kv('Vasca',S.scaleOk?(S.scaleCal?`<b>${fmt(S.grams/1000)} L</b>`:'bilancia non calibrata'):'<span class="ko">bilancia non risponde</span>')
  +kv('Galleggiante',S.tankFull?'<span class="ko">LIVELLO MASSIMO</span>':'<span class="ok">ok</span>');
 if(S.cycle)p+=S.cycle.delivered.map((v,i)=>`<div style="padding:6px 0"><div class="kv" style="border:0;padding:0"><span>Pianta ${i+1}</span><span>${fmt(v)} / ${fmt(S.cycle.perPlantL)} L</span></div>${bar(v/S.cycle.perPlantL)}</div>`).join('');
 const on=S.outNames.filter((n,i)=>S.outputs[i]);
 p+=`<div class="mut" style="margin-top:6px">Uscite attive: ${on.length?on.join(', '):'nessuna'}</div>`;
 $('plant').innerHTML=p;
 $('alerts').innerHTML=S.alerts.length?S.alerts.map(a=>`<div class="al ${a.e?'e':''}"><b>${esc(a.t)}</b> ${esc(a.m)}</div>`).join(''):'<div class="mut">Nessun avviso</div>';
 if(!built){built=true;$('outs').innerHTML=S.outNames.map((n,i)=>`<div class="orow"><span class="dot" id="on${i}"></span><span style="flex:1">${esc(n)}</span><input type="number" id="os${i}" value="5" min="1" max="600"> s <button class="b b2 sm" onclick="manual(${i})">Avvia</button></div>`).join('')}
 S.outputs.forEach((v,i)=>{$('on'+i).className='dot'+(v?' on':'')});
 $('scaleInfo').innerHTML=kv('Lettura grezza',S.raw)+kv('Peso',S.scaleCal?fmt(S.grams,0)+' g':'non calibrata');
}
function syncTime(){post('/api/time',{epoch:Math.floor(Date.now()/1000)}).then(load).catch(fail)}
function runNow(){const l=prompt('Litri per pianta (vuoto = dose della settimana in corso)','');if(l===null)return;
 post('/api/run',l?{litres:parseFloat(l.replace(',','.'))}:{}).then(load).catch(fail)}
function skip(){post('/api/skip',{skip:!S.skipNext}).then(load).catch(fail)}
function stopAll(){post('/api/stop').then(load).catch(fail)}
function manual(i){post('/api/manual',{out:i,sec:+$('os'+i).value}).then(load).catch(fail)}

async function loadPlan(){P=await api('/api/plan');renderPlan()}
function perIrr(w){const n=popc(w.d);return n&&w.l>0?fmt(w.l/n):'—'}
function renderPlan(){
 $('pName').value=P.name;$('pActive').checked=P.active;$('pStart').value=P.start;$('pTime').value=P.time;$('pNumF').value=P.numFert;
 let h='';for(let i=0;i<P.numFert;i++)h+=`<label>F${i+1} <input data-fn="${i}" value="${esc(P.fertNames[i])}" maxlength="15" style="width:110px"></label>`;
 $('fNames').innerHTML=h;
 $('plantsOn').innerHTML='<span class="mut">Piante attive</span> '+P.plants.map((v,i)=>`<label><input type="checkbox" data-po="${i}" ${v?'checked':''}> ${i+1}</label>`).join(' ');
 const F=P.fertNames.slice(0,P.numFert);
 let t='<tr><th>Sett.</th><th>L/pianta</th>'+DAYS.map(d=>`<th>${d}</th>`).join('')+F.map(n=>`<th>${esc(n)}<br>ml/L</th>`).join('')+'<th>L per<br>irrig.</th><th></th></tr>';
 P.weeks.forEach((w,i)=>{t+=`<tr><td><b>${i+1}</b></td><td><input type="number" step="0.1" min="0" data-w="${i}" data-k="l" value="${w.l}"></td>`
  +DAYS.map((d,j)=>`<td><input type="checkbox" data-w="${i}" data-d="${j}" ${w.d>>j&1?'checked':''}></td>`).join('')
  +F.map((n,j)=>`<td><input type="number" step="0.1" min="0" data-w="${i}" data-f="${j}" value="${w.f[j]}"></td>`).join('')
  +`<td>${perIrr(w)}</td><td><button class="b b2 sm" onclick="dupWeek(${i})" title="Duplica">⧉</button> <button class="b b2 sm" onclick="delWeek(${i})" title="Elimina">✕</button></td></tr>`});
 $('weeks').innerHTML=t;summary();
}
function readPlan(){
 P.name=$('pName').value;P.active=$('pActive').checked;P.start=$('pStart').value;P.time=$('pTime').value;P.numFert=+$('pNumF').value;
 document.querySelectorAll('[data-fn]').forEach(e=>P.fertNames[+e.dataset.fn]=e.value);
 document.querySelectorAll('[data-po]').forEach(e=>P.plants[+e.dataset.po]=e.checked);
 document.querySelectorAll('[data-w]').forEach(e=>{const w=P.weeks[+e.dataset.w];
  if(e.dataset.k)w.l=parseFloat(e.value)||0;
  else if(e.dataset.d!==undefined){const b=1<<+e.dataset.d;w.d=e.checked?w.d|b:w.d&~b}
  else w.f[+e.dataset.f]=parseFloat(e.value)||0});
}
$('pl').addEventListener('change',()=>{readPlan();renderPlan()});
const copy=o=>JSON.parse(JSON.stringify(o));
function addWeek(){readPlan();if(P.weeks.length>=30)return;P.weeks.push(copy(P.weeks[P.weeks.length-1]));renderPlan()}
function dupWeek(i){readPlan();if(P.weeks.length>=30)return;P.weeks.splice(i+1,0,copy(P.weeks[i]));renderPlan()}
function delWeek(i){readPlan();if(P.weeks.length>1&&confirm('Eliminare la settimana '+(i+1)+'?')){P.weeks.splice(i,1);renderPlan()}}
function summary(){
 const np=P.plants.filter(x=>x).length,nf=P.numFert,s=S.schedule||{};
 const cur=s.week>0?s.week:(s.week<0?999:1);
 let tot=0,all=Array(nf).fill(0),rem=Array(nf).fill(0);
 P.weeks.forEach((w,i)=>{const L=w.l*np;tot+=L;for(let j=0;j<nf;j++){const m=w.f[j]*L;all[j]+=m;if(i+1>=cur)rem[j]+=m}});
 let h=kv('Acqua totale del piano',`<b>${fmt(tot,1)} L</b> (${np} piante)`)+'<table style="width:100%;margin-top:6px"><tr><th style="text-align:left">Fertilizzante</th><th>Intero piano</th><th>Da questa settimana</th></tr>';
 for(let j=0;j<nf;j++)h+=`<tr><td style="text-align:left">${esc(P.fertNames[j])}</td><td>${fmt(all[j],0)} ml</td><td>${fmt(rem[j],0)} ml</td></tr>`;
 h+='</table><div class="mut" style="margin-top:10px">Prima di partire, lascia nelle taniche almeno questa quantità di concentrato più una scorta: le pompe non devono pescare a vuoto.</div>';
 $('summary').innerHTML=h;
}
async function loadLib(){const r=await api('/api/plans');
 $('libSel').innerHTML=r.plans.length?r.plans.map(p=>`<option value="${p.slot}">${esc(p.name)} · ${p.weeks} sett.</option>`).join(''):'<option value="">Nessun programma salvato</option>'}
function libSave(){readPlan();post('/api/plans/save',P).then(()=>{$('libMsg').textContent='Copia salvata ✓';loadLib()}).catch(fail)}
function libLoad(){const s=$('libSel').value;if(s==='')return;
 api('/api/plans/get?slot='+s).then(p=>{P=p;renderPlan();$('libMsg').textContent=`Aperto "${p.name}": premi Salva piano per usarlo`}).catch(fail)}
function libDel(){const s=$('libSel').value;if(s===''||!confirm('Eliminare "'+$('libSel').selectedOptions[0].text+'" dall\'archivio?'))return;
 post('/api/plans/delete',{slot:+s}).then(()=>{$('libMsg').textContent='';loadLib()}).catch(fail)}
function savePlan(){readPlan();post('/api/plan',P).then(()=>{$('planMsg').textContent='Salvato ✓';load()}).catch(e=>$('planMsg').textContent='Errore: '+e.message)}

async function loadCalib(){C=await api('/api/calib');$('mixS').value=C.mixSeconds;
 $('fcal').innerHTML=C.fertMlPerSec.map((r,i)=>`<div class="orow"><span style="flex:1">${esc(P?P.fertNames[i]:'F'+(i+1))} · ${r>0?fmt(r,2)+' ml/s':'<span class="ko">non calibrata</span>'}</span>
 <button class="b b2 sm" onclick="fRun(${i})">Avvia 30 s</button><input type="number" id="fml${i}" placeholder="ml" step="0.1"><button class="b b2 sm" onclick="fSave(${i})">Salva</button></div>`).join('')}
function fRun(i){post('/api/manual',{out:S.fert0+i,sec:30}).then(load).catch(fail)}
function fSave(i){const ml=parseFloat($('fml'+i).value);if(!(ml>0))return alert('Inserisci i ml raccolti');C.fertMlPerSec[i]=ml/30;post('/api/calib',C).then(loadCalib).catch(fail)}
function saveMix(){C.mixSeconds=+$('mixS').value;post('/api/calib',C).then(loadCalib).catch(fail)}
function tare(){if(confirm('La vasca è completamente vuota?'))post('/api/tare').then(load).catch(fail)}
function calScale(){post('/api/scalecal',{grams:+$('calG').value}).then(load).catch(fail)}
async function loadLog(old){const r=await fetch('/api/log'+(old?'?old=1':''));const t=await r.text();$('log').textContent=t.split('\n').reverse().join('\n')}

load().finally(async()=>{await loadPlan().catch(()=>{});loadCalib().catch(()=>{});loadLib().catch(()=>{})});
setInterval(load,2000);
</script></body></html>)HTML";
