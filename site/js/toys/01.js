// A partridge tiling as needlework: slide it, roll it up into a wreath, take patches out and fit them back in.
{
const { max, min, abs, round, floor, ceil, sin, cos, hypot, PI } = Math, TAU = 2 * PI, GOLD = '#f3b52f', SEAM = 'rgba(40,5,12,.6)';
const side = n => n * (n + 1) / 2, mod = (a, m) => ((a % m) + m) % m, ease = t => t * t * (3 - 2 * t), clamp = t => max(0, min(1, t));
const WORD = ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'eleven', 'twelve'], Cap = n => WORD[n][0].toUpperCase() + WORD[n].slice(1);
const GIFT = ['', '', 'turtle doves', 'French hens', 'calling birds', 'gold rings', 'geese', 'swans', 'maids', 'ladies', 'lords', 'pipers', 'drummers'];
const BOW = ['.RRR.......RRR.', 'RRRRR.....RRRRR', 'RDDRRR...RRRDDR', 'RDDDRRRRRRRDDDR', 'RRDDDRDDDRDDDRR', '.RRRRRDRDRRRRR.', '...RRRDDDRRR...', '...RRR.R.RRR...', '..RRR.....RRR..', '..RRR.....RRR..', '.RRR.......RRR.', '.RR.........RR.'];
// how many patches does each upright (d = 0) or level (d = 1) line of the sheet cut through?
const sliced = (tiles, T, d) => Array.from({ length: T }, (_, a) => tiles.filter(q => { const i = mod(a - q[d], T); return i > 0 && i < q[2]; }).length);
// Look at one list of [x, y, size]: do one 1 x 1, two 2 x 2, ... cover every stitch of the sheet exactly once when opposite edges are joined?
// cuts: 2 = opens into a flat square, 1 = into a tube, 0 = never.
const inspect = tiles => { const n = max(...tiles.map(q => q[2])), T = side(n), own = new Int32Array(T * T).fill(-1), count = Array(n + 1).fill(0); let good = tiles.length === T;
  tiles.forEach(([x, y, k], i) => { count[k]++; for (let c = 0; c < k * k; c++) { const p = mod(y + floor(c / k), T) * T + mod(x + c % k, T); if (own[p] >= 0) good = false; own[p] = i; } });
  const [x, y] = tiles.find(q => q[2] === 1) || [0, 0], at = (a, b) => own[mod(y + b, T) * T + mod(x + a, T)], beside = [at(1, 0), at(0, 1), at(-1, 0), at(0, -1)], corner = [at(1, 1), at(-1, 1), at(-1, -1), at(1, -1)];
  const wheel = new Set(beside).size < 4 ? 0 : beside.every((p, i) => p === corner[i]) ? 1 : beside.every((p, i) => p === corner[(i + 3) % 4]) ? -1 : 0; // which way do the four patches round the single stitch turn?
  const lines = [0, 1].map(d => sliced(tiles, T, d)), fewest = lines.map(l => min(...l)); return { n, T, tiles, wheel, lines, fewest, cuts: fewest.filter(c => !c).length, good: good && own.every(i => i >= 0) && count.every((c, k) => c === k) }; };
