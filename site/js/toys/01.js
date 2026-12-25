// A partridge tiling as needlework: slide it, roll it up into a wreath, take patches out and fit them back in.
{
const { max, min, abs, round, floor, ceil, sin, cos, hypot, PI } = Math, TAU = 2 * PI, GOLD = '#f3b52f', SEAM = 'rgba(40,5,12,.6)';
const side = n => n * (n + 1) / 2, mod = (a, m) => ((a % m) + m) % m, ease = t => t * t * (3 - 2 * t), clamp = t => max(0, min(1, t));
const WORD = ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'eleven', 'twelve'], Cap = n => WORD[n][0].toUpperCase() + WORD[n].slice(1);
const GIFT = ['', '', 'turtle doves', 'French hens', 'calling birds', 'gold rings', 'geese', 'swans', 'maids', 'ladies', 'lords', 'pipers', 'drummers'];
const BOW = ['.RRR.......RRR.', 'RRRRR.....RRRRR', 'RDDRRR...RRRDDR', 'RDDDRRRRRRRDDDR', 'RRDDDRDDDRDDDRR', '.RRRRRDRDRRRRR.', '...RRRDDDRRR...', '...RRR.R.RRR...', '..RRR.....RRR..', '..RRR.....RRR..', '.RRR.......RRR.', '.RR.........RR.'];
// Patterns found for this toy, used where the data has none of their kind: (x,y,size) in a sheet of side 1 + 2 + ... + n.
const OURS = ['0,0,4 4,0,4 0,4,4 4,4,4 0,8,8 8,9,7 15,9,6 21,9,3 24,9,6 21,12,3 30,9,6 15,15,8 23,15,8 31,15,5 0,16,8 31,20,5 8,16,7 8,23,8 0,24,1 1,24,7 16,23,7 23,23,8 31,25,6 16,30,7 23,31,6 29,31,7 0,31,5 5,31,5 10,31,6 8,0,2 10,1,3 8,2,2 13,1,8 8,4,5 21,1,8 29,2,7', '0,0,7 7,0,6 7,6,3 10,6,3 13,7,8 21,7,7 28,7,7 35,7,6 5,7,2 5,9,4 9,9,4 35,13,7 6,13,5 11,13,2 21,14,8 29,14,6 11,15,3 14,15,7 6,18,4 10,18,4 29,20,8 1,20,5 6,22,8 1,25,5 14,22,8 22,22,7 29,28,8 22,29,1 23,29,6 1,30,6 7,30,6 13,30,5 18,30,5 13,35,8 21,35,8 29,0,7'];
// how many patches does each upright (d = 0) or level (d = 1) line of the sheet cut through?
const sliced = (tiles, T, d) => Array.from({ length: T }, (_, a) => tiles.filter(q => { const i = mod(a - q[d], T); return i > 0 && i < q[2]; }).length);
// Look at one list of [x, y, size]: do one 1 x 1, two 2 x 2, ... cover every stitch of the sheet exactly once when opposite edges are joined?
// twist: the right edge meets the left one upside down, as on a ribbon with half a turn in it. cuts: 2 = opens into a flat square, 1 = into a tube, 0 = never.
const inspect = (tiles, twist = false) => { const n = max(...tiles.map(q => q[2])), T = side(n), own = new Int32Array(T * T).fill(-1), count = Array(n + 1).fill(0); let good = tiles.length === T;
  tiles.forEach(([x, y, k], i) => { count[k]++; for (let c = 0; c < k * k; c++) { const X = x + c % k, Y = y + floor(c / k), p = mod(twist && X >= T ? T - 1 - Y : Y, T) * T + X % T; if (own[p] >= 0) good = false; own[p] = i; } });
  const [x, y] = tiles.find(q => q[2] === 1) || [0, 0], at = (a, b) => own[mod(y + b, T) * T + mod(x + a, T)], beside = [at(1, 0), at(0, 1), at(-1, 0), at(0, -1)], corner = [at(1, 1), at(-1, 1), at(-1, -1), at(1, -1)];
  const wheel = new Set(beside).size < 4 ? 0 : beside.every((p, i) => p === corner[i]) ? 1 : beside.every((p, i) => p === corner[(i + 3) % 4]) ? -1 : 0; // which way do the four patches round the single stitch turn?
  const lines = [0, 1].map(d => sliced(tiles, T, d)), fewest = lines.map(l => min(...l)); return { n, T, tiles, twist, wheel, lines, fewest, cuts: fewest.filter(c => !c).length, good: good && own.every(i => i >= 0) && count.every((c, k) => c === k) }; };
// The only two places that read data.json. First the results of the long searches; a sentence whose number is missing is left out.
const facts = ({ results: r = {}, tube8_min_sliced: slices } = {}) => ({ slices, few: r.smallest_n_above_1?.wreath, found: r.solutions_for_n_2_to_7?.wreath || [], tried: r.n7_search_positions?.wreath });
// Then the patterns: wherever a list of [x, y, size] stands in the data, it is one. Smallest first, true wreaths before tubes before flat squares.
const lists = (d, out = []) => { const n = Array.isArray(d) && d.length > 9 && d.every(q => Array.isArray(q) && q.length === 3 && q.every(Number.isInteger)) ? max(...d.map(q => q[2])) : 0; if (n > 4 && n < 13 && d.length > side(n) / 2 && d.length < side(n) * 2) out.push(d); else if (d && typeof d === 'object') Object.values(d).forEach(v => lists(v, out)); return out; };
const read = d => { const all = lists(d).map(l => inspect(l)).filter(t => t.good), kind = t => t.n + '/' + t.cuts, has = new Set(all.map(kind)), ours = OURS.map(s => inspect(s.split(' ').map(q => q.split(',').map(Number)))).filter(t => !has.has(kind(t)));
  return [...all, ...ours].sort((a, b) => a.n - b.n || a.cuts - b.cuts).map((t, id) => { const [x0, y0] = t.lines.map(l => max(0, l.indexOf(0))); return { id, n: t.n, cuts: t.cuts, flat: t.cuts === 2, tiles: t.tiles.map(([x, y, k]) => [mod(x - x0, t.T), mod(y - y0, t.T), k]) }; }); };

