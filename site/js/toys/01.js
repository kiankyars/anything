// A partridge tiling as needlework: slide it, roll it up into a wreath, take patches out and fit them back in.
{
const { max, min, abs, round, floor, ceil, sin, cos, hypot, PI } = Math, TAU = 2 * PI, GOLD = '#f3b52f', SEAM = 'rgba(40,5,12,.6)';
const side = n => n * (n + 1) / 2, mod = (a, m) => ((a % m) + m) % m, ease = t => t * t * (3 - 2 * t), clamp = t => max(0, min(1, t));
const WORD = ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'eleven', 'twelve'], Cap = n => WORD[n][0].toUpperCase() + WORD[n].slice(1);
const GIFT = ['', 'partridge', 'turtle doves', 'French hens', 'calling birds', 'gold rings', 'geese', 'swans', 'maids', 'ladies', 'lords', 'pipers', 'drummers'];
const BOW = ['.RRR.......RRR.', 'RRRRR.....RRRRR', 'RDDRRR...RRRDDR', 'RDDDRRRRRRRDDDR', 'RRDDDRDDDRDDDRR', '.RRRRRDRDRRRRR.', '...RRRDDDRRR...', '...RRR.R.RRR...', '..RRR.....RRR..', '..RRR.....RRR..', '.RRR.......RRR.', '.RR.........RR.'];
// The one place that knows how data.json is laid out: a list of tilings; flat = its edges are straight seams.
const read = d => d.examples.map((e, id) => ({ id, n: e.n, flat: e.surface === 'flat', tiles: e.tiles }));

const blank = (w, h) => { const c = document.createElement('canvas'); c.width = w; c.height = h; return c; };
// one k x k patch with its seam, s pixels to a stitch; beyond the twelfth day: plain cloth
const patch = (k, s) => { const c = blank(k * s, k * s), g = c.getContext('2d'); if (k <= 12) Stitch.patch(g, k, 0, 0, s); else for (let i = 0; i < k * k; i++) Stitch.stitch(g, (i % k) * s, floor(i / k) * s, s, Stitch.THREAD[k % 2 ? 'R' : 'G']);
  g.strokeStyle = SEAM; g.lineWidth = max(2, s * .24); g.strokeRect(0, 0, k * s, k * s); return c; };
// a sheet of side T that repeats for ever, slid by (ox, oy): where a patch shows (one to four places)
const places = ([x, y, k], T, ox, oy) => { const X = mod(x - ox, T), Y = mod(y - oy, T), out = []; for (const a of X + k > T ? [X, X - T] : [X]) for (const b of Y + k > T ? [Y, Y - T] : [Y]) out.push([a, b]); return out; };

