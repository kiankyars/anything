// The front page picture: a square of 78 x 78 stitches made of one 1 x 1 patch, two 2 x 2 patches, ... twelve 12 x 12 patches,
// with no gap and no overlap. Tap a patch to open that day. While the song plays, every verse sews in its own patches.
{
const { el, reduced } = Kit, tiles = Hero.tiles, N = Hero.side, SEAM = 'rgba(40,5,12,.6)', CLOTH = '#8d1026';
const samp = document.getElementById('sampler'), glow = document.getElementById('glow'), fig = samp.closest('.sampler');
const words = document.getElementById('words'), caption = document.getElementById('caption'), sing = document.getElementById('sing');
let s = 0, unsewn = new Set(), stop = null, pulses = [], frame = 0;              // s = canvas pixels per stitch
const art = [];                                                                // art[k] = the finished picture of a k x k patch

const drawMotif = c => { const k = +c.dataset.k, u = Math.max(6, Math.floor(480 / k)); c.width = c.height = k * u; Stitch.patch(c.getContext('2d'), k, 0, 0, u); };
const paintTile = (g, t) => {
  const [x, y, k] = t, w = k * s;
  g.drawImage(art[k], x * s, y * s);
  if (unsewn.has(t)) { g.globalAlpha = .84; g.fillStyle = CLOTH; g.fillRect(x * s, y * s, w, w); g.globalAlpha = 1; }
  g.strokeStyle = SEAM; g.lineWidth = Math.max(1.5, s * .2); g.strokeRect(x * s, y * s, w, w);
};
const paint = () => {
  if (!samp.clientWidth) return;
  const n = Math.max(5, Math.min(15, Math.ceil(samp.clientWidth * Math.min(3, devicePixelRatio || 1) / N)));
  if (n !== s) {
    s = n; samp.width = samp.height = glow.width = glow.height = N * s;
    for (let k = 1; k <= 12; k++) { art[k] = el('canvas'); art[k].width = art[k].height = k * s; Stitch.patch(art[k].getContext('2d'), k, 0, 0, s); }
  }
  const g = samp.getContext('2d'); tiles.forEach(t => paintTile(g, t));
};
new ResizeObserver(paint).observe(samp); paint();

/* ---------- tapping: forgiving for the tiny patches ---------- */
const hit = ev => {
  const b = samp.getBoundingClientRect(), u = b.width / N, px = (ev.clientX - b.left) / u, py = (ev.clientY - b.top) / u;
  let best = null, score = 1e9;
  for (const t of tiles) {
    const [x, y, k] = t, d = Math.hypot(Math.max(x - px, 0, px - x - k), Math.max(y - py, 0, py - y - k)) * u;
    const v = d === 0 ? k : d < (k < 4 ? 11 : 0) ? k + d / 20 : 1e9;
    if (v < score) { score = v; best = t; }
  }
  return best;
};
let lift = null;
const raise = t => {
  if (lift) lift.remove();
  lift = null; if (!t) return;
  const [x, y, k] = t, p = 100 / N;
  lift = el('canvas', { class: 'lift', 'data-k': k, style: `left:${x * p}%;top:${y * samp.clientHeight / N}px;width:${k * p}%` });
  drawMotif(lift); lift.tile = t; fig.append(lift);
};
samp.addEventListener('pointermove', e => { if (e.pointerType === 'mouse' && !stop) { const t = hit(e); if (t && (!lift || lift.tile !== t)) raise(t); } });
samp.addEventListener('pointerleave', () => raise(null));
samp.addEventListener('click', e => { const t = hit(e); if (t) { raise(t); location.hash = 'day-' + t[2]; } });

/* ---------- the song ---------- */
const drawPulse = (g, p, q) => {
  if (unsewn.has(p.t)) { unsewn = new Set([...unsewn].filter(t => t !== p.t)); paintTile(samp.getContext('2d'), p.t); }
  const [x, y, k] = p.t, w = (k + (reduced ? 0 : 3.2 * Math.sin(Math.PI * Math.min(1, q * 1.15)) ** 2)) * s, cx = (x + k / 2) * s, cy = (y + k / 2) * s;
  g.globalAlpha = Math.min(1, (1 - q) * 4); g.drawImage(art[k], cx - w / 2, cy - w / 2, w, w);
  g.strokeStyle = '#fffaf5'; g.lineWidth = Math.max(2, s * .4); g.strokeRect(cx - w / 2, cy - w / 2, w, w); g.globalAlpha = 1;
};
const draw = now => {
  const g = glow.getContext('2d'); g.clearRect(0, 0, glow.width, glow.height);
  pulses = pulses.filter(p => now < p.t0 + p.ms);
  for (const p of pulses) { const q = (now - p.t0) / p.ms; if (q >= 0) drawPulse(g, p, q); }
  frame = stop || pulses.length ? requestAnimationFrame(draw) : 0;
};
const end = () => { if (stop) stop(); stop = null; unsewn = new Set(); paint(); sing.textContent = 'Play the song'; words.hidden = true; caption.hidden = false; caption.parentElement.style.minHeight = ''; };
const cue = c => {
  words.textContent = c.words;
  const mine = tiles.filter(t => t[2] === c.gift).sort((a, b) => a[0] + a[1] - b[0] - b[1]), now = performance.now(), ms = c.seconds * 1000, fresh = c.gift === c.verse;
  mine.forEach((t, i) => pulses.push({ t, t0: now + (fresh ? i * ms * .7 / mine.length : 0), ms: Math.max(420, ms * (fresh ? .5 : .8)) }));
  if (!frame) frame = requestAnimationFrame(draw);
};
sing.addEventListener('click', () => {
  if (stop) { end(); return; }
  raise(null);
  stop = Song.play(cue, end); if (!stop) return;
  unsewn = new Set(tiles); paint(); caption.parentElement.style.minHeight = caption.parentElement.offsetHeight + 'px'; caption.hidden = true; words.hidden = false; words.textContent = ''; sing.textContent = 'Stop';
});
document.addEventListener('visibilitychange', () => { if (document.hidden && stop) end(); });
window.Sampler = { paint, raise, drawMotif, leave: () => { if (stop) end(); }, get lift() { return lift; } };
}