const blank = (w, h) => { const c = document.createElement('canvas'); c.width = w; c.height = h; return c; };
// one k x k patch with its seam, s pixels to a stitch
const patch = (k, s) => { const c = blank(k * s, k * s), g = c.getContext('2d'); Stitch.patch(g, k, 0, 0, s); g.strokeStyle = SEAM; g.lineWidth = max(2, s * .24); g.strokeRect(0, 0, k * s, k * s); return c; };
// a sheet of side T that repeats for ever, slid by (ox, oy): where a patch shows (one to four places)
const places = ([x, y, k], T, ox, oy) => { const X = mod(x - ox, T), Y = mod(y - oy, T), out = []; for (const a of X + k > T ? [X, X - T] : [X]) for (const b of Y + k > T ? [Y, Y - T] : [Y]) out.push([a, b]); return out; };

Toys['01'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, reduced } = kit, all = read(data), { few } = facts(data), sizes = [...new Set(all.map(t => t.n))].sort((a, b) => a - b), rnd = Math.random;
  let t = all[0], T = side(t.n), ox = 0, oy = 0, vx = 0, vy = 0;             // the tiling; how far it is slid, in stitches; how fast
  let fam = 0, age = 9, up = 0, goal = 0, from = [0, 0], clock = 0, joy = 9;  // lit family, since when; 0 flat .. 1 wreath, where it is going; where the edges were; seconds since a success
  let sheet = null, sewn = 0, skins = [], own = [], hold = null, job = null, knot = [0, 0, 0], level = 3, stop = null, later = null, seen = true, fresh = true;
  let settle = 0, cut = [], least = 0, told = 0, mid = [0, 0];                // glide to a multiple of this; patches cut by each line; the fewest the edges can cut; the number shown; middle of the ripple
  const say = el('p', { class: 'say', 'aria-live': 'polite' }), help = el('p', { class: 'dim' }), bow = Stitch.sprite(BOW, 10);

  /* ---------- cloth ---------- */
  const sew = s => { const c = blank(T * s, T * s), g = c.getContext('2d'), p = []; for (const q of t.tiles) for (const [x, y] of places(q, T, 0, 0)) g.drawImage(p[q[2]] ||= patch(q[2], s), x * s, y * s); c.p = p; return c; };
  const light = (g, s, x0, y0, count) => { if (!fam) return; const one = t.tiles.findIndex(q => q[2] === 1), [top, low, left, right] = around(one);
    const lit = fam > 1 ? t.tiles.filter(q => q[2] === fam) : [one, top, right, low, left].map(i => t.tiles[i]); g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = '700 15px "Schibsted Grotesk", sans-serif';
    for (const q of t.tiles) { const k = q[2], i = lit.indexOf(q) + 1, on = i && (!count || age > i * (fam > 1 ? .13 : .3)); for (const [x, y] of places(q, T, x0, y0)) if (!on) { g.fillStyle = 'rgba(10,53,41,.8)'; g.fillRect(x * s, y * s, k * s, k * s); }
      else { g.strokeStyle = GOLD; g.lineWidth = max(2.5, s * .3); g.strokeRect(x * s, y * s, k * s, k * s); if (count && fam > 1 && k * s > 25) { g.fillStyle = GOLD; g.fillRect(x * s, y * s, 22, 21); g.fillStyle = '#231a24'; g.fillText(i, x * s + 11, y * s + 11.5); } } }
    if (fam === 1) for (const [x, y] of places(lit[0], T, x0, y0)) { g.fillStyle = C.red; g.fillRect(x * s, y * s, s, s); g.strokeStyle = C.white; g.lineWidth = max(2, s * .2); g.strokeRect(x * s, y * s, s, s); } };
  // cloth for the wreath: five strengths of light, a margin all round, and gold running stitches where the edges are sewn together
  const NV = 60, NU = 28, dye = () => { if (!sheet) return; const s = max(8, round(600 / T)), m = ceil(T / NU) + 1, one = blank(T * s, T * s), g = one.getContext('2d'); g.drawImage(sheet, 0, 0, T * s, T * s); light(g, s, 0, 0);
    g.fillStyle = GOLD; for (let i = 0; i < T; i += 2) for (const o of [0, T]) { const [a, b] = [mod(round(from[0]), T) + o, mod(round(from[1]), T) + o]; g.fillRect((a - .2 - (o && a >= T ? T : 0)) * s, i * s, .4 * s, 1.2 * s); g.fillRect(i * s, (b - .2 - (o && b >= T ? T : 0)) * s, 1.2 * s, .4 * s); }
    skins = [0, .16, .32, .48, .64].map(a => { const c = blank((T + 2 * m) * s, (T + 2 * m) * s), h = c.getContext('2d'); for (const x of [-T, 0, T]) for (const y of [-T, 0, T]) h.drawImage(one, (x + m) * s, (y + m) * s); h.fillStyle = `rgba(8,22,20,${a})`; h.fillRect(0, 0, c.width, c.height); return c; }); skins.s = s; skins.m = m; };

  /* ---------- the sheet in space: first rolled up (a: 0..1), then bent round (b: 0..1) ---------- */
  const P = new Float32Array((NV + 1) * (NU + 1) * 3), cells = Array.from({ length: NV * NU }, () => new Float64Array(11));
  const space = (g, w) => {
    const a = ease(clamp(up / .5)), b = ease(clamp((up - .42) / .58)), r = w / TAU, L = r + b * (w * .32 - r), rx = -.5 * b - .12 * a, ry = b * (reduced ? .2 : .28 * sin(clock * .5)), cx = cos(rx), sx = sin(rx), cy = cos(ry), sy = sin(ry), D = 3.4 * w;
    const drop = b < .002 ? 0 : L * (1 - cos(PI * b)) / b / 2, roll = Array.from({ length: NU + 1 }, (_, j) => { const u = (.5 - j / NU) * TAU; return a < .002 ? [u, 0] : [sin(u * a) / a, (cos(u * a) - 1) / a + a]; }); let wide = 0, n = 0;
    for (let i = 0; i <= NV; i++) { const v = (i / NV - .5) * TAU, sf = sin(v * b), cf = cos(v * b), X = b < .002 ? L * v : L * sf / b, Y = b < .002 ? 0 : L * (1 - cf) / b;
      for (const [p, q] of roll) { const x = X + r * p * sf, y = Y - r * p * cf - drop, z = r * q, x1 = x * cy + z * sy, z1 = z * cy - x * sy, y1 = y * cx - z1 * sx, z2 = z1 * cx + y * sx, k = D / (D - z2); P[n++] = x1 * k; P[n++] = y1 * k; P[n++] = z2; wide = max(wide, abs(x1 * k)); } }
    const fit = min(1, w / 2 / wide), d = g.getTransform().a, { s, m } = skins, cw = T / NV, ch = T / NU, e = .05;
    for (let i = 0, c = 0; i < NV; i++) for (let j = 0; j < NU; j++, c++) { const A = (i * (NU + 1) + j) * 3, B = A + (NU + 1) * 3, U = A + 3, V = B + 3, q = cells[c], edge = o => [(P[B + o] - P[A + o] + P[V + o] - P[U + o]) / 2, (P[U + o] - P[A + o] + P[V + o] - P[B + o]) / 2];
      const [ax, bx] = edge(0), [ay, by] = edge(1), [az, bz] = edge(2), nx = ay * bz - az * by, ny = az * bx - ax * bz, nz = ax * by - ay * bx;
      q[0] = P[A + 2] + P[V + 2]; for (const o of [0, 1]) q[1 + o] = (P[A + o] + P[B + o] + P[U + o] + P[V + o]) / 4 * fit + w / 2; q[3] = ax * fit; q[4] = ay * fit; q[5] = bx * fit; q[6] = by * fit; q[7] = nz; q[8] = (abs(nz) * .79 - nx * .35 - ny * .5) / hypot(nx, ny, nz); q[9] = i; q[10] = j; }
    cells.sort((p, q) => p[0] - q[0]);
    for (const [, x, y, ax, ay, bx, by, nz, lit, i, j] of cells) { g.setTransform(d * ax, d * ay, d * bx, d * by, d * x, d * y);
      if (nz > 0) g.drawImage(skins[max(0, min(4, round((.8 - lit) * 5.4)))], (mod(i * cw + ox, T) + m - e * cw) * s, (mod(j * ch + oy, T) + m - e * ch) * s, cw * (1 + 2 * e) * s, ch * (1 + 2 * e) * s, -.5 - e, -.5 - e, 1 + 2 * e, 1 + 2 * e);
      else if (up < 1) { g.fillStyle = Stitch.shade('#fffaf5', .45 + .4 * max(0, lit)); g.fillRect(-.55, -.55, 1.1, 1.1); } } // the back of the cloth is plain linen
    g.setTransform(d, 0, 0, d, 0, 0);
    if (b > .8) { const y1 = L * cx - r * cy * sx, k = D / (D - r), W = w * .3 * ease((b - .8) / .2); knot = [r * sy * k + w / 2 - W / 2, y1 * k + w / 2 - W * .32, W]; g.drawImage(bow, knot[0], knot[1], W, W * .8); }
  };

  /* ---------- the puzzle: some patches are out and lie in the tray under the sheet ---------- */
  const tray = w => job ? round(2 * w / (t.n + 1)) + 18 : 0;
  const cuts = (a = round(ox), b = round(oy)) => { a = mod(a, T); b = mod(b, T); return cut[0][a] + cut[1][b] - (own[b * T + a] === own[mod(b - 1, T) * T + mod(a - 1, T)]); }; // a patch at the corner counts once
  const owners = () => { own = []; t.tiles.forEach((q, i) => { for (let a = 0; a < q[2]; a++) for (let b = 0; b < q[2]; b++) own[mod(q[1] + b, T) * T + mod(q[0] + a, T)] = i; });
    cut = [0, 1].map(d => sliced(t.tiles, T, d)); least = T; for (let i = 0; i < T * T; i++) least = min(least, cuts(i % T, floor(i / T))); };
  const around = i => { const [x, y, k] = t.tiles[i], out = []; for (let a = 0; a < k; a++) for (const [X, Y] of [[x + a, y - 1], [x + a, y + k], [x - 1, y + a], [x + k, y + a]]) if (!t.flat || (X >= 0 && Y >= 0 && X < T && Y < T)) out.push(own[mod(Y, T) * T + mod(X, T)]); return out; };
  const takeOut = m => { // of a dozen random clusters the most varied one of a handy size
    let best = null; const was = job?.key; for (let n = 0; n < 14 || !best; n++) { const set = [floor(rnd() * t.tiles.length)]; while (set.length < m) { const ring = set.flatMap(around).filter(i => !set.includes(i)); set.push(ring[floor(rnd() * ring.length)]); }
      const [x0, y0] = t.tiles[set[0]], near = v => mod(v + T / 2, T) - T / 2, q = set.map(i => [near(t.tiles[i][0] - x0), near(t.tiles[i][1] - y0), t.tiles[i][2]]), x = min(...q.map(p => p[0])), y = min(...q.map(p => p[1])), X = max(...q.map(p => p[0] + p[2])), Y = max(...q.map(p => p[1] + p[2]));
      const score = 1000 * abs((X - x) * (Y - y) / T / T - .035 * m) - 45 * new Set(q.map(p => p[2])).size; if ((!best || score < best.score) && X - x < T && Y - y < T && String([...set].sort()) !== was) best = { score, set, ox: t.flat ? 0 : x0 + floor((x + X - T) / 2), oy: t.flat ? 0 : y0 + floor((y + Y - T) / 2) }; }
    ({ ox, oy } = best); vx = vy = settle = fam = 0;
    job = { key: String([...best.set].sort()), all: best.set.map(i => t.tiles[i]).sort((p, q) => q[2] - p[2]).map(([x, y, k]) => ({ k, home: [mod(x - ox, T), mod(y - oy, T)], at: null, px: null })), old: best.set.map(i => t.tiles[i]), held: null, sel: null, won: false, shown: false };
    job.free = new Set(job.all.flatMap(q => under(q.k, q.home))); mid = [0, 1].map(i => job.all.reduce((s, q) => s + q.home[i] + q.k / 2, 0) / m); joy = 9; for (const q of job.all) q.px = [...spot(q, q.home), 1]; pic.resize(); mode(); tell(); run(); };
  const under = (k, [x, y]) => Array.from({ length: k * k }, (_, i) => (y + floor(i / k)) * T + x + i % k);
  const spot = (q, [x, y]) => { const u = pic.w / T; return [(x + q.k / 2) * u, (y + q.k / 2) * u]; };
  const target = q => { if (q.at) return [...spot(q, q.at), 1]; // in the hole, or in its own place in the tray
    const w = pic.w, u = w / T; let f = 1, wide; do { wide = job.all.map(p => max(42, p.k * u * f + 10)); f -= .04; } while (f > .2 && wide.reduce((a, b) => a + b) > w); const gap = (w - wide.reduce((a, b) => a + b)) / 2, i = job.all.indexOf(q); return [gap + wide.slice(0, i).reduce((a, b) => a + b, 0) + wide[i] / 2, w + tray(w) / 2 + 5, f + .04]; };
  const fits = (q, X, Y, far) => { // the nearest place to (X, Y) where all of q lies on bare cells
    const taken = new Set(job.all.flatMap(p => p.at && p !== q ? under(p.k, p.at) : [])); let best = null, score = far; for (let x = max(0, ceil(X - far)); x <= min(T - q.k, X + far); x++) for (let y = max(0, ceil(Y - far)); y <= min(T - q.k, Y + far); y++) { const d = hypot(x - X, y - Y); if (d < score && under(q.k, [x, y]).every(c => job.free.has(c) && !taken.has(c))) { score = d; best = [x, y]; } } return best; };
  const put = (q, at) => { q.at = at; job.sel = null; if (job.all.every(p => p.at)) { job.won = true; joy = 0; const spots = f => String(job.all.map(p => [p.k, ...f(p)]).sort()); job.own = spots(p => p.at) !== spots(p => p.home); level = min(9, level + 1);
      t = { ...t, tiles: t.tiles.filter(p => !job.old.includes(p)).concat(job.all.map(p => [mod(p.at[0] + ox, T), mod(p.at[1] + oy, T), p.k])) }; owners(); sewn = 0; } mode(); tell(); run(); };

  const pic = canvas(w => w + tray(w), (g, w) => {
    if (sewn !== w) { sewn = w; sheet = sew(max(6, ceil(w * g.getTransform().a / T))); if (goal || up > 0) dye(); }
    if (up > 0) return space(g, w);
    const u = w / T; g.save(); g.beginPath(); g.rect(0, 0, w, w); g.clip(); for (const x of [-mod(ox, T), T - mod(ox, T)]) for (const y of [-mod(oy, T), T - mod(oy, T)]) if (x < T && y < T) g.drawImage(sheet, x * u, y * u, w, w);
    light(g, u, ox, oy, true);
    if (!job && !fam) { g.strokeStyle = GOLD; g.lineWidth = 3; g.setLineDash([u * .8, u * .8]); for (const q of t.tiles) if (places(q, T, round(ox), round(oy)).length > 1) for (const [x, y] of places(q, T, ox, oy)) g.strokeRect(x * u + 2, y * u + 2, q[2] * u - 4, q[2] * u - 4); g.setLineDash([]); }
    if (joy < 3) for (const q of t.tiles) for (const [x, y] of places(q, T, ox, oy)) { const f = reduced ? .5 : joy * 1.1 - hypot(x + q[2] / 2 - mid[0], y + q[2] / 2 - mid[1]) / T; if (f > 0 && f < 1) { g.strokeStyle = GOLD; g.globalAlpha = sin(PI * f); g.lineWidth = 4; g.strokeRect(x * u, y * u, q[2] * u, q[2] * u); g.globalAlpha = 1; } }
    g.restore(); if (!job) return;
    for (const q of job.all) { const [x, y] = q.home; g.fillStyle = C.deep; g.fillRect(x * u, y * u, q.k * u, q.k * u); }
    g.fillStyle = 'rgba(255,250,245,.34)'; for (const c of job.free) g.fillRect((c % T + .5) * u - 1, (floor(c / T) + .5) * u - 1, 2, 2);
    const p = sheet.p, draw = q => { const s = q.k * u * q.px[2]; p[q.k] ||= patch(q.k, ceil(sheet.width / T)); g.drawImage(p[q.k], q.px[0] - s / 2, q.px[1] - s / 2, s, s); if (q === job.sel || q === job.held) { g.strokeStyle = GOLD; g.lineWidth = 3; g.strokeRect(q.px[0] - s / 2 - 2, q.px[1] - s / 2 - 2, s + 4, s + 4); } };
    for (const q of job.all) if (q !== job.held) draw(q);
    if (job.held) { if (job.snap) { g.strokeStyle = GOLD; g.lineWidth = 3; g.strokeRect(job.snap[0] * u, job.snap[1] * u, job.held.k * u, job.held.k * u); } draw(job.held); }
  }, 'Stitched patches, one of side 1, two of side 2, three of side 3 and so on, as a square cloth or rolled up into a wreath');

  /* ---------- time ---------- */
  const run = () => { let dt = 0; stop ||= loop((_, step) => { dt = seen ? dt + step : 0; if (!seen || up === 1 && goal && !hold && age > 2 && abs(vx) < 2 && dt < .03) return; // a calm wreath needs only 30 pictures a second
    let busy = age < 2; clock += dt; age += dt;
    if (up !== goal) { const was = ease(clamp(up)); up = goal > up ? min(goal, up + dt / 3) : max(goal, up - dt / 2.2); if (goal) oy += (ease(clamp(up)) - was) * T / 2; busy = true; }
    if (settle) { const to = o => { const d = round(o / settle) * settle - o; return abs(d) < .02 ? round(o / settle) * settle : o + d * (reduced ? 1 : 1 - Math.exp(-dt * 6)); }; ox = to(ox); oy = to(oy); vx = vy = 0; busy = true;
      if (!up && !(ox % settle) && !(oy % settle)) { const f = later; settle = 0; later = null; f ? f() : tell(); } }
    if (!hold) { const k = Math.exp(-dt * 1.8), idle = up === 1 && !reduced; vx = (idle ? .9 : 0) + (vx - (idle ? .9 : 0)) * k; vy = (idle ? .45 : 0) + (vy - (idle ? .45 : 0)) * k; ox += vx * dt; oy += vy * dt; if (abs(vx) + abs(vy) > .05) busy = true; }
    joy += dt; if (joy < 3) busy = true; if (job) for (const q of job.all) if (q !== job.held) { const to = target(q), k = reduced ? 1 : 1 - Math.exp(-dt * (q.at ? 16 : 9)); for (let i = 0; i < 3; i++) { q.px[i] += (to[i] - q.px[i]) * k; } if (hypot(to[0] - q.px[0], to[1] - q.px[1]) > .4) busy = true; else q.px = to; }
    pic.redraw(); dt = 0; if (!busy && (up < 1 || reduced)) { stop?.(); stop = null; } }); };

  /* ---------- fingers ---------- */
  const find = (x, y) => { // which patch is here? on the wreath: ask the nearest cell of cloth first
    let X, Y; if (up > 0) { for (let i = cells.length; i-- && X === undefined;) { const [, cx, cy, ax, ay, bx, by, nz, , c, r] = cells[i], D = ax * by - ay * bx, p = ((x - cx) * by - (y - cy) * bx) / D, q = ((y - cy) * ax - (x - cx) * ay) / D; if (nz > 0 && abs(p) <= .5 && abs(q) <= .5) { X = (c + p + .5) * T / NV + ox; Y = (r + q + .5) * T / NU + oy; } } if (X === undefined) return null; }
    else { X = x * T / pic.w + ox; Y = y * T / pic.w + oy; }
    let best = null, score = 1e9; const slack = 11 * T / pic.w; for (const q of t.tiles) for (const o of [0, T]) for (const p of [0, T]) { const [a, b, k] = q, d = hypot(max(a - mod(X, T) - o, 0, mod(X, T) + o - a - k), max(b - mod(Y, T) - p, 0, mod(Y, T) + p - b - k)), v = d === 0 ? k : d < (k < 4 ? slack : 0) ? k + d : 1e9; if (v < score) { score = v; best = q; } } return best; };
  const tap = (x, y) => { if (up === 1 && x > knot[0] && x < knot[0] + knot[2] && y > knot[1] && y < knot[1] + knot[2] * .8) return flat(); const q = find(x, y), k = q ? q[2] : 0; fam = k === fam ? 0 : k; age = reduced ? 9 : 0; if (goal || up > 0) dye(); tell(); run(); };
  const grab = (x, y) => { let best = null, score = 26; for (const q of job.all) { const s = q.k * pic.w / T * q.px[2] / 2, d = max(abs(x - q.px[0]), y > pic.w && !q.at ? 0 : abs(y - q.px[1])) - s; if ((y > pic.w) === !q.at && d < (q.at ? 4 : score)) { score = d; best = q; } } return best; };
  const poke = (q, x, y) => { const u = pic.w / T, s = job.sel; if (q && !q.at) job.sel = s === q ? null : q; else if (q) q.at = null; else if (s) { const at = fits(s, x / u - s.k / 2, y / u - s.k / 2, s.k / 2 + 2.5); if (at) return put(s, at); say.textContent = `The ${s.k}\u00a0×\u00a0${s.k} patch does not fit there.`; return; } tell(); };
  const E = pic.el, live = () => job && !job.won && !job.shown;
  E.addEventListener('pointerdown', e => { if (!e.isPrimary || e.button) return; const p = pic.at(e); hold = { p, q: p, far: 0, time: e.timeStamp, piece: live() ? grab(...p) : null }; vx = vy = 0; try { E.setPointerCapture(e.pointerId); } catch { } });
  E.addEventListener('pointermove', e => { if (!hold) return; const [x, y] = pic.at(e), [X, Y] = hold.q, w = pic.w; hold.far = max(hold.far, hypot(x - hold.p[0], y - hold.p[1])); if (hold.far < 7) return;
    if (job) { const q = hold.piece; if (!q) return; if (job.held !== q) { job.held = q; q.at = null; job.sel = null; } const u = w / T, Y1 = y - (e.pointerType === 'mouse' ? 0 : q.k * u / 2 + 24); q.px = [x, Y1, 1]; job.snap = fits(q, x / u - q.k / 2, Y1 / u - q.k / 2, max(2.2, 20 / u)); run(); return; }
    let dx, dy; if (up > 0) { const c = w / 2, r = max(.15 * w, hypot(x - c, y - c)), turn = mod(Math.atan2(y - c, x - c) - Math.atan2(Y - c, X - c) + PI, TAU) - PI; dx = turn * r / (w * .32) * T / TAU; dy = -(hypot(x - c, y - c) - hypot(X - c, Y - c)) / (w / TAU) * T / TAU; } else { dx = (x - X) * T / w; dy = (y - Y) * T / w; }
    const dt = max(.008, (e.timeStamp - hold.time) / 1000); vx += (-dx / dt - vx) * .35; vy += (-dy / dt - vy) * .35; ox -= dx; oy -= dy; hold.q = [x, y]; hold.time = e.timeStamp; if (!goal && !up) { settle = fam = 0; if (cuts() !== told) tell(); } run(); });
  E.addEventListener('pointerup', e => { if (!hold) return; const h = hold; hold = null; if (job) { const q = job.held; job.held = null; if (q) job.snap ? put(q, job.snap) : tell(); else if (h.far < 7 && live()) poke(h.piece, ...h.p); job.snap = null; run(); return; } if (h.far < 7) tap(...h.p); else if (!goal) { if (!up) { settle = 1; if (cuts() === least) { joy = 0; mid = [T / 2, T / 2]; } } run(); } else { const c = 60; vx = max(-c, min(c, vx)); vy = max(-c, min(c, vy)); if (e.timeStamp - h.time > 90) vx = vy = 0; run(); } });
  E.addEventListener('pointercancel', () => { hold = null; if (job) job.held = job.snap = null; else if (!goal && !up) settle = 1; run(); });

  /* ---------- words and buttons ---------- */
  const by = k => `${k}\u00a0×\u00a0${k}`;
  const tell = () => { let a, b = '';
    if (job) { const m = job.all.length, got = job.all.filter(q => q.at).length; a = job.shown ? 'That is how they were.' : job.won ? job.own ? 'Every stitch is covered, and in your own way: it was different before!' : 'Every stitch is covered again. Well sewn!' : got ? `${Cap(got)} of ${WORD[m]} in place.` : `${Cap(m)} patches are out. Can you fit them back into the hole?`; b = live() ? 'Drag a patch into the hole, or tap it and then tap the place. Tap a patch in the hole to take it out again.' : `Ready for another hole, with ${WORD[level]} patches?`; }
    else if (fam === 1) { a = 'One partridge, a single stitch. The four patches around it turn like a pinwheel.'; b = 'They do so in every pattern. In a mirror the pinwheel turns the other way, so no pattern is its own mirror image.'; }
    else if (fam) { const k = fam, s = side(k); a = `${Cap(k)} ${GIFT[k]} of ${by(k)} stitches make ${kit.fmt(k ** 3)}. With all smaller ones: ${kit.fmt(s * s)}\u00a0= ${by(s)}.`; b = 'Tap the same patch again to bring the others back.'; }
    else if (goal) { a = fresh ? `One patch of ${by(1)}, two of ${by(2)}, up to ${WORD[t.n]} of ${by(t.n)}. Drag the wreath sideways!` : 'Now it has no edges. Drag it sideways: the pattern runs round and round.'; b = fresh || !few ? 'The gold thread shows where the edges of the flat cloth were sewn together. Tap a patch to count its family.' : `Even without edges, 2 to ${few - 1} sizes never fit. You need\u00a0${few}. The gold thread shows where the edges were.`; }
    else { const c = told = cuts(); b = (least ? `It can never be none: this pattern fits only when ${t.cuts ? 'two of ' : ''}its edges are joined. ` : 'Tap a patch to count its family. ') + 'Can you find the single stitch? Tap it!';
      a = c > least ? `Laid flat, the edges cut through ${c} patches. Drag it: can you get down to ${least || 'none'}?` : c ? `Only ${c} patches are cut: the fewest possible in this pattern.${joy < 3 ? ' Well found!' : ''}` : `One patch of ${by(1)}, two of ${by(2)}, up to ${WORD[t.n]} of ${by(t.n)}: no gaps, no overlaps.`; }
    say.textContent = a; help.textContent = b; };
  const mode = () => { const won = job && (job.won || job.shown); main.hidden = !!job; size.hidden = !!job; game.hidden = !job; E.style.touchAction = goal || won ? 'pan-y' : 'none'; nextBtn.disabled = all.filter(q => q.n === t.n).length < 2; outBtn.textContent = `Take ${WORD[level]} patches out`; rollBtn.textContent = goal ? 'Lay it flat' : 'Roll it up';
    showBtn.textContent = won ? `Take ${WORD[level]} out` : 'Show me'; showBtn.className = won ? 'gold' : ''; otherBtn.textContent = won ? 'Roll it up' : 'New hole'; };
  const quit = () => { job = null; joy = 9; pic.resize(); mode(); tell(); run(); };
  const open = x => { t = x; T = side(t.n); ox = oy = t.flat ? 0 : round(T * .4); vx = vy = fam = sewn = settle = 0; later = null; joy = 9; from = [ox, oy]; owners(); mode(); tell(); pic.redraw(); };
  const flat = f => { goal = fam = 0; fresh = false; later = f || null; settle = t.flat ? T : 1; if (reduced) up = 0; mode(); tell(); run(); };
  const curl = () => { if (job) quit(); goal = 1; settle = 0; later = null; joy = 9; from = [ox, oy]; dye(); if (reduced) up = 1; mode(); tell(); run(); };
  const rollBtn = button('', () => goal ? flat() : curl(), 'gold'), outBtn = button('', () => flat(() => takeOut(level)));
  const nextBtn = button('Next one', () => { const same = all.filter(q => q.n === t.n); open(same[(same.findIndex(q => q.id === t.id) + 1) % same.length]); }, 'alt');
  const showBtn = button('', () => { if (job.won || job.shown) return takeOut(level); for (const q of job.all) q.at = q.home; job.sel = null; job.shown = true; mode(); tell(); run(); });
  const otherBtn = button('', () => job.won || job.shown ? curl() : takeOut(level)), main = btns(rollBtn, outBtn), game = btns(showBtn, otherBtn, button('Stop', quit, 'alt'));
  const size = stepper('Sizes', sizes, sizes.indexOf(t.n), v => open(all.find(q => q.n === v)), v => '1 to ' + v); size.append(nextBtn);
  root.append(say, E, main, game, size, help); say.style.minHeight = '2.9em';
  const io = new IntersectionObserver(e => { seen = e[e.length - 1].intersectionRatio > .29; }, { threshold: .3 }); io.observe(E); // out of sight, nothing moves
  goal = 1; up = reduced ? 1 : -.25; open(t); run(); // the square cloth lies there for a moment, then it rolls itself up
  return () => { stop?.(); io.disconnect(); pic.stop(); };
};