Toys['01'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, reduced } = kit, all = read(data), sizes = [...new Set(all.map(t => t.n))].sort((a, b) => a - b), rnd = Math.random;
  let t = all[0], T = side(t.n), ox = 0, oy = 0, vx = 0, vy = 0;             // the tiling; how far it is slid, in stitches; how fast
  let fam = 0, age = 9, up = 0, goal = 0, from = [0, 0], clock = 0, joy = 9;  // lit family; 0 flat .. 1 wreath
  let sheet = null, sewn = 0, skins = [], own = [], hold = null, job = null, knot = [0, 0, 0], level = 3, stop = null, later = null, seen = true;
  const say = el('p', { class: 'say', 'aria-live': 'polite' }), help = el('p', { class: 'dim' }), bow = Stitch.sprite(BOW, 10);

  /* ---------- cloth ---------- */
  const sew = s => { const c = blank(T * s, T * s), g = c.getContext('2d'), p = []; for (const q of t.tiles) for (const [x, y] of places(q, T, 0, 0)) g.drawImage(p[q[2]] ||= patch(q[2], s), x * s, y * s); c.p = p; return c; };
  const light = (g, s, x0, y0, count) => { if (!fam) return; let i = 0; g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = '700 15px "Schibsted Grotesk", sans-serif';
    for (const q of t.tiles) { const k = q[2], on = k === fam && (!count || age > ++i * .13); for (const [x, y] of places(q, T, x0, y0)) if (!on) { g.fillStyle = 'rgba(10,53,41,.8)'; g.fillRect(x * s, y * s, k * s, k * s); }
      else { g.strokeStyle = GOLD; g.lineWidth = max(2.5, s * .3); g.strokeRect(x * s, y * s, k * s, k * s); if (count && k > 2) { g.fillStyle = GOLD; g.fillRect(x * s, y * s, 22, 21); g.fillStyle = '#231a24'; g.fillText(i, x * s + 11, y * s + 11.5); } } } };
  // cloth for the wreath: five strengths of light, a margin all round, and gold running stitches where the edges are sewn together
  const NV = 60, NU = 28, dye = () => { const s = max(8, round(600 / T)), m = ceil(T / NU) + 1, one = blank(T * s, T * s), g = one.getContext('2d'); g.drawImage(sheet, 0, 0, T * s, T * s); light(g, s, 0, 0);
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
      else { g.fillStyle = Stitch.shade('#fffaf5', .45 + .4 * max(0, lit)); g.fillRect(-.55, -.55, 1.1, 1.1); } }
    g.setTransform(d, 0, 0, d, 0, 0);
    if (b > .8) { const y1 = L * cx - r * cy * sx, k = D / (D - r), W = w * .3 * ease((b - .8) / .2); knot = [r * sy * k + w / 2 - W / 2, y1 * k + w / 2 - W * .32, W]; g.drawImage(bow, knot[0], knot[1], W, W * .8); }
  };

  /* ---------- the puzzle: some patches are out and lie in the tray under the sheet ---------- */
  const tray = w => job ? round(2 * w / (t.n + 1)) + 18 : 0;
  const owners = () => { own = []; t.tiles.forEach((q, i) => { for (let a = 0; a < q[2]; a++) for (let b = 0; b < q[2]; b++) own[mod(q[1] + b, T) * T + mod(q[0] + a, T)] = i; }); };
  const around = i => { const [x, y, k] = t.tiles[i], out = []; for (let a = 0; a < k; a++) for (const [X, Y] of [[x + a, y - 1], [x + a, y + k], [x - 1, y + a], [x + k, y + a]]) if (!t.flat || (X >= 0 && Y >= 0 && X < T && Y < T)) out.push(own[mod(Y, T) * T + mod(X, T)]); return out; };
  const takeOut = m => { // the most compact and most varied of forty random clusters
    let best = null; for (let n = 0; n < 40; n++) { const set = [floor(rnd() * t.tiles.length)]; while (set.length < m) { const ring = set.flatMap(around).filter(i => !set.includes(i)); set.push(ring[floor(rnd() * ring.length)]); }
      const [x0, y0] = t.tiles[set[0]], near = v => mod(v + T / 2, T) - T / 2, q = set.map(i => [near(t.tiles[i][0] - x0), near(t.tiles[i][1] - y0), t.tiles[i][2]]), x = min(...q.map(p => p[0])), y = min(...q.map(p => p[1])), X = max(...q.map(p => p[0] + p[2])), Y = max(...q.map(p => p[1] + p[2]));
      const score = (X - x) * (Y - y) - 45 * new Set(q.map(p => p[2])).size; if (!best || score < best.score) best = { score, set, ox: t.flat ? 0 : x0 + floor((x + X - T) / 2), oy: t.flat ? 0 : y0 + floor((y + Y - T) / 2) }; }
    ({ ox, oy } = best); vx = vy = 0; fam = 0;
    job = { all: best.set.map(i => t.tiles[i]).sort((p, q) => q[2] - p[2]).map(([x, y, k]) => ({ k, home: [mod(x - ox, T), mod(y - oy, T)], at: null, px: null })), old: best.set.map(i => t.tiles[i]), held: null, sel: null, won: false, shown: false };
    job.free = new Set(job.all.flatMap(q => under(q.k, q.home))); job.mid = [0, 1].map(i => job.all.reduce((s, q) => s + q.home[i] + q.k / 2, 0) / m); joy = 9; for (const q of job.all) q.px = [...spot(q, q.home), 1]; pic.resize(); mode(); tell(); run(); };
  const under = (k, [x, y]) => Array.from({ length: k * k }, (_, i) => (y + floor(i / k)) * T + x + i % k);
  const spot = (q, [x, y]) => { const u = pic.w / T; return [(x + q.k / 2) * u, (y + q.k / 2) * u]; };
  const target = q => { if (q.at) return [...spot(q, q.at), 1]; // in the hole, or in its own place in the tray
    const w = pic.w, u = w / T; let f = 1, wide; do { wide = job.all.map(p => max(42, p.k * u * f + 10)); f -= .04; } while (f > .2 && wide.reduce((a, b) => a + b) > w); const gap = (w - wide.reduce((a, b) => a + b)) / 2, i = job.all.indexOf(q); return [gap + wide.slice(0, i).reduce((a, b) => a + b, 0) + wide[i] / 2, w + tray(w) / 2 + 5, f + .04]; };
  const fits = (q, X, Y, far) => { // the nearest place to (X, Y) where all of q lies on bare cells
    const taken = new Set(job.all.flatMap(p => p.at && p !== q ? under(p.k, p.at) : [])); let best = null, score = far; for (let x = max(0, ceil(X - far)); x <= min(T - q.k, X + far); x++) for (let y = max(0, ceil(Y - far)); y <= min(T - q.k, Y + far); y++) { const d = hypot(x - X, y - Y); if (d < score && under(q.k, [x, y]).every(c => job.free.has(c) && !taken.has(c))) { score = d; best = [x, y]; } } return best; };
  const put = (q, at) => { q.at = at; job.sel = null; if (job.all.every(p => p.at)) { job.won = true; joy = 0; level = min(9, level + 1);
      t = { ...t, tiles: t.tiles.filter(p => !job.old.includes(p)).concat(job.all.map(p => [mod(p.at[0] + ox, T), mod(p.at[1] + oy, T), p.k])) }; owners(); sewn = 0; } mode(); tell(); run(); };

  const pic = canvas(w => w + tray(w), (g, w) => {
    if (sewn !== w) { sewn = w; sheet = sew(max(6, ceil(w * g.getTransform().a / T))); if (up > 0) dye(); }
    if (up > 0) return space(g, w);
    const u = w / T; g.save(); g.beginPath(); g.rect(0, 0, w, w); g.clip(); for (const x of [-mod(ox, T), T - mod(ox, T)]) for (const y of [-mod(oy, T), T - mod(oy, T)]) if (x < T && y < T) g.drawImage(sheet, x * u, y * u, w, w);
    light(g, u, ox, oy, true); g.restore(); if (!job) return;
    for (const q of job.all) { const [x, y] = q.home; g.fillStyle = C.deep; g.fillRect(x * u, y * u, q.k * u, q.k * u); }
    g.fillStyle = 'rgba(255,250,245,.34)'; for (const c of job.free) g.fillRect((c % T + .5) * u - 1, (floor(c / T) + .5) * u - 1, 2, 2);
    const p = sheet.p, draw = q => { const s = q.k * u * q.px[2]; p[q.k] ||= patch(q.k, ceil(sheet.width / T)); g.drawImage(p[q.k], q.px[0] - s / 2, q.px[1] - s / 2, s, s); if (q === job.sel || q === job.held) { g.strokeStyle = GOLD; g.lineWidth = 3; g.strokeRect(q.px[0] - s / 2 - 2, q.px[1] - s / 2 - 2, s + 4, s + 4); } };
    for (const q of job.all) if (q !== job.held) draw(q);
    if (job.held) { if (job.snap) { g.strokeStyle = GOLD; g.lineWidth = 3; g.strokeRect(job.snap[0] * u, job.snap[1] * u, job.held.k * u, job.held.k * u); } draw(job.held); }
    if (joy < 3) for (const q of t.tiles) for (const [x, y] of places(q, T, ox, oy)) { const f = joy * 1.5 - hypot(x + q[2] / 2 - job.mid[0], y + q[2] / 2 - job.mid[1]) / T; if (f > 0 && f < 1) { g.strokeStyle = GOLD; g.globalAlpha = sin(PI * f); g.lineWidth = 4; g.strokeRect(x * u, y * u, q[2] * u, q[2] * u); g.globalAlpha = 1; } }
  }, 'A square of stitched patches, one of side 1, two of side 2, three of side 3 and so on');

  /* ---------- time ---------- */
  const run = () => { stop ||= loop((_, dt) => { if (!seen) return;
    let busy = age < 2; clock += dt; age += dt;
    if (up !== goal) { const was = ease(up); up = goal > up ? min(goal, up + dt / 3) : max(goal, up - dt / 2.2); if (goal) oy += (ease(up) - was) * T / 2; else { const m = t.flat ? T : 1, k = 1 - Math.exp(-dt * 4); ox += (round(ox / m) * m - ox) * k; oy += (round(oy / m) * m - oy) * k; vx = vy = 0; if (!up) { ox = round(ox / m) * m; oy = round(oy / m) * m; } } busy = true; if (!up && later) { const f = later; later = null; f(); } }
    if (!hold) { const k = Math.exp(-dt * 1.8), idle = up === 1 && !reduced; vx = (idle ? .9 : 0) + (vx - (idle ? .9 : 0)) * k; vy = (idle ? .45 : 0) + (vy - (idle ? .45 : 0)) * k; ox += vx * dt; oy += vy * dt; if (abs(vx) + abs(vy) > .05) busy = true; }
    if (job) { joy += dt; if (joy < 3) busy = true; for (const q of job.all) if (q !== job.held) { const to = target(q), k = reduced ? 1 : 1 - Math.exp(-dt * (q.at ? 16 : 9)); for (let i = 0; i < 3; i++) { q.px[i] += (to[i] - q.px[i]) * k; } if (hypot(to[0] - q.px[0], to[1] - q.px[1]) > .4) busy = true; else q.px = to; } }
    pic.redraw(); if (!busy && up < 1) { stop?.(); stop = null; } }); };

  /* ---------- fingers ---------- */
  const find = (x, y) => { // which patch is here? on the wreath: ask the nearest cell of cloth first
    let X, Y; if (up > 0) { for (let i = cells.length; i-- && X === undefined;) { const [, cx, cy, ax, ay, bx, by, nz, , c, r] = cells[i], D = ax * by - ay * bx, p = ((x - cx) * by - (y - cy) * bx) / D, q = ((y - cy) * ax - (x - cx) * ay) / D; if (nz > 0 && abs(p) <= .5 && abs(q) <= .5) { X = (c + p + .5) * T / NV + ox; Y = (r + q + .5) * T / NU + oy; } } if (X === undefined) return null; }
    else { X = x * T / pic.w + ox; Y = y * T / pic.w + oy; }
    let best = null, score = 1e9; const slack = 11 * T / pic.w; for (const q of t.tiles) for (const o of [0, T]) for (const p of [0, T]) { const [a, b, k] = q, d = hypot(max(a - mod(X, T) - o, 0, mod(X, T) + o - a - k), max(b - mod(Y, T) - p, 0, mod(Y, T) + p - b - k)), v = d === 0 ? k : d < (k < 4 ? slack : 0) ? k + d : 1e9; if (v < score) { score = v; best = q; } } return best; };
  const tap = (x, y) => { if (up === 1 && x > knot[0] && x < knot[0] + knot[2] && y > knot[1] && y < knot[1] + knot[2] * .8) return flat(); const q = find(x, y), k = q ? q[2] : 0; fam = k === fam ? 0 : k; age = reduced ? 9 : 0; if (up > 0) dye(); tell(); run(); };
  const grab = (x, y) => { let best = null, score = 26; for (const q of job.all) { const s = q.k * pic.w / T * q.px[2] / 2, d = max(abs(x - q.px[0]), y > pic.w && !q.at ? 0 : abs(y - q.px[1])) - s; if ((y > pic.w) === !q.at && d < (q.at ? 4 : score)) { score = d; best = q; } } return best; };
  const poke = (q, x, y) => { const u = pic.w / T, s = job.sel; if (q && !q.at) job.sel = s === q ? null : q; else if (q) q.at = null; else if (s) { const at = fits(s, x / u - s.k / 2, y / u - s.k / 2, s.k / 2 + 2.5); if (at) return put(s, at); say.textContent = `The ${s.k}\u00a0×\u00a0${s.k} patch does not fit there.`; return; } tell(); };
  const E = pic.el; E.style.touchAction = 'pan-y';
  E.addEventListener('pointerdown', e => { if (!e.isPrimary || e.button) return; const p = pic.at(e); hold = { p, q: p, far: 0, time: e.timeStamp, piece: job && !job.won ? grab(...p) : null }; vx = vy = 0; try { E.setPointerCapture(e.pointerId); } catch { } });
  E.addEventListener('pointermove', e => { if (!hold) return; const [x, y] = pic.at(e), [X, Y] = hold.q, w = pic.w; hold.far = max(hold.far, hypot(x - hold.p[0], y - hold.p[1])); if (hold.far < 7) return;
    if (job) { const q = hold.piece; if (!q) return; if (job.held !== q) { job.held = q; q.at = null; job.sel = null; } const u = w / T, Y1 = y - (e.pointerType === 'mouse' ? 0 : q.k * u / 2 + 24); q.px = [x, Y1, 1]; job.snap = fits(q, x / u - q.k / 2, Y1 / u - q.k / 2, max(2.2, 20 / u)); run(); return; }
    let dx, dy; if (up > 0) { const c = w / 2, r = max(.15 * w, hypot(x - c, y - c)), turn = mod(Math.atan2(y - c, x - c) - Math.atan2(Y - c, X - c) + PI, TAU) - PI; dx = turn * r / (w * .32) * T / TAU; dy = -(hypot(x - c, y - c) - hypot(X - c, Y - c)) / (w / TAU) * T / TAU; } else { dx = (x - X) * T / w; dy = (y - Y) * T / w; }
    const dt = max(.008, (e.timeStamp - hold.time) / 1000); vx += (-dx / dt - vx) * .35; vy += (-dy / dt - vy) * .35; ox -= dx; oy -= dy; hold.q = [x, y]; hold.time = e.timeStamp; run(); if (reduced) pic.redraw(); });
  E.addEventListener('pointerup', e => { if (!hold) return; const h = hold; hold = null; if (job) { const q = job.held; job.held = null; if (q) job.snap ? put(q, job.snap) : tell(); else if (h.far < 7 && !job.won) poke(h.piece, ...h.p); job.snap = null; run(); return; } if (h.far < 7) tap(...h.p); else { const c = 60; vx = max(-c, min(c, vx)); vy = max(-c, min(c, vy)); if (e.timeStamp - h.time > 90) vx = vy = 0; run(); } });
  E.addEventListener('pointercancel', () => { hold = null; if (job) job.held = job.snap = null; run(); });

  /* ---------- words and buttons ---------- */
  const by = k => `${k}\u00a0×\u00a0${k}`;
  const tell = () => { let a, b = '';
    if (job) { const m = job.all.length, got = job.all.filter(q => q.at).length; a = job.shown ? 'That is how they were.' : job.won ? 'Every stitch is covered again. Well sewn!' : got ? `${Cap(got)} of ${WORD[m]} in place.` : `${Cap(m)} patches fell out. Can you fit them back into the hole?`; b = 'Drag a patch into the hole, or tap it and then tap the place. Tap a patch in the hole to take it out again.'; }
    else if (fam) { const k = fam, s = side(k); a = `${Cap(k)} ${GIFT[k] || 'patches'}, ` + (k > 1 ? `${by(k)} stitches each: ${kit.fmt(k ** 3)}. With all the smaller ones ${kit.fmt(s * s)}, and that is ${by(s)}.` : 'a single stitch.'); }
    else if (goal) { a = 'Now it has no edges. Drag it: the pattern runs round and round.'; b = 'The gold thread shows where the edges were sewn together.'; }
    else { a = `One patch of ${by(1)}, two of ${by(2)}, three of ${by(3)}, up to ${WORD[t.n]} of ${by(t.n)}: no gaps, no overlaps.`; b = 'Tap a patch to count its family.'; }
    say.textContent = a; help.textContent = b; };
  const mode = () => { const won = job && (job.won || job.shown); main.hidden = !!job; size.hidden = !!job; game.hidden = !job; E.style.touchAction = job || goal ? 'none' : 'pan-y'; outBtn.textContent = `Take ${WORD[level]} out`; rollBtn.textContent = goal ? 'Lay it flat' : 'Roll it up';
    showBtn.textContent = won ? `Take ${WORD[level]} out` : 'Show me'; showBtn.className = won ? 'gold' : ''; otherBtn.textContent = won ? 'Roll it up' : 'Other patches'; };
  const quit = () => { job = null; joy = 9; pic.resize(); mode(); tell(); run(); };
  const open = x => { t = x; T = side(t.n); ox = oy = vx = vy = fam = sewn = 0; from = [0, 0]; owners(); mode(); tell(); pic.redraw(); };
  const flat = f => { goal = 0; later = f || null; if (reduced) up = 0; if (!up) { later = null; f?.(); } mode(); tell(); run(); };
  const curl = () => { if (job) quit(); goal = 1; from = [ox, oy]; dye(); if (reduced) up = 1; mode(); tell(); run(); };
  const rollBtn = button('', () => goal ? flat() : curl(), 'gold'), outBtn = button('', () => flat(() => takeOut(level)));
  const nextBtn = button('Another one', () => { const same = all.filter(q => q.n === t.n); open(same[(same.findIndex(q => q.id === t.id) + 1) % same.length]); }, 'alt');
  const showBtn = button('', () => { if (job.won || job.shown) return takeOut(level); for (const q of job.all) q.at = q.home; job.sel = null; job.shown = true; mode(); tell(); run(); });
  const otherBtn = button('', () => job.won || job.shown ? curl() : takeOut(level)), main = btns(rollBtn, outBtn), game = btns(showBtn, otherBtn, button('Stop', quit, 'alt'));
  const size = stepper('Sizes', sizes, sizes.indexOf(t.n), v => open(all.find(q => q.n === v)), v => '1 to ' + v); size.append(nextBtn);
  root.append(say, E, main, game, size, help); say.style.minHeight = '2.9em';
  const io = new IntersectionObserver(e => { seen = e[0].isIntersecting; }); io.observe(E);
  goal = up = 1; open(t); run();
  return () => { stop?.(); io.disconnect(); pic.stop(); };
};

Checks['01'] = async (data, say) => { await say('to do', true); };
}