// The only two places that read data.json. First the results of the long searches; a sentence whose number is missing is left out.
const facts = ({ results: r = {}, tube8_min_sliced: slices, tube8_min_sliced_above_ring: above } = {}) => ({ slices, above, few: r.smallest_n_above_1?.wreath, wreath: r.solutions_for_n_2_to_7?.wreath || [], ribbon: r.solutions_for_n_2_to_7?.ribbon || [], long: Object.values(r.n7_programs?.ribbon || {}) });
// Then the patterns: wherever a list of [x, y, size] stands in the data, it is one. Smallest first, true wreaths before tubes before flat squares.
const lists = (d, out = []) => { const n = Array.isArray(d) && d.length > 9 && d.every(q => Array.isArray(q) && q.length === 3 && q.every(Number.isInteger)) ? max(...d.map(q => q[2])) : 0; if (n > 4 && n < 13 && d.length > side(n) / 2 && d.length < side(n) * 2) out.push(d); else if (d && typeof d === 'object') Object.values(d).forEach(v => lists(v, out)); return out; };
const read = d => lists(d).map(inspect).filter(t => t.good).sort((a, b) => a.n - b.n || a.cuts - b.cuts).map((t, id) => { const [x0, y0] = t.lines.map(l => max(0, l.indexOf(0))); return { id, n: t.n, cuts: t.cuts, flat: t.cuts === 2, tiles: t.tiles.map(([x, y, k]) => [mod(x - x0, t.T), mod(y - y0, t.T), k]) }; });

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
  let settle = 0, cut = [], least = 0, told = 0, mid = [0, 0], wasW = 0;      // glide to a multiple of this; patches cut by each line; the fewest the edges can cut; the number shown; middle of the ripple; how wide the picture was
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
    g.fillStyle = GOLD; const z = T / 36 * s; for (const o of [0, T]) { const a = (mod(round(from[0]), T) + o) * s - .2 * z, b = (mod(round(from[1]), T) + o) * s - .2 * z; for (let i = 0; i < T * s; i += 2 * z) { g.fillRect(a, i, .4 * z, 1.2 * z); g.fillRect(i, b, 1.2 * z, .4 * z); } }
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
    if (up > .2 && up < 1) { const tube = up < .66, q = tube ? (up - .2) / .46 : (up - .66) / .3, words = tube ? 'Two edges joined: a tube' : 'All four joined: a wreath'; g.globalAlpha = clamp(sin(PI * q) * 2.5); g.fillStyle = C.white; g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = '600 18px "Schibsted Grotesk", sans-serif'; 
      g.lineJoin = 'round'; g.lineWidth = 8; g.strokeStyle = C.felt; g.strokeText(words, w / 2, 11); g.fillText(words, w / 2, 11); g.globalAlpha = 1; } // a rim of felt keeps the words readable where the wreath comes up to them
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
    if (job && wasW !== w) for (const q of job.all) q.px = target(q); wasW = w; // the phone was turned: the loose patches move along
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
    if (job) { const m = job.all.length, got = job.all.filter(q => q.at).length; a = job.shown ? 'That is how they were.' : job.won ? job.own ? 'Every stitch is covered, and in your own way: it was different before!' : 'Every stitch is covered again. Well sewn!' : got ? `${Cap(got)} of ${WORD[m]} ${got > 1 ? 'are' : 'is'} in.` : `${Cap(m)} patches are out. Can you fit them back into the hole?`; b = live() ? 'Drag a patch into the hole, or tap it and then tap the place. Tap a patch in the hole to take it out again.' : `Ready for another hole, with ${WORD[level]} patches?`; }
    else if (fam === 1) { a = 'One partridge, a single stitch. The four patches around it always form a windmill.'; b = 'In a mirror it turns the other way. So no such pattern is its own mirror image.'; }
    else if (fam) { const k = fam, s = side(k); a = `${Cap(k)} ${GIFT[k]} of ${by(k)} stitches: ${kit.fmt(k ** 3)}. With all smaller ones: ${kit.fmt(s * s)}\u00a0= ${by(s)}.`; b = 'The sum is always a square number. Tap the same patch again to bring the others back.'; }
    else if (goal) { a = fresh ? `One patch of ${by(1)}, two of ${by(2)}, up to ${WORD[t.n]} of ${by(t.n)}. Drag the wreath sideways!` : 'Now it has no edges. Drag it sideways: the pattern runs round and round.'; b = fresh || !few ? 'The gold thread shows where the edges met. Tap a patch to count its family.' : `Even without edges, 2 to ${few - 1} sizes never fit. You need\u00a0${few}. The gold thread marks the old edges.`; }
    else { const c = told = cuts(); b = (least ? `Zero is impossible: this pattern fits only when ${t.cuts ? 'two' : 'its'} edges are joined. ` : 'Tap a patch to count its family. ') + 'Find the single stitch and tap it!';
      a = c > least ? `Laid flat, the edges cut ${c} patches. Drag it: can you get down to ${least || 'none'}?` : c ? `Only ${c} patches are cut: the fewest possible in this pattern.${joy < 3 ? ' Well found!' : ''}` : `One patch of ${by(1)}, two of ${by(2)}, up to ${WORD[t.n]} of ${by(t.n)}: no gaps, no overlaps.`; }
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
  root.append(say, E, main, game, size, help); say.style.minHeight = help.style.minHeight = '2.9em';
  const io = new IntersectionObserver(e => { seen = e[e.length - 1].intersectionRatio > .29; }, { threshold: .3 }); io.observe(E); // out of sight, nothing moves
  goal = 1; up = reduced ? 1 : -.25; open(t); run(); // the square cloth lies there for a moment, then it rolls itself up
  return () => { stop?.(); io.disconnect(); pic.stop(); };
};