// Every way to put one 1 x 1, two 2 x 2, ... n n x n on a sheet of side T whose opposite edges are joined. row[y] has a 1 for every bare cell.
const hunt = async (n, rest) => {
  const T = side(n), full = 2 ** T - 1, row = new Int32Array(T).fill(full), left = Array.from({ length: n + 1 }, (_, k) => k), turn = (v, s) => s ? (v << s | v >>> T - s) & full : v;
  let area = T * T, found = 0, steps = 0, begun = 0, clock = performance.now();
  const fits = (x, y, k) => { const m = turn(2 ** k - 1, x); for (let j = 0; j < k; j++) if ((row[(y + j) % T] & m) !== m) return false; return true; };
  const lay = (x, y, k, d) => { const m = turn(2 ** k - 1, x); for (let j = 0; j < k; j++) row[(y + j) % T] ^= m; left[k] -= d; area -= d * k * k; };
  const fill = function* () { // a generator, so that the page can breathe in the middle of it
    steps++; if (!(steps & 255) && performance.now() - clock > 40) yield; if (!area) { found++; return; }
    let sums = 1, few = 99, X, Y, right, low, sizes; for (let k = 1; k <= n; k++) for (let i = 0; i < left[k]; i++) sums |= sums << k; // bit w: the patches left can make a row of width w
    for (let y = 0; y < T; y++) if (row[y]) for (let o = 0; o < 4; o++) { // a bare cell with covered cells beside it and above (or below) it is a corner: its patch must have its own corner there
      const r = o & 1, l = o & 2, edge = row[y] & ~row[l ? (y + 1) % T : (y + T - 1) % T];
      for (let c = edge & ~turn(row[y], r ? T - 1 : 1); c; c &= c - 1) { const x = 31 - Math.clz32(c & -c), e = turn(edge, r ? T - 1 - x : (T - x) % T), run = r ? Math.clz32(~(e << 32 - T)) : 31 - Math.clz32(~e & e + 1), shut = !(row[y] >> (r ? x - run + T : x + run) % T & 1);
        if (shut && !(sums >> run & 1)) return; let count = 0, set = 0; // walls on both sides: the patches in this gap must add up to its width
        for (let k = n; k; k--) if (left[k] && (!shut || k <= run && sums >> run - k & 1) && fits(r ? (x - k + 1 + T) % T : x, l ? (y - k + 1 + T) % T : y, k)) { count++; set |= 1 << k; }
        if (!count) return; if (count < few) { few = count; X = x; Y = y; right = r; low = l; sizes = set; } } }
    for (let k = n; k; k--) if (sizes >> k & 1) { const x = right ? (X - k + 1 + T) % T : X, y = low ? (Y - k + 1 + T) % T : Y; lay(x, y, k, 1); yield* fill(); lay(x, y, k, -1); } };
  lay(0, 0, 1, 1); // the single stitch; around it always a pinwheel of four patches (the other way round is its mirror image); of each pinwheel and its quarter turns we need only one
  for (let a = n; a > 1; a--) for (let b = a; b > 1; b--) for (let c = a; c > 1; c--) for (let d = a; d > 1; d--) { const ring = [a, b, c, d], turned = i => [...ring.slice(i), ...ring.slice(0, i)].join() > ring.join(); if (turned(1) || turned(2) || turned(3)) continue;
    const four = [[1, 0, a], [T + 1 - b, 1, b], [T - c, T + 1 - c, c], [0, T - d, d]], laid = [];
    for (const [x, y, k] of four) if (left[k] && fits(x % T, y % T, k)) { lay(x % T, y % T, k, 1); laid.push([x % T, y % T, k]); } if (laid.length === 4) { begun++; for (const pause of fill()) { await rest(); clock = performance.now(); } } for (const q of laid.reverse()) lay(...q, -1); }
  return { found, steps, begun }; };

