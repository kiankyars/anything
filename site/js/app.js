// Front page, routing between the presents, loading of the interactive parts, and the "check it here" runner.
{
const $ = (s, r = document) => r.querySelector(s), $$ = (s, r = document) => [...r.querySelectorAll(s)];
const { el, reduced } = Kit;

/* ---------- stitched pictures ---------- */
const SCENE = {
  star: ['......Y......', '......Y......', '.....YYY.....', '.....YYY.....', 'YYYYYYYYYYYYY', '..YYYYWYYYY..', '...YYWWWYY...', '...YYYWYYY...', '..YYYYYYYYY..', '..YYYY.YYYY..', '.YYY.....YYY.', '.Y.........Y.', '.............'],
  lights: ['.............', 'K.....K.....K', '.K...K.K...K.', '..KKK...KKK..', '..K.K...K.K..', '.RRR.K.BBB.K.', '.RRR..KBBB..K', '.RRR.YYYB.GGG', '..R..YYY..GGG', '.....YYY..GGG', '......Y....G.', '.............', '.............'],
};
const drawScene = c => { const rows = SCENE[c.dataset.scene], n = rows.length, s = Math.floor(480 / n), g = c.getContext('2d'); c.width = c.height = n * s;
  const map = { ...Stitch.THREAD, '.': c.dataset.scene === 'star' ? '#10385c' : '#fffaf5', G: '#1d8a63' };
  rows.forEach((r, y) => [...r].forEach((ch, x) => Stitch.stitch(g, x * s, y * s, s, map[ch]))); };
$$('canvas[data-k]').forEach(Sampler.drawMotif); $$('canvas[data-scene]').forEach(drawScene);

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

/* ---------- which day is today, and what has been opened ---------- */
const DAYS = $$('.day').length, opened = new Set();
try { JSON.parse(localStorage.getItem('opened') || '[]').forEach(id => opened.add(id)); } catch { /* no memory here: the marks last until the page is closed */ }
const christmasDay = (d = new Date()) => { const m = d.getMonth(), t = d.getDate(); return m === 11 && t > 24 ? t - 24 : m === 0 && t < 6 ? t + 7 : 0; };   // 25 December is 1, 5 January is 12
const mark = () => {
  const n = christmasDay(), row = n && $(`#home .verses a[href="#day-${n}"]`), line = $('.today'); line.hidden = !n; $$('.now').forEach(e => e.remove());
  if (n) {
    const day = $('#day-' + n + ' .when').textContent.replace('On the', 'Today is the'), name = $('strong', row).textContent;
    line.replaceChildren(day + '. ', el('a', { href: '#day-' + n }, 'Open ' + name[0].toLowerCase() + name.slice(1))); $('strong', row).before(el('b', { class: 'now' }, 'Today'));
  }
  $$('#home .verses a').forEach(a => { const o = opened.has(a.hash.slice(1)); a.classList.toggle('opened', o); if (o) a.setAttribute('aria-description', 'opened'); });
  const c = $('.count'); c.hidden = !opened.size; c.textContent = opened.size < DAYS ? `Opened so far: ${opened.size} of ${DAYS}. A gold stitch marks them.` : 'All fourteen are open. Merry Christmas.';
};
const note = id => { if (opened.has(id)) return; opened.add(id); try { localStorage.setItem('opened', JSON.stringify([...opened])); } catch { /* as above */ } };
document.addEventListener('visibilitychange', () => { if (!document.hidden) mark(); }); mark();

/* ---------- loading and routing ---------- */
const got = {};
const load = src => got[src] ||= new Promise((ok, no) => { const s = document.createElement('script'); if (window.PACK && PACK[src]) { s.textContent = PACK[src]; document.head.append(s); ok(); return; } s.src = src; s.onload = ok; s.onerror = () => { delete got[src]; no(new Error('could not load ' + src)); }; document.head.append(s); });
let cleanup = null, homeY = 0, now = '';
const mount = async (page, key) => {
  const box = $('.toy', page); if (!box) return; box.replaceChildren(el('div', { class: 'in' }, el('p', { class: 'wait' }, 'Unwrapping…')));
  try { await load(`data/${key}.js`); await load(`js/toys/${key}.js`); if (page.hidden) return; const inner = el('div', { class: 'in' }); box.replaceChildren(inner); const c = await Toys[key](inner, Data[key], Kit); if (page.hidden) c?.(); else cleanup = c; }
  catch (e) { console.error(e); box.replaceChildren(el('div', { class: 'in' }, el('p', { class: 'wait' }, 'This part could not start here. The facts below do not depend on it.'))); }
  if (!page.hidden) figure(page, key);
};
// the picture that shows why is complete as it stands in the page; some also move or answer to a tap
const figure = async (page, key) => {
  const f = $('figure.why[data-js]', page); if (!f) return;
  try { await load(`js/figs/${key}.js`); if (page.hidden) return; f.saved ??= f.innerHTML; f.innerHTML = f.saved; const c = Figs[key](f, Data[key], Kit), before = cleanup; f.classList.add('live'); cleanup = () => { before?.(); c?.(); }; } catch (e) { console.error(e); }
};
const show = id => {
  if (id === now) return; const page = id ? document.getElementById(id) : null, isDay = page?.classList.contains('day'); if (now === '' ) homeY = scrollY;
  cleanup?.(); cleanup = null; $$('.day').forEach(d => { d.hidden = d !== page; if (d !== page) $('.toy', d)?.replaceChildren(); }); $('#home').hidden = !!isDay; now = isDay ? id : '';
  document.title = isDay ? $('h1', page).textContent : 'The twelve days';
  if (isDay) { note(id); Sampler.leave(); scrollTo(0, 0); mount(page, page.dataset.key); $('h1', page).focus({ preventScroll: true }); } else { mark(); Sampler.raise(null); scrollTo(0, homeY); Sampler.paint(); }
};
const go = () => {
  const id = location.hash.slice(1), k = id.match(/^day-(\d+)$/)?.[1];
  if (!document.startViewTransition || reduced) { show(id); Sampler.raise(null); return; }
  const from = Sampler.lift && Sampler.lift.dataset.k === k ? Sampler.lift : null; if (from) from.style.viewTransitionName = 'present';
  const vt = document.startViewTransition(() => { if (from) from.style.viewTransitionName = ''; show(id); Sampler.raise(null); const m = k && $('#day-' + k + ' .band canvas'); if (from && m) m.style.viewTransitionName = 'present'; });
  vt.finished.finally(() => $$('.band canvas').forEach(c => { c.style.viewTransitionName = ''; })); vt.ready.catch(() => {});
};
addEventListener('hashchange', go); history.scrollRestoration = 'manual'; if (location.hash) show(location.hash.slice(1));

/* ---------- check it here ---------- */
$$('.check button').forEach(b => b.addEventListener('click', async () => {
  const page = b.closest('.day'), key = page.dataset.key, list = $('ul', b.closest('.check')); b.disabled = true; list.replaceChildren();
  const say = (text, ...result) => { const li = el('li', { class: !result.length ? '' : result[0] ? 'yes' : 'no' }, text); // a result that is given but not true counts as a failure
    list.append(li); return new Promise(r => setTimeout(r, 16)); };
  try { await load(`data/${key}.js`); await load(`js/toys/${key}.js`); const t = performance.now(); await Checks[key](Data[key], say, Kit); await say(`Done in ${((performance.now() - t) / 1000).toFixed(1)} seconds, on this device.`); }
  catch (e) { console.error(e); await say('The check stopped with an error: ' + e.message, false); }
  b.disabled = false; b.textContent = 'Check it again';
}));
}
