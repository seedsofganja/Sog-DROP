// Anteprima della pagina web senza hardware.
// Uso: node tools/preview.js  ->  crea tools/anteprima.html da aprire nel browser.
// La pagina è quella vera di src/web_ui.h; le risposte dell'ESP32 sono simulate.
const fs = require('fs');
const path = require('path');

const src = fs.readFileSync(path.join(__dirname, '..', 'src', 'web_ui.h'), 'utf8');
const m = src.match(/R"HTML\(([\s\S]*?)\)HTML"/);
if (!m) throw new Error('INDEX_HTML non trovato in src/web_ui.h');

// ESP32 simulato: stessi endpoint e formati JSON di src/web.cpp
const mock = String.raw`<script>
(() => {
const NP = 3, NF = 5, MAXL = 4, RES = 0.3;
const names = ['Valvola rubinetto', 'Pompa ricircolo', 'Pompa pianta 1', 'Pompa pianta 2', 'Pompa pianta 3',
  'Fertilizzante 1', 'Fertilizzante 2', 'Fertilizzante 3', 'Fertilizzante 4', 'Fertilizzante 5'];
const iso = d => d.toISOString().slice(0, 10);
const wk = (l, d, f) => ({ l, d, f: [...f, 0, 0] });
const LUN = 0b0000001, LUN_GIO = 0b0001001;
// Piano "autunno 2026" incollato dall'utente. I giorni non si leggevano: un giorno a settimana, messo di lunedì.
const original = { active: true, name: 'autunno 2026', start: '2026-09-17', time: '09:30', numFert: 3,
  fertNames: ['Grow', 'Bloom+boost', 'cannazym+micro', 'Fert. 4', 'Fert. 5'], plants: [true, true, true],
  weeks: [wk(1, LUN, [0.5, 0, 0]), wk(1, LUN, [2, 0, 0.8]), wk(1, LUN, [3, 0, 1]), wk(1, LUN, [2, 2, 1]),
    wk(1, LUN, [1, 4, 1]), wk(1, LUN, [0, 5, 1]), wk(1, LUN, [0, 6, 1]), wk(1, LUN, [0, 5, 0]),
    wk(1, LUN, [0, 3, 0]), wk(1, 0, [0, 0, 0])] };
// Proposta a 3 taniche: Rhizotonic+Vega 1:1, Flores puro, Cannazym+Cannaboost+Bloombastic 5:2:2
const tanks = { active: true, name: 'autunno 2026 - 3 taniche', start: '2026-09-17', time: '09:30', numFert: 3,
  fertNames: ['Rhizo+Vega', 'Flores', 'Zym+Boost+Bloom', 'Fert. 4', 'Fert. 5'], plants: [true, true, true],
  weeks: [wk(1, LUN_GIO, [1, 0, 0]), wk(1, LUN_GIO, [4, 0, 0]), wk(1.5, LUN_GIO, [6, 0, 0]), wk(1.5, LUN_GIO, [4, 2, 2]),
    wk(2, LUN_GIO, [2, 3.5, 4.5]), wk(2, LUN_GIO, [0, 3.5, 4.5]), wk(2, LUN_GIO, [0, 3, 4.5]), wk(2, LUN_GIO, [0, 2.5, 4.5]),
    wk(2, LUN_GIO, [0, 1.5, 4.5]), wk(2, LUN_GIO, [0, 0, 0])] };
let calib = { scaleOffset: 0, scaleFactor: 21.4, fertMlPerSec: [0.85, 0.92, 0.8, 0, 0], mixSeconds: 20 };
// Piano attivo, archivio e calibrazione restano nel browser (localStorage), come nella memoria dell'ESP32
const saved = (k, v = 'v3') => { try { return JSON.parse(localStorage.getItem('sogdrop.' + v + '.' + k)); } catch (e) { return null; } };
const store = (k, v) => { try { localStorage.setItem('sogdrop.v3.' + k, JSON.stringify(v)); } catch (e) {} };
let plan = saved('plan') || tanks;
// archivio: posizione = slot, null = libero. La versione salvata in precedenza dall'utente, se c'è, sostituisce l'originale
let lib = saved('lib') || [tanks, saved('plan', 'v2') || original];
calib = saved('calib') || saved('calib', 'v2') || calib;
const out = Array(10).fill(false), outEnd = Array(10).fill(0);
let grams = 310, skipNext = false, lastDone = '', cyc = null;
const now = () => new Date();
const ts = d => iso(new Date(d - d.getTimezoneOffset() * 60000)) + ' ' + d.toTimeString().slice(0, 5);
let alerts = [{ t: ts(new Date(Date.now() - 864e5)), m: 'Fertilizzante 2 non calibrato: saltato', e: true }];
let log = [];
const L = (lv, msg, al) => { const t = ts(now()); log.push(t + ' ' + lv + ' ' + msg); if (al) alerts.unshift({ t, m: msg, e: lv == 'ERROR' }); };
L('INFO', 'Avvio sistema'); L('INFO', 'Piano "autunno 2026 - 3 taniche" salvato (10 settimane, attivo)');

function weekOf(d) {
  const s = new Date(plan.start + 'T00:00'), day = new Date(d.getFullYear(), d.getMonth(), d.getDate());
  const n = Math.round((day - s) / 864e5);
  if (n < 0) return 0;
  const w = Math.floor(n / 7) + 1;
  return w > plan.weeks.length ? -1 : w;
}
const perIrr = w => { if (w < 1) return 0; const x = plan.weeks[w - 1]; let c = 0; for (let b = x.d; b; b >>= 1) c += b & 1; return c ? x.l / c : 0; };
const isDay = (d, w) => w >= 1 && (plan.weeks[w - 1].d >> ((d.getDay() + 6) % 7)) & 1;
function schedule() {
  const n = now(), w = weekOf(n), o = { planActive: plan.active, planName: plan.name, numWeeks: plan.weeks.length, week: w };
  if (!plan.active) return o;
  for (let k = 0; k < 210; k++) {
    const d = new Date(n.getFullYear(), n.getMonth(), n.getDate() + k), wd = weekOf(d);
    if (wd < 0) break;
    if (!isDay(d, wd) || perIrr(wd) <= 0) continue;
    if (k == 0 && lastDone == iso(n)) continue;
    o.next = d.toLocaleDateString('it-IT', { day: '2-digit', month: '2-digit', year: 'numeric' }) + ' ' + plan.time;
    o.nextL = perIrr(wd);
    break;
  }
  return o;
}

// Ciclo accelerato: riempimento, un fertilizzante alla volta con miscelazione, poi pianta per pianta
function startCycle(litres, recipe) {
  const plants = plan.plants.map((on, i) => on ? i : -1).filter(i => i >= 0);
  cyc = { litres, recipe, plants, deliv: Array(NP).fill(0), steps: [] };
  L('INFO', 'Avvio irrigazione (manuale): ' + litres.toFixed(2) + ' L per pianta');
  batch();
}
function batch() {
  const rem = Math.max(0, ...cyc.plants.map(i => cyc.litres - cyc.deliv[i]));
  if (rem < 0.01) return finish();
  const per = Math.min(rem, (MAXL - RES) / cyc.plants.length);
  const s = cyc.steps;
  s.push({ ph: 'riempimento', o: 0, to: RES * 1000 + per * cyc.plants.length * 1000 });
  cyc.recipe.forEach((r, f) => { if (r > 0 && f < plan.numFert) s.push({ ph: 'dosaggio fertilizzanti', o: 5 + f, t: 6 }, { ph: 'miscelazione', o: 1, t: 4 }); });
  cyc.plants.forEach(p => s.push({ ph: 'irrigazione piante', o: 2 + p, p, l: per }));
  s.push({ ph: 'batch' });
}
function finish() {
  L('INFO', 'Irrigazione completata: ' + cyc.plants.map(i => 'P' + (i + 1) + '=' + cyc.deliv[i].toFixed(2) + 'L').join(' '));
  cyc = null; out.fill(false);
}
setInterval(() => {
  const t = Date.now();
  out.forEach((v, i) => { if (v && outEnd[i] && t > outEnd[i]) out[i] = false; });
  if (!cyc) return;
  const s = cyc.steps[0];
  if (!s) return;
  if (s.ph == 'batch') { cyc.steps.shift(); return batch(); }
  out.fill(false); out[s.o] = true; cyc.phase = s.ph;
  if (s.to) { grams = Math.min(s.to, grams + 120); if (grams >= s.to) cyc.steps.shift(); }
  else if (s.p !== undefined) {
    const d = Math.min(0.06, s.l - (s.done || 0)); s.done = (s.done || 0) + d; cyc.deliv[s.p] += d; grams -= d * 1000;
    if (s.done >= s.l - 1e-6) cyc.steps.shift();
  } else if (--s.t <= 0) cyc.steps.shift();
  if (!cyc.steps.length || cyc.steps[0] !== s) out.fill(false);
}, 250);

const ok = (j, c = 200) => new Response(JSON.stringify(j), { status: c, headers: { 'Content-Type': 'application/json' } });
const err = msg => ok({ error: msg }, 400);
const routes = {
  'GET /api/status': () => {
    const o = { clockOk: true, time: ts(now()), scaleOk: true, scaleCal: calib.scaleFactor > 0, grams, raw: Math.round(84210 + grams * 21.4),
      tankFull: grams > 4200, phase: cyc ? cyc.phase || 'riempimento' : 'in attesa', busy: !!cyc, skipNext, fert0: 5,
      outputs: [...out], outNames: names, schedule: schedule(), alerts };
    if (cyc) o.cycle = { perPlantL: cyc.litres, delivered: cyc.deliv };
    return ok(o);
  },
  'GET /api/plan': () => ok(plan),
  'POST /api/plan': b => {
    if (!/^\d{4}-\d\d-\d\d$/.test(b.start || '')) return err('Data di inizio non valida');
    if (!/^\d\d:\d\d$/.test(b.time || '')) return err('Ora di irrigazione non valida');
    for (let i = 0; i < b.weeks.length; i++) {
      if (b.weeks[i].l < 0 || b.weeks[i].l > 20) return err('Settimana ' + (i + 1) + ': litri non validi');
      if (b.weeks[i].f.some(x => x < 0 || x > 50)) return err('Settimana ' + (i + 1) + ': dose fertilizzante non valida');
    }
    plan = JSON.parse(JSON.stringify(b));
    store('plan', plan);
    L('INFO', 'Piano "' + plan.name + '" salvato (' + plan.weeks.length + ' settimane, ' + (plan.active ? 'attivo' : 'non attivo') + ')');
    return ok({ ok: true });
  },
  'GET /api/calib': () => ok(calib),
  'GET /api/plans': () => ok({ max: 10, plans: lib.map((p, slot) => p && { slot, name: p.name, weeks: p.weeks.length }).filter(x => x) }),
  'GET /api/plans/get': (b, q) => { const p = lib[q.get('slot')]; return p ? ok(p) : err('Programma non trovato'); },
  'POST /api/plans/save': b => {
    let slot = lib.findIndex(p => p && p.name == b.name);
    if (slot < 0) slot = lib.findIndex(p => !p);
    if (slot < 0) slot = lib.length;
    if (slot >= 10) return err('Archivio pieno (10 programmi): eliminane uno');
    lib[slot] = JSON.parse(JSON.stringify(b)); store('lib', lib);
    L('INFO', 'Programma "' + b.name + '" salvato nell\'archivio');
    return ok({ ok: true });
  },
  'POST /api/plans/delete': b => { if (!lib[b.slot]) return err('Programma non trovato'); lib[b.slot] = null; store('lib', lib); return ok({ ok: true }); },
  'POST /api/calib': b => { calib.fertMlPerSec = b.fertMlPerSec; calib.mixSeconds = Math.min(120, b.mixSeconds); store('calib', calib); return ok({ ok: true }); },
  'POST /api/time': () => { L('INFO', 'Ora impostata dal telefono'); return ok({ ok: true }); },
  'POST /api/manual': b => {
    if (cyc) return err('Irrigazione in corso: premi STOP prima');
    if (!(b.out >= 0 && b.out < 10 && b.sec >= 1 && b.sec <= 600)) return err('Parametri non validi');
    out[b.out] = true; outEnd[b.out] = Date.now() + b.sec * 1000;
    L('INFO', 'Manuale: ' + names[b.out] + ' per ' + b.sec + ' s');
    return ok({ ok: true });
  },
  'POST /api/stop': () => { if (cyc) { L('ERROR', 'Irrigazione interrotta: fermata manuale', true); cyc = null; } out.fill(false); return ok({ ok: true }); },
  'POST /api/run': b => {
    if (cyc) return err('Irrigazione già in corso');
    const w = weekOf(now()), litres = b.litres ?? perIrr(w);
    if (!(litres > 0 && litres <= 10)) return err('Indica i litri per pianta (0-10)');
    startCycle(litres, w > 0 ? plan.weeks[w - 1].f : [0, 0, 0, 0, 0]);
    return ok({ ok: true });
  },
  'POST /api/skip': b => { skipNext = !!b.skip; return ok({ ok: true }); },
  'POST /api/tare': () => { grams = 0; L('INFO', 'Bilancia: tara eseguita'); return ok({ ok: true }); },
  'POST /api/scalecal': b => { L('INFO', 'Bilancia calibrata con ' + b.grams + ' g'); return ok({ ok: true }); },
  'POST /api/alerts/clear': () => { alerts = []; return ok({ ok: true }); },
};
window.fetch = async (url, o = {}) => {
  const [p, q] = url.split('?');
  if (p == '/api/log') return new Response(q ? '(registro vuoto)' : log.join('\n'));
  const h = routes[(o.method || 'GET') + ' ' + p];
  if (!h) return new Response('Non trovato', { status: 404 });
  return h(o.body ? JSON.parse(o.body) : {}, new URLSearchParams(q || ''));
};
const tag = document.createElement('div');
tag.textContent = 'Anteprima · dati simulati';
tag.style.cssText = 'position:fixed;left:50%;bottom:10px;transform:translateX(-50%);font:12px system-ui;padding:4px 10px;border-radius:99px;background:#0009;color:#fff;pointer-events:none;z-index:9';
addEventListener('DOMContentLoaded', () => document.body.appendChild(tag));
})();
</script>
`;

const html = m[1].replace('<script>', () => mock + '<script>');
const dest = path.join(__dirname, 'anteprima.html');
fs.writeFileSync(dest, html);
console.log('Creato ' + dest);