// ---------- the search behind "Check it here" ----------
// Fills a sheet of W x H stitches whose opposite edges are joined, with left[k] patches of size k, in every possible way. With twin, the sheet is a ribbon with half a twist,
// H - 1 high and seen for two laps: every patch shows a second time, half of W further on and upside down, and the last level line is the wall.
const sewing = (W, H, left, twin = false) => {
  // Lines 0 .. H-1 are level, H .. H+W-1 upright. bare[i]: one bit for every bare stitch of line i; gaps[g], gaps[64 + g]: how many level, upright bare stretches have length g
  const n = left.length - 1, copies = twin ? 2 : 1, bare = new Int32Array(H + W), gaps = new Int32Array(128), known = new Map(), fullW = 2 ** W - 1, fullH = 2 ** H - 1, S = { steps: 0, found: 0, begun: 0 };
  bare.fill(fullW, 0, H); bare.fill(twin ? fullH >> 1 : fullH, H); if (twin) bare[H - 1] = 0; gaps[W] = twin ? H - 1 : H; gaps[64 + (twin ? H - 1 : H)] = W;
  // lost[i]: a patch of size k is n - k short of the biggest one. A line that loses more than n in all needs one patch more; allow: how many of those there may be, level and upright
  const lost = new Int32Array(H + W), price = Int32Array.from({ length: 200 }, (_, v) => max(0, ceil(v / n) - 1)), paid = [0, 0], allow = [1e9, 1e9];
  const turn = (v, s, w, full) => s ? (v << s | v >>> w - s) & full : v, up = v => 31 - Math.clz32(~v & v + 1), down = (v, w) => Math.clz32(~(v << 32 - w)); // turn a line round; bare stitches at its lower, at its upper end
  const weight = left.map((_, k) => left.slice(0, k).reduce((a, b) => a * (b + 1), 1)); let miss = 0, key = 0, a = null; left.forEach((c, k) => { miss += copies * c * k; key += c * weight[k]; });
  // a[g]: at least how many of the patches left fill a stretch of length g? (99: impossible)
  const least = () => { a = known.get(key); if (a) return; known.set(key, a = new Uint8Array(64).fill(99)); a[0] = 0; for (let k = 1; k <= n; k++) for (let i = left[k] * copies; i; i--) for (let g = 63; g >= k; g--) a[g] = min(a[g], a[g - k] + 1); };
  const cover = (i, w, full, h, p, k, c) => { const m = turn((1 << k) - 1, p, w, full), v = bare[i] | m; bare[i] ^= m; paid[h >> 6] -= price[lost[i]]; paid[h >> 6] += price[lost[i] += c * (n - k)];
    if (v === full) { gaps[h + w] -= c; gaps[h + w - k] += c; } // a stretch falls apart into two (c = 1) or grows together again (c = -1)
    else { const d = down(turn(v, p ? w - p : 0, w, full), w), u = up(turn(v, (2 * w - p - k) % w, w, full)); gaps[h + d + k + u] -= c; gaps[h + d] += c; gaps[h + u] += c; } };
  const one = (x, y, k, c) => { for (let j = 0, r = y, u = H + x; j < k; j++) { cover(r, W, fullW, 0, x, k, c); cover(u, H, fullH, 64, y, k, c); if (++r === H) r = 0; if (++u === H + W) u = H; } };
  const put = (x, y, k, c) => { one(x, y, k, c); if (twin) one((x + W / 2) % W, H - 1 - y - k, k, c); left[k] -= c; miss -= copies * c * k; key -= c * weight[k]; least(); };
  const fits = (x, y, k) => { const m = turn((1 << k) - 1, x, W, fullW), more = n - k; for (let j = 0, i = y; j < k; j++) { if ((bare[i] & m) !== m) return false; if (++i === H) i = 0; }
    let p = paid[0], q = paid[1]; for (let j = 0, r = y, c = H + x; j < k; j++) { p += price[lost[r] + more] - price[lost[r]]; q += price[lost[c] + more] - price[lost[c]]; if (++r === H) r = 0; if (++c === H + W) c = H; } return p <= allow[0] && q <= allow[1]; };
  // The counting trick: the patches left cross `miss` lines in each direction, and the bare stretches need at least `sum`. Too few? Then there is no hope.
  const hope = () => { for (let d = 0; d < 2; d++) { let sum = 0; for (let g = d ? H : W; g; g--) if (gaps[64 * d + g]) sum += gaps[64 * d + g] * a[g]; if (sum > miss) return false; } return true; };
  const X = new Int32Array(99), Y = new Int32Array(99), O = new Int32Array(99), todo = new Int32Array(99), at = new Int32Array(99); let depth = -1;
  // A bare stitch with covered ones beside it and above (or below) it is a corner: its patch must have its own corner there. Which corner leaves the fewest choices?
  const look = () => { S.steps++; const D = ++depth; todo[D] = at[D] = 0; if (!miss) { S.found++; return; } let few = 99;
    for (let y = 0; y < H; y++) { const v = bare[y]; if (v) for (let l = 0; l < 2; l++) { const edge = v & ~bare[l ? (y + 1) % H : (y + H - 1) % H]; if (edge) for (let r = 0; r < 2; r++) for (let c = edge & ~turn(v, r ? W - 1 : 1, W, fullW); c; c &= c - 1) {
      const x = 31 - Math.clz32(c & -c), g = r ? down(turn(edge, W - 1 - x, W, fullW), W) : up(turn(edge, (W - x) % W, W, fullW)), shut = !(v >> (r ? x - g + W : x + g) % W & 1); // shut: walls on both sides, so the patches must add up to g
      let count = 0, set = 0; for (let k = shut ? min(g, n) : n; k; k--) if (left[k] && (!shut || a[g - k] < 99) && fits(r ? (x - k + 1 + W) % W : x, l ? (y - k + 1 + H) % H : y, k)) { count++; set |= 1 << k; }
      if (!count) { todo[D] = 0; return; } if (count < few) { few = count; X[D] = x; Y[D] = y; O[D] = l * 2 + r; todo[D] = set; if (count === 1) return; } } } } };
  const lift = patches => { for (let i = patches.length; i--;) put(...patches[i], -1); };
  return { S, allow, lift, bareLine: i => bare[i] > 0,
    lay: patches => { least(); for (let i = 0; i < patches.length; i++) { const [x, y, k] = patches[i]; if (left[k] && fits(x, y, k)) put(x, y, k, 1); else { lift(patches.slice(0, i)); return false; } } return true; }, // false: they do not even fit
    begin: () => { S.begun++; if (hope()) look(); },
    go: more => { for (const end = S.steps + more; depth >= 0;) { const D = depth, r = O[D] & 1, l = O[D] & 2, place = (k, c) => put(r ? (X[D] - k + 1 + W) % W : X[D], l ? (Y[D] - k + 1 + H) % H : Y[D], k, c); // at most so many steps; true when every way has been tried
      if (at[D]) { place(at[D], -1); at[D] = 0; } if (S.steps >= end) return false; if (!todo[D]) { depth--; continue; } const k = 31 - Math.clz32(todo[D]); todo[D] ^= 1 << k; place(at[D] = k, 1); if (hope()) look(); } return true; } }; };