Checks['01'] = async (data, say, kit) => {
  const known = facts(data), by = k => `${k}\u00a0×\u00a0${k}`, all = lists(data).map(l => { const t = inspect(l); return t.good ? t : inspect(l, true); }), bad = all.filter(t => !t.good).length, bent = all.filter(t => t.good && t.twist).length;
  if (bad) await say(`${bad} of the ${all.length} patterns in the data ${bad > 1 ? 'have' : 'has'} a gap, an overlap or a wrong patch!`, false);
  const shown = read(data).map(t => inspect(t.tiles)); for (const n of new Set(shown.map(t => t.n))) { const list = shown.filter(t => t.n === n), T = side(n), some = c => list.filter(t => t.cuts === c), start = l => l.length === 1 ? 'One of them' : Cap(l.length) + ' of them';
    await say(`Sizes 1 to ${n}, ${list.length > 1 ? list.length + ' patterns: in each,' : 'one pattern:'} every one of the ${kit.fmt(T * T)} stitches is covered exactly once, by one patch of ${by(1)}, two of ${by(2)}, and so on up to ${WORD[n]} of ${by(n)}.`, list.every(t => t.good));
    const wreath = some(0), tube = some(1); if (wreath.length) await say(`${start(wreath)} can never be opened without cutting a patch: each of the ${T} upright and ${T} level lines goes through at least ${WORD[min(...wreath.flatMap(t => t.fewest))]}.`, true);
    if (tube.length) { const c = min(...tube.map(t => max(...t.fewest))); await say(`${start(tube)} can be opened into a tube, but no further: each of the ${T} cuts along the tube goes through at least ${WORD[c]} patches.`, n !== 8 || !known.slices || c === known.slices); } }
  const turn = d => shown.filter(t => t.wheel === d).length; await say(`In ${shown.length > 1 ? `all ${shown.length} patterns` : 'it'} the four patches around the single stitch form a pinwheel: ${turn(1)} turn one way, ${turn(-1)} the other. A mirror would swap the two, so none is its own mirror image.`, !turn(0));
  if (bent) await say(`${bent} more ${bent > 1 ? 'patterns fit' : 'pattern fits'} on a ribbon with half a twist in it, again with every stitch covered exactly once.`, true);
  await say('Now from scratch: which wreaths are possible with fewer sizes? The four patches around the single stitch always form a pinwheel, so we try every pinwheel and fill the rest in every possible way.');
  let last = 0, times = 0; for (let n = 2; n <= 6; n++) { const r = await hunt(n, () => kit.wait(0)); times = round(r.steps / last); last = r.steps; await say(`Sizes 1 to ${n}: ${kit.fmt(r.begun)} pinwheel${r.begun === 1 ? '' : 's'}, ${kit.fmt(r.steps)} step${r.steps === 1 ? '' : 's'}, ${r.found ? kit.fmt(r.found) + ' wreaths' : 'no wreath'}.`, r.found === (known.found[n - 2] ?? 0)); }
  await say('Every flat square and every tube can be bent into a wreath, so these sizes fail there too.');
  await say(`Not checked here: sizes 1 to 7. ` + (known.tried ? `That search went through ${kit.fmt(known.tried)} positions on a larger computer and found ${known.found[5] ? kit.fmt(known.found[5]) + ' wreaths' : 'no wreath'}.` : `The last step up took ${kit.fmt(times)} times as much work, and the next one is steeper still.`));
};
}
