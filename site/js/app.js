// Front page, routing between the presents, loading of the interactive parts, and the "check it here" runner.
{
const $ = (s, r = document) => r.querySelector(s), $$ = (s, r = document) => [...r.querySelectorAll(s)];
const { el, reduced, canvas } = Kit;
const tiles = Hero.tiles, N = Hero.side, SEAM = 'rgba(40,5,12,.6)';

/* ---------- stitched pictures ---------- */
const drawMotif = c => { const k = +c.dataset.k, s = Math.max(6, Math.floor(480 / k)); c.width = c.height = k * s; Stitch.patch(c.getContext('2d'), k, 0, 0, s); };
const SCENE = {
  star: ['......Y......', '......Y......', '.....YYY.....', '.....YYY.....', 'YYYYYYYYYYYYY', '..YYYYWYYYY..', '...YYWWWYY...', '...YYYWYYY...', '..YYYYYYYYY..', '..YYYY.YYYY..', '.YYY.....YYY.', '.Y.........Y.', '.............'],
  lights: ['.............', 'K.....K.....K', '.K...K.K...K.', '..KKK...KKK..', '..K.K...K.K..', '.RRR.K.BBB.K.', '.RRR..KBBB..K', '.RRR.YYYB.GGG', '..R..YYY..GGG', '.....YYY..GGG', '......Y....G.', '.............', '.............'],
};
const drawScene = c => { const rows = SCENE[c.dataset.scene], n = rows.length, s = Math.floor(480 / n), g = c.getContext('2d'); c.width = c.height = n * s;
  const map = { ...Stitch.THREAD, '.': c.dataset.scene === 'star' ? '#10385c' : '#fffaf5', G: '#1d8a63' };
  rows.forEach((r, y) => [...r].forEach((ch, x) => Stitch.stitch(g, x * s, y * s, s, map[ch]))); };
$$('canvas[data-k]').forEach(drawMotif); $$('canvas[data-scene]').forEach(drawScene);

/* ---------- the sampler: a real order-12 partridge tiling ---------- */
const samp = $('#sampler'), fig = $('.sampler');
const paintSampler = () => {
  const s = Math.max(5, Math.min(15, Math.ceil(samp.clientWidth * Math.min(3, devicePixelRatio || 1) / N))); if (samp.width === N * s) return;
  samp.width = samp.height = N * s; const g = samp.getContext('2d');
  for (const [x, y, k] of tiles) Stitch.patch(g, k, x * s, y * s, s);
  g.strokeStyle = SEAM; g.lineWidth = Math.max(1.5, s * .2); for (const [x, y, k] of tiles) g.strokeRect(x * s, y * s, k * s, k * s);
};
new ResizeObserver(paintSampler).observe(samp); paintSampler();
const hit = ev => {                                   // forgiving for the tiny patches
  const b = samp.getBoundingClientRect(), u = b.width / N, px = (ev.clientX - b.left) / u, py = (ev.clientY - b.top) / u;
  let best = null, score = 1e9;
  for (const t of tiles) { const [x, y, k] = t, dx = Math.max(x - px, 0, px - x - k), dy = Math.max(y - py, 0, py - y - k), d = Math.hypot(dx, dy) * u, v = d === 0 ? k : d < (k < 4 ? 11 : 0) ? k + d / 20 : 1e9; if (v < score) { score = v; best = t; } }
  return best;
};
let lift = null;
const raise = t => { lift?.remove(); lift = null; if (!t) return; const [x, y, k] = t, p = 100 / N; lift = el('canvas', { class: 'lift', 'data-k': k, style: `left:${x * p}%;top:calc(${y} * ${samp.clientHeight / N}px);width:${k * p}%` }); drawMotif(lift); fig.append(lift); };
samp.addEventListener('pointermove', e => { if (e.pointerType === 'mouse') { const t = hit(e); if (t && lift?.dataset.t !== String(t)) { raise(t); lift.dataset.t = String(t); } } });
samp.addEventListener('pointerleave', () => raise(null));
samp.addEventListener('click', e => { const t = hit(e); if (t) { raise(t); location.hash = 'day-' + t[2]; } });

/* ---------- the fir tree ---------- */
{
  const W = [1, 3, 5, 7, 9, 5, 7, 9, 11, 13, 9, 11, 13, 15, 17, 19, 13, 15, 17, 19, 21, 23, 25], n = 27, STAR = ['..Y..', '.YYY.', 'YYYYY', '.YYY.', '.Y.Y.'], cells = [], mid = 13;
  STAR.forEach((r, y) => [...r].forEach((c, x) => c === 'Y' && cells.push([mid - 2 + x, y + 1, 'star'])));
  const r = Kit.rng(12); W.forEach((w, i) => { for (let j = 0; j < w; j++) cells.push([mid - (w >> 1) + j, i + 6, (i * 3 + j * 2 + (i >> 1)) % 11 === 3 && w > 3 ? 'lamp' : 'fir', r()]); });
  for (let y = 0; y < 3; y++) for (let x = -1; x < 2; x++) cells.push([mid + x, 29 + y, 'log']);
  const fir = $('.fir'), g = fir.getContext('2d'), s = 24, LAMP = ['#e5405a', '#f3b52f', '#5fb0e5', '#fffaf5']; fir.width = n * s; fir.height = 33 * s;
  const paint = tick => { for (const [x, y, t, q] of cells) if (tick < 0 || t === 'lamp') { const lit = t === 'lamp' && Math.sin(tick * (.6 + q) + q * 40) > -.55;
    Stitch.stitch(g, x * s, y * s, s, t === 'star' ? '#f3b52f' : t === 'log' ? '#8a5a35' : t === 'lamp' && lit ? LAMP[Math.floor(q * 4)] : '#2f9a74'); } };
  g.clearRect(0, 0, fir.width, fir.height); paint(-1); paint(1);
  let seen = false; new IntersectionObserver(e => { seen = e[0].isIntersecting; }).observe(fir); if (!reduced) setInterval(() => { if (seen && !document.hidden) paint(performance.now() / 700); }, 180);
  fir.addEventListener('click', e => { const b = fir.getBoundingClientRect(); location.hash = (e.clientY - b.top) / b.height < .2 ? 'star' : 'lights'; });
}

/* ---------- loading and routing ---------- */
const got = {};
const load = src => got[src] ||= new Promise((ok, no) => { const s = document.createElement('script'); if (window.PACK && PACK[src]) { s.textContent = PACK[src]; document.head.append(s); ok(); return; } s.src = src; s.onload = ok; s.onerror = () => { delete got[src]; no(new Error('could not load ' + src)); }; document.head.append(s); });
let cleanup = null, homeY = 0, now = '';
const mount = async (page, key) => {
  const box = $('.toy', page); if (!box) return; box.replaceChildren(el('div', { class: 'in' }, el('p', { class: 'wait' }, 'Unwrapping…')));
  try { await load(`data/${key}.js`); await load(`js/toys/${key}.js`); if (page.hidden) return; const inner = el('div', { class: 'in' }); box.replaceChildren(inner); const c = await Toys[key](inner, Data[key], Kit); if (page.hidden) c?.(); else cleanup = c; }
  catch (e) { console.error(e); box.replaceChildren(el('div', { class: 'in' }, el('p', { class: 'wait' }, 'This part could not start here. The facts below do not depend on it.'))); }
};
const show = id => {
  if (id === now) return; const page = id && document.getElementById(id), isDay = page?.classList.contains('day'); if (now === '' ) homeY = scrollY;
  cleanup?.(); cleanup = null; $$('.day').forEach(d => { d.hidden = d !== page; if (d !== page) $('.toy', d)?.replaceChildren(); }); $('#home').hidden = !!isDay; now = isDay ? id : '';
  document.title = isDay ? $('h1', page).textContent : 'The twelve days';
  if (isDay) { scrollTo(0, 0); mount(page, page.dataset.key); $('h1', page).focus({ preventScroll: true }); } else { raise(null); scrollTo(0, homeY); paintSampler(); }
};
const go = () => {
  const id = location.hash.slice(1), k = id.match(/^day-(\d+)$/)?.[1];
  if (!document.startViewTransition || reduced) { show(id); raise(null); return; }
  const from = lift && lift.dataset.k === k ? lift : null; if (from) from.style.viewTransitionName = 'present';
  const vt = document.startViewTransition(() => { if (from) from.style.viewTransitionName = ''; show(id); raise(null); const m = k && $('#day-' + k + ' .band canvas'); if (from && m) m.style.viewTransitionName = 'present'; });
  vt.finished.finally(() => $$('.band canvas').forEach(c => { c.style.viewTransitionName = ''; })); vt.ready.catch(() => {});
};
addEventListener('hashchange', go); history.scrollRestoration = 'manual'; if (location.hash) show(location.hash.slice(1));

/* ---------- check it here ---------- */
$$('.check button').forEach(b => b.addEventListener('click', async () => {
  const page = b.closest('.day'), key = page.dataset.key, list = $('ul', b.closest('.check')); b.disabled = true; list.replaceChildren();
  const say = (text, ok) => { const li = el('li', { class: ok === true ? 'yes' : ok === false ? 'no' : '' }, text); list.append(li); return new Promise(r => setTimeout(r, 16)); };
  try { await load(`data/${key}.js`); await load(`js/toys/${key}.js`); const t = performance.now(); await Checks[key](Data[key], say, Kit); await say(`Done in ${((performance.now() - t) / 1000).toFixed(1)} seconds, on this device.`); }
  catch (e) { console.error(e); await say('The check stopped with an error: ' + e.message, false); }
  b.disabled = false; b.textContent = 'Check it again';
}));
}