// the single stitch at (0, y) with its windmill of four patches
const mill = ([a, b, c, d], y, W, H) => [[0, y, 1], [1, y, a], [W + 1 - b, y + 1, b], [W - c, y + 1 - c, c], [0, y - d, d]].map(([x, z, k]) => [x % W, mod(z, H), k]);
const mills = function* (n) { for (let a = n; a > 1; a--) for (let b = n; b > 1; b--) for (let c = n; c > 1; c--) for (let d = n; d > 1; d--) yield [a, b, c, d]; };

Checks['01'] = async (data, say, kit) => {
  const known = facts(data), by = k => `${k}\u00a0×\u00a0${k}`, sum = (a, f = v => v) => a.reduce((s, v) => s + f(v), 0), F = kit.fmt, many = (c, one, more = one + 's') => `${F(c)} ${c === 1 ? one : more}`;
  const all = lists(data).map(inspect), bad = all.filter(t => !t.good).length; if (bad || !all.length) await say(all.length ? `${bad} of the ${all.length} patterns in the data ${bad > 1 ? 'have' : 'has'} a gap, an overlap or a wrong patch!` : 'There is no pattern in the data!', false);
  // 1. the patterns of this page
  const shown = read(data).map(t => inspect(t.tiles)); for (const n of new Set(shown.map(t => t.n))) { const list = shown.filter(t => t.n === n), T = side(n), some = c => list.filter(t => t.cuts === c), start = l => l.length === 1 ? 'One of them' : Cap(l.length) + ' of them', [wreath, tube] = [some(0), some(1)];
    await say(`Sizes 1 to ${n}, ${list.length > 1 ? list.length + ' patterns: in each,' : 'one pattern:'} every one of the ${F(T * T)} stitches is covered exactly once, by one patch of ${by(1)}, two of ${by(2)}, and so on up to ${WORD[n]} of ${by(n)}.`, list.every(t => t.good));
    if (wreath.length) await say(`${start(wreath)} can never be opened without cutting a patch: each of the ${T} upright and ${T} level lines goes through at least ${WORD[min(...wreath.flatMap(t => t.fewest))]}.`, wreath.every(t => min(...t.fewest) > 0));
    if (tube.length) { // level lines that cut nothing split a tube into rings; a ring can be turned by itself
      const c = min(...tube.map(t => max(...t.fewest))), rings = min(...tube.map(({ tiles, lines }) => { const d = lines[0].includes(0) ? 0 : 1, zero = lines[d].flatMap((c, i) => c ? [] : [i]); return max(...zero.map((z, i) => min(...sliced(tiles.filter(q => mod(q[d] - z, T) < (zero[i + 1] ?? zero[0] + T) - z), T, 1 - d)))); }));
      await say(`${start(tube)} can be opened into a tube, but no further: each of the ${T} cuts along the tube goes through at least ${WORD[c]} patches, or ${WORD[rings]} if you turn its rings against each other first.`, rings > 0 && (n !== 8 || c === (known.slices ?? c) && rings === (known.above ?? rings))); } }
  const turn = d => shown.filter(t => t.wheel === d).length; await say(`In ${shown.length > 1 ? `all ${shown.length} patterns` : 'it'} the four patches around the single stitch form a windmill: ${turn(1)} turn one way, ${turn(-1)} the other. A mirror would swap the two, so none is its own mirror image.`, shown.length > 0 && !turn(0));
  // 2. small cases from scratch: every windmill to begin with, the rest in every possible way
  const door = document.querySelector('[data-key="01"]'); let clock = performance.now(); const rest = async () => { if (performance.now() - clock > 40) { do await kit.wait(door?.hidden ? 300 : 0); while (door?.hidden); clock = performance.now(); } }; // whoever leaves the door finds the search waiting
  const tryAll = async (S, starts) => { for (const p of starts) { if (S.lay(p)) { S.begin(); while (!S.go(500)) await rest(); S.lift(p); } await rest(); } return S.S; }, upTo = n => Array.from({ length: n + 1 }, (_, k) => k);
  const first = r => [1, 2, 3].every(i => [...r.slice(i), ...r.slice(0, i)].join('') <= r.join('')), wreath = (T, left, all) => tryAll(sewing(T, T, left), [...mills(left.length - 1)].filter(r => all || first(r)).map(r => mill(r, 0, T, T))); // quarter turns of a windmill need no second try
  const test = await wreath(16, [0, 1, 0, 3, 2, 3, 2, 1], true); await say(`Now a search from scratch. First a test that it can find something: one patch of size 1, three of 3, two of 4, three of 5, two of 6 and one of 7 do fit on a wreath of ${by(16)}. It finds ${many(test.found, 'way')}, not counting mirror images.`, test.found > 0);
  const none = found => found ? `${many(found, 'solution')}!` : 'no solution', and = a => a.join(', ').replace(/, ([^,]+)$/, ' and $1'), small = []; for (let n = 2; n <= 6; n++) small.push(await wreath(side(n), upTo(n)));
  await say(`Wreaths of 2, 3, 4, 5 and 6 sizes: ${and(small.map(r => r.begun))} windmills to begin with, then every possible way to go on. That takes ${F(sum(small, r => r.steps))} steps and gives ${none(sum(small, r => r.found))}.`, small.every((r, i) => r.found === known.wreath[i]));
  // 3. seven sizes on the wreath
  const n = 7, T = side(n), m = v => mod(v, T), squares = upTo(n).slice(1).map(k => k * k), S1 = sewing(T, T, upTo(n)), one = []; S1.allow[1] = 0; // no column may cross more than five
  for (const [b, s, t, d] of [[6, 7, 7, 7], [7, 6, 7, 7]]) for (let i = 0; i < s; i++) for (let j = 0; j < t; j++) one.push([[0, 0, 1], [m(1 - b), 1, b], [m(-i), 1 + b, s], [m(-j), 1 + b + s, t], [0, T - d, d]]);
  await say(`Seven sizes, ${by(T)} stitches. A patch of size k lies in k columns of stitches. So the ${T} columns cross ${squares.join(' + ')} = ${sum(squares)} patches, ${sum(squares) / T} each on average. Fewer than ${T / n} is impossible, and ${T / n} means four patches of ${by(7)}.`, sum(squares) === 5 * T);
  const r1 = await tryAll(S1, one); await say(`Case 1: every column crosses exactly five. Then the column of the single stitch is 1 + 6 + 7 + 7 + 7. ${F(one.length)} ways to begin, ${many(r1.steps, 'step')}: ${none(r1.found)}. If every row crosses exactly five, turn the wreath by a quarter: the same case.`, !r1.found && r1.begun === one.length);
  await say(`Case 2: some column and some row cross four patches of ${by(7)} each. They share one, so all seven lie in a cross. This takes a few seconds.`);
  const ways = [], S2 = sewing(T, T, upTo(n)); for (let a = -6; a < 7; a++) for (let b = -6; b < 7; b++) for (let c = -6; c < 7; c++) if (max(0, a, b, c) - min(0, a, b, c) < 7) ways.push([a, b, c]); // how far the other three of a line are shifted against the shared one
  const id = ([a, b, c]) => (a * 13 + b) * 13 + c, flips = ways.map(([a, b, c]) => [[a, b, c], [-a, -b, -c], [c, b, a], [-c, -b, -a]].map(id)), pair = (p, q) => p * 1e4 + q; let crosses = 0;
  for (let i = 0; i < ways.length; i++) { const u = ways[i], U = flips[i], post = [[0, 0, 7], [m(u[0]), 7, 7], [m(u[1]), 14, 7], [m(u[2]), 21, 7]]; S2.lay(post);
    for (let j = 0; j < ways.length; j++) { const v = ways[j], V = flips[j], me = pair(U[0], V[0]); // of a cross and its mirror images and turns we need only one; a level ring without a step can be turned by itself
      if (V[0] ? !U[0] || max(pair(U[1], V[2]), pair(U[2], V[1]), pair(U[3], V[3]), pair(V[0], U[0]), pair(V[2], U[1]), pair(V[1], U[2]), pair(V[3], U[3])) > me : u[0] || max(id([0, -u[1], -u[2]]), id([0, u[1] - u[2], -u[2]]), id([0, u[2] - u[1], u[2]])) > U[0]) continue;
      crosses++; const beam = [[7, m(v[0]), 7], [14, m(v[1]), 7], [21, m(v[2]), 7]]; if (!S2.lay(beam)) continue;
      for (const d of [0, 1]) { S2.allow[d] = 0; for (let q = 0; q < T; q++) if (!S2.bareLine(d * T + q)) S2.allow[d]++; } // each line of four pays for one patch above five on another line
      S2.begin(); while (!S2.go(500)) await rest(); S2.lift(beam); } S2.lift(post); await rest(); }
  const r2 = S2.S; await say(`${F(crosses)} crosses, ${F(r2.begun)} of them possible, ${many(r2.steps, 'step')}: ${none(r2.found)}.${r1.found + r2.found ? '' : ' So seven sizes never fit on a wreath.'}`, !r2.found && r1.found + r2.found === known.wreath[5]);
  await say('A flat cloth or a tube that fits can always be closed into a wreath. So up to seven sizes never fit there either.', !r1.found && !r2.found);
  // 4. the ribbon with half a twist
  let turns = 0, hits = 0, upto = 5; for (let n = 2; n <= upto; n++) { const T = side(n), starts = []; for (let y = 1; 2 * y < T; y++) for (const r of mills(n)) if (y + r[0] <= T && y + 1 + r[1] <= T && y + 1 >= r[2] && y >= r[3]) starts.push(mill(r, y, 2 * T, T + 1)); const r = await tryAll(sewing(2 * T, T + 1, upTo(n), true), starts); turns += r.begun; hits += r.found; }
  await say(`Ribbons with half a twist, of 2, 3, 4 and 5 sizes: ${F(turns)} windmills to begin with, ${none(hits)}.`, hits === sum(known.ribbon.slice(0, upto - 1)));
  await say(`Not checked here: six and seven sizes on the ribbon. ${known.long.length > 1 ? `For seven, ${WORD[known.long.length]} separate programs on a larger computer tried ${and(known.long.sort((a, b) => a - b).map(v => F(round(v / 1e6))))} million positions and found ${known.ribbon[5] ? many(known.ribbon[5], 'solution') : 'nothing'}.` : ''}`);
  const lean = [2, 3, 4, 5, 6, 7].filter(n => { const T = n * (n + 1) / 2; for (let a = 1; a < T; a++) if (Number.isInteger(Math.sqrt(T * T - a * a))) return true; }); // a slanted grid closes up only where T, a and b make a right triangle
  await say(`Not checked here either: on wreaths of ${and(lean)} sizes, all patches could also lean at the same angle. Another program tried that and found nothing.`);
};
}
