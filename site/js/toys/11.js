// Eleven pipers piping: charm the longest snake on a board whose opposite edges are joined, flat or rolled up into a wreath.
{
// The only place that knows the layout of data.json -> { n: { snake: {path, best, sure, ways}, ring: the same } }. sure: 2 proved, 1 by complete search, 0 only the longest found so far; ways: how many longest ones there are, if known.
const read = data => Object.fromEntries(data.table.map(t => { const n = t.n, side = k => ({ path: data.snakes[k][n].map(([r, c]) => r * n + c), best: t[k], ways: t[k + 'Count'], sure: /^proved/.test(t[k + 'Status']) ? 2 : /search/.test(t[k + 'Status']) ? 1 : 0 }); return [n, { snake: side('open'), ring: side('closed') }]; }));
const mod = (a, n) => ((a % n) + n) % n, mix = (a, b, t) => a + (b - a) * t, clamp = t => Math.max(0, Math.min(1, t)), ease = t => t * t * (3 - 2 * t), TAU = Math.PI * 2;
const STEP = [[0, 1], [1, 0], [0, -1], [-1, 0]]; // right, down, left, up as [row, column]
const near = (n, q) => { const r = q / n | 0, c = q % n; return [r * n + (c + 1) % n, ((r + 1) % n) * n + c, r * n + (c + n - 1) % n, ((r + n - 1) % n) * n + c]; };
// The staircase dance on boards of 6, 9, 12, …: right, down, right, down, … for 2n - 3 steps; then over to the next staircase, either straight on (x x x) or one step and a turn back (x Y Y); and so on until all n/3 staircases are used.
// Eight ways to start, two at every crossing. Read from its other end, a dance is again a dance: of these two only one is kept.
const BACK = { R: 'L', L: 'R', D: 'U', U: 'D' };
const dances = n => { const m = n / 3 - 1, all = []; if (n % 3 || n < 6) return all;
  for (const start of ['RD', 'RU', 'UR', 'UL', 'LD', 'LU', 'DR', 'DL']) for (let i = 0; i < 2 ** m; i++) { let [x, y] = start, word = (x + y).repeat(n - 2) + x;
    for (let j = 0; j < m; j++) { if (i >> j & 1) { word += x + BACK[y] + BACK[y]; [x, y] = [BACK[y], BACK[x]]; } else word += x + x + x; word += (y + x).repeat(n - 2); }
    if (word > [...word].reverse().map(c => BACK[c]).join('')) { const path = [0]; for (const c of word) path.push(near(n, path[path.length - 1])['RDLU'.indexOf(c)]); all.push(path); } } return all; };
// every picture that shifting, turning and mirroring makes out of some snakes, each written as a row of 0 and 1
const pictures = (n, snakes) => { const all = new Set(), draw = (path, f, a, b) => { const board = new Uint8Array(n * n); for (const q of path) { let r = q / n | 0, c = q % n; if (f & 1) r = n - 1 - r; if (f & 2) c = n - 1 - c; if (f & 4) [r, c] = [c, r]; board[(r + a) % n * n + (c + b) % n] = 1; } return board.join(''); };
  for (const path of snakes) if (!all.has(draw(path, 0, 0, 0))) for (let f = 0; f < 8; f++) for (let a = 0; a < n; a++) for (let b = 0; b < n; b++) all.add(draw(path, f, a, b)); return all; };
const TUNE = [7, 8, 7, 5, 3, 2, 3, 5, 3, 2, 0, -1, 0, 2, 3, 2, 0, -1, 0, null, null, -5, null, null, 7, 8, 11, 12, 11, 8, 7, 8, 7, 5, 3, 2, 3, 2, 0, -1, 0, 2, 0, null, null, null, null, null], SCALE = [0, 2, 3, 5, 7, 8, 11, 12]; // half tones above A

Toys['11'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, canvas, loop, sound, reduced, fmt } = kit, { THREAD, shade } = Stitch, B = read(data), sizes = Object.keys(B).map(Number).sort((a, b) => a - b);
  let n = sizes.includes(11) ? 11 : sizes[0], path = [], ring = false, example = 'ring', past = [];       // the snake: squares from tail to head
  let shown = 0, speed = 0, m = 1, goal = 1, spin = .4, roll = 0, flow = 0, clock = 0, win = 9, bump = null, tongue = 0, music = false, note = 0, noteAt = 0, dirty = true, seen = true, met = false, lag = .016, swayed = 0;
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em;text-wrap:balance' }), help = el('p', { class: 'dim', style: 'min-height:2.9em;text-wrap:balance' }), record = {}, known = {}; let which = 0; // record: the person's best on every board; which: the staircase dance shown now
  const more = () => known[n] ||= { dances: dances(n), alone: B[n].ring.sure === 2 || B[n].ring.ways <= 8 * n * n && B[n].ring.ways === pictures(n, [B[n].ring.path]).size }; // alone: every longest ring is a picture of this one (sure 2: that is proved, too)
  const tones = (hex, lo, hi, k = 12) => Array.from({ length: k }, (_, i) => shade(hex, lo + (hi - lo) * i / (k - 1)));
  const FIR = tones(C.light, .42, 1.12), NEEDLE = tones('#2f9a74', .42, 1.16) /* the fir tree of the front page */, INSIDE = tones(C.deep, .7, 1.3), RED = tones(THREAD.R, .55, 1.25, 6), CREAM = tones(C.white, .62, 1, 6), GOLD = tones(C.gold, .6, 1.12, 6), EDGE = shade(THREAD.D, .58), LINE = shade(C.deep, .74), DARK = shade(C.light, .66);

  // ---- the snake as a curve: place s = 0 is the middle of its first square, s = i the middle of square i. X, Y never jump: they run on beyond the edges.
  let X = [], Y = [], turnsX = 0, turnsY = 0;
  const lay = () => { X = []; Y = []; path.forEach((q, i) => { if (!i) { X.push(q % n + .5); Y.push((q / n | 0) + .5); return; } const d = STEP[Math.max(0, near(n, path[i - 1]).indexOf(q))]; X.push(X[i - 1] + d[1]); Y.push(Y[i - 1] + d[0]); });
    if (ring) { const d = STEP[Math.max(0, near(n, path[path.length - 1]).indexOf(path[0]))], e = path.length - 1; turnsX = X[e] + d[1] - X[0]; turnsY = Y[e] + d[0] - Y[0]; } };
  const mid = (A, turn, i) => { const len = path.length; if (ring) return A[mod(i, len)] + Math.floor(i / len) * turn; return i < 0 ? 2 * A[0] - (A[1] ?? A[0]) : i >= len ? 2 * A[len - 1] - (A[len - 2] ?? A[len - 1]) : A[i]; };
  const curve = (A, turn, s) => { const i = Math.round(s), t = s - i + .5, c = mid(A, turn, i), p = (mid(A, turn, i - 1) + c) / 2, q = (mid(A, turn, i + 1) + c) / 2; return (1 - t) * (1 - t) * p + 2 * t * (1 - t) * c + t * t * q; };
  const at = s => [curve(X, turnsX, s), curve(Y, turnsY, s)], length = () => ring ? path.length : Math.max(0, path.length - 1);
  // cut the body into short pieces; f(three points in a row, colour band, thickness, distance from the tail)
  const pieces = f => { const end = Math.min(shown, length()), closed = ring && shown >= length(), base = closed ? flow : 0, d = n > 14 ? .5 : n > 7 ? .25 : .125; if (end <= 0) return;
    let p = at(base); for (let s = 0, e; s < end - 1e-6; s = e) { e = Math.min(end, s + (s < 1.5 ? .125 : d)); const q = at(base + e); f([p, at(base + (s + e) / 2), q], Math.floor(s * 2 + .01) & 1, Math.min(1, .36 + s * .43), s); p = q; } };
  const golden = s => { const b = B[n][ring ? 'ring' : 'snake']; return path.length >= b.best && !example && s > length() - win * path.length / .9; };
  const headAt = () => { const e = ring && shown >= length() ? flow : Math.min(shown, length()), [x, y] = at(e), [u, v] = path.length > 1 ? at(e - .2) : [x - 1, y]; return [x, y, x - u, y - v]; };

  const drawHead = (g, x, y, angle, s, gold, bites) => { g.save(); g.translate(x, y); g.rotate(angle + Math.sin(clock * 2.6) * (reduced || bites ? 0 : .16));
    if (tongue > .05 && !bites) { const l = s * (.95 + .75 * tongue); g.strokeStyle = C.red; g.lineWidth = Math.max(1.5, s * .12); g.lineCap = 'round'; g.beginPath(); g.moveTo(s * .8, 0); g.lineTo(l, 0); g.lineTo(l + s * .28, -s * .22); g.moveTo(l, 0); g.lineTo(l + s * .28, s * .22); g.stroke(); }
    const blob = (k, c) => { g.fillStyle = c; g.beginPath(); g.ellipse(s * .18, 0, s * .92 * k, s * .74 * k, 0, 0, TAU); g.fill(); }; blob(1, EDGE); blob(.84, gold ? C.gold : THREAD.R);
    for (const side of [-1, 1]) { g.fillStyle = C.white; g.beginPath(); g.arc(s * .42, side * s * .36, s * .25, 0, TAU); g.fill(); g.fillStyle = C.ink; g.beginPath(); g.arc(s * .5, side * s * .36, s * .13, 0, TAU); g.fill(); } g.restore(); };

  // ---- the flat board, with a strip of the neighbouring squares beyond every edge
  const RIM = .74, free = q => !path.includes(q), touching = q => near(n, q).filter(p => !free(p));
  const kind = q => { const t = touching(q), head = path[path.length - 1], tail = path[0]; if (!t.length) return 0; if (t.length === 1 && (t[0] === head || t[0] === tail)) return 1; return t.length === 2 && path.length > 2 && t.includes(head) && t.includes(tail) ? 2 : 3; }; // 0 far away, 1 next step, 2 closes the ring, 3 would touch
  const star = Stitch.sprite(['...Y...', '...Y...', 'YYYYYYY', '.YYYYY.', '..YYY..', '.YY.YY.', '.Y...Y.'], 6);
  const flat = (g, w) => { const u = w / (n + 2 * RIM), o = RIM * u, own = !example && !ring && path.length; g.fillStyle = C.deep; g.fillRect(0, 0, w, w); g.save(); g.beginPath(); g.rect(0, 0, w, w); g.clip(); g.lineCap = g.lineJoin = 'round';
    for (let r = -1; r <= n; r++) for (let c = -1; c <= n; c++) { const q = mod(r, n) * n + mod(c, n), k = own && free(q) ? kind(q) : 0, x = o + c * u, y = o + r * u;
      g.fillStyle = k === 3 ? DARK : C.light; g.fillRect(x + .5, y + .5, u - 1, u - 1);
      if (k === 3) { const a = u * .13; g.strokeStyle = 'rgba(255,250,245,.42)'; g.lineWidth = Math.max(1.2, u * .05); g.beginPath(); g.moveTo(x + u / 2 - a, y + u / 2 - a); g.lineTo(x + u / 2 + a, y + u / 2 + a); g.moveTo(x + u / 2 + a, y + u / 2 - a); g.lineTo(x + u / 2 - a, y + u / 2 + a); g.stroke(); }
      if (k === 1 || k === 2) { g.fillStyle = k === 2 ? C.gold : C.white; g.beginPath(); g.arc(x + u / 2, y + u / 2, u * (k === 2 ? .2 : .13), 0, TAU); g.fill(); } }
    if (bump) for (const q of bump.touch) { g.strokeStyle = C.gold; g.lineWidth = Math.max(2, u * .09); g.strokeRect(o + (q % n) * u + 2, o + (q / n | 0) * u + 2, u - 4, u - 4); }
    const all = []; pieces((P, band, thick, s) => { const bx = Math.floor(P[1][0] / n) * n, by = Math.floor(P[1][1] / n) * n; for (const dx of [0, -n, n]) for (const dy of [0, -n, n]) { const x = P[1][0] - bx + dx, y = P[1][1] - by + dy;
      if (x > -RIM - .3 && x < n + RIM + .3 && y > -RIM - .3 && y < n + RIM + .3) all.push({ P: P.map(([X, Y]) => [o + (X - bx + dx) * u, o + (Y - by + dy) * u]), band, thick, s }); } });
    const line = ([p, q, r], c, t, cap = 'round', e = 0, d = 0) => { const k = e / (Math.hypot(r[0] - p[0], r[1] - p[1]) || 1), ex = (r[0] - p[0]) * k, ey = (r[1] - p[1]) * k; g.strokeStyle = c; g.lineWidth = t; g.lineCap = cap; g.beginPath(); g.moveTo(p[0] - ex - d, p[1] - ey - d); g.lineTo(q[0] - d, q[1] - d); g.lineTo(r[0] + ex - d, r[1] + ey - d); g.stroke(); };
    for (const p of all) line(p.P, EDGE, u * .66 * p.thick);
    for (const p of all) line(p.P, (golden(p.s) ? GOLD : RED)[4], u * .52 * p.thick);
    for (const p of all) if (p.band) line(p.P, CREAM[5], u * .52 * p.thick, 'butt', Math.max(.4, u * .035)); // a little longer than needed, so that no red shows through in the bends
    if (n < 15) for (const p of all) line(p.P, 'rgba(255,255,255,.3)', u * .09 * p.thick, 'butt', 0, u * .1);
    if (path.length) { const [x, y, dx, dy] = headAt(), hx = mod(x, n), hy = mod(y, n); for (const ax of [0, -n, n]) for (const ay of [0, -n, n]) if (hx + ax > -1.2 && hx + ax < n + 1.2 && hy + ay > -1.2 && hy + ay < n + 1.2) drawHead(g, o + (hx + ax) * u, o + (hy + ay) * u, Math.atan2(dy, dx), u * .46, golden(length()), ring); }
    if (win < 1.7) for (let q = 0; q < n * n; q++) if (free(q)) { const k = Math.sin(Math.PI * clamp((win - (q * 7 % 11) * .09) / .75)) * u * .8; if (k > 1) g.drawImage(star, o + (q % n + .5) * u - k / 2, o + ((q / n | 0) + .5) * u - k / 2, k, k); }
    g.fillStyle = 'rgba(9,44,34,.6)'; g.beginPath(); g.rect(0, 0, w, w); g.rect(o, o, n * u, n * u); g.fill('evenodd'); // the strip outside is only a view of the other side
    g.restore(); g.strokeStyle = 'rgba(255,250,245,.6)'; g.lineWidth = 1.5; g.setLineDash([5, 5]); g.strokeRect(o, o, n * u, n * u); g.setLineDash([]); };

  // fir needles: where each one starts in its little patch, where it points, how high, how light
  const dice = kit.rng(11), NEEDLES = Array.from({ length: 97 }, () => [.12 + .76 * dice(), .12 + .76 * dice(), dice() - .5, dice() * 1.5 - .75, .5 + dice(), Math.floor(dice() * 5) - 1]), SLICES = 64, TONES = [...FIR, ...INSIDE];

  // ---- the same board in space: rolled up into a tube, then bent into a ring. Everything is sorted into slices from far to near and painted in that order, many patches with one stroke of the brush.
  let V = new Float32Array(0), quads = new Int32Array(SLICES * 24), nextQuad = V, fir = new Int32Array(SLICES * 12), nextFir = V, needles = 2;
  const wreath = (g, w, h) => { const a = Math.max(.001, ease(clamp(m / .58))), b = Math.max(.001, ease(clamp((m - .36) / .64))), lean = ease(m), side = w * n / (n + 2 * RIM), D = 2.7 * w, zoom = 1 - .24 * Math.sin(Math.PI * b ** .6), midY = h * (.5 - .012 * lean);
    const rho = mix(side, TAU * w * .145, a) / TAU / a, R = mix(side, TAU * w * .294, b) / TAU / b, ma = Math.sin(Math.PI * a) / (Math.PI * a), mb = Math.sin(Math.PI * b) / (Math.PI * b), tilt = lean * (.62 + (reduced ? 0 : .12 * Math.sin(clock * .5))), yaw = lean * (reduced ? .15 : .2 * Math.sin(clock * .37));
    const q0 = rho * ma * Math.sin(roll), z0 = rho * ma * Math.cos(roll), x0 = R * mb * Math.sin(spin), y0 = R * mb * Math.cos(spin), ct = Math.cos(tilt), st = Math.sin(tilt), cy = Math.cos(yaw), sy = Math.sin(yaw);
    // around the tube by the angle with sine sa, around the ring by the angle with sine sf, lifted by up -> o: across, down, towards us, light, which way the surface faces (3 numbers), size
    const put = (sa, ca, sf, cf, up, V, o) => { const q = (rho + up) * sa - q0, z = (rho + up) * ca - z0, px = (R + q) * sf - x0, py = (R + q) * cf - y0, v = py * st + z * ct, Z = v * cy - px * sy, k = zoom * D / (D - Z), nx = sa * sf, ny = sa * cf, nv = ny * st + ca * ct, nz = nv * cy - nx * sy, nX = nx * cy + nv * sy, nY = ny * ct - ca * st;
      V[o] = w / 2 + (px * cy + v * sy) * k; V[o + 1] = midY + (py * ct - z * st) * k; V[o + 2] = Z; V[o + 3] = Math.max(0, .66 * nz - .42 * nX - .62 * nY); V[o + 4] = nX; V[o + 5] = nY; V[o + 6] = nz; V[o + 7] = k; };
    const spot = (x, y, up) => { const A = TAU * a * (y / n - .5) + roll, F = TAU * b * (x / n - .5) + spin, o = []; put(Math.sin(A), Math.cos(A), Math.sin(F), Math.cos(F), up, o, 0); return o; };
    const cut = Math.max(1, Math.round(29 / n)), N = n * cut, M = N + 1, slice = z => Math.max(0, Math.min(SLICES - 1, (z / w / 1.1 + .5) * SLICES | 0)); if (V.length !== M * M * 8) { V = new Float32Array(M * M * 8); nextQuad = new Int32Array(N * N); nextFir = new Int32Array(N * N * 2); }
    const sinF = [], cosF = []; for (let i = 0; i < M; i++) { const F = TAU * b * (i / N - .5) + spin; sinF.push(Math.sin(F)); cosF.push(Math.cos(F)); }
    for (let j = 0; j < M; j++) { const A = TAU * a * (j / N - .5) + roll, sa = Math.sin(A), ca = Math.cos(A); for (let i = 0; i < M; i++) put(sa, ca, sinF[i], cosF[i], 0, V, (j * M + i) * 8); }
    quads.fill(-1); fir.fill(-1); const hair = lean > .5 ? needles : 0;
    for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) { const p = (j * M + i) * 8, r = p + M * 8 + 8, front = (V[r] - V[p]) * (V[r - 7] - V[p + 9]) - (V[r - 8] - V[p + 8]) * (V[r + 1] - V[p + 1]) > 0; if (!front && m > .999) continue;
      const e = j * N + i, at = slice((V[p + 2] + V[r + 2]) / 2), light = Math.min(11, (V[p + 3] + V[r + 3]) * 5.6 + ((i + j) & 1) * .8 | 0), box = at * 24 + light + (front ? 0 : 12); nextQuad[e] = quads[box]; quads[box] = e;
      if (front) for (let t = 0; t < hair; t++) { const f = at * 12 + Math.max(0, Math.min(11, light + NEEDLES[(j * 31 + i * 7 + t * 53) % 97][5])); nextFir[e * 2 + t] = fir[f]; fir[f] = e * 2 + t; } }
    // the snake: outline, colour and a line of light for every piece
    const fat = Math.min(.56 * mix(side, TAU * w * .145, a) / n, mix(w, w * .05, lean)), gap = fat * 1.8, body = [];
    pieces((P, band, thick, s) => { const bx = Math.floor(P[1][0] / n) * n, by = Math.floor(P[1][1] / n) * n, [p, o, q] = P.map(([x, y]) => spot(x - bx, y - by, fat * .5)), nz = o[6], z = o[2] + nz * gap; if (nz < -.32) return;
      const t = fat * thick * o[7], l = Math.min(5, o[3] * 6 + .8 | 0), far = Math.abs(q[2] - p[2]), short = Math.hypot(q[0] - p[0], q[1] - p[1]) < t * .7; body.push([z, EDGE, t * 1.26, 'round', p, o, q, 0], [z + far + fat * .55, (band ? CREAM : golden(s) ? GOLD : RED)[l], t, short || n > 14 ? 'round' : 'butt', p, o, q, 0]); if (n < 15) body.push([z + far + fat * .8, 'rgba(255,255,255,.32)', t * .18, 'butt', p, o, q, t * .17]); });
    if (path.length) { const [x, y, dx, dy] = headAt(), bx = Math.floor(x / n) * n, by = Math.floor(y / n) * n, l = Math.hypot(dx, dy) || 1, p = spot(x - bx, y - by, fat * .6), q = spot(x - bx + dx / l * .1, y - by + dy / l * .1, fat * .6); if (p[6] > -.25) body.push([p[2] + p[6] * gap + fat * 2.2, null, fat * .86 * p[7], '', p, q]); }
    body.sort((p, q) => p[0] - q[0]); let next = 0; g.lineJoin = 'round';
    for (let at = 0; at < SLICES; at++) {
      for (let t = 0; t < 24; t++) { let e = quads[at * 24 + t]; if (e < 0) continue; g.fillStyle = TONES[t]; g.beginPath(); for (; e >= 0; e = nextQuad[e]) { const p = ((e / N | 0) * M + e % N) * 8, q = p + 8, s = p + M * 8, r = s + 8, cx = (V[p] + V[r]) / 2, cy = (V[p + 1] + V[r + 1]) / 2; // half a pixel larger, so that no seams show
        g.moveTo(V[p] + (V[p] > cx ? .5 : -.5), V[p + 1] + (V[p + 1] > cy ? .5 : -.5)); g.lineTo(V[q] + (V[q] > cx ? .5 : -.5), V[q + 1] + (V[q + 1] > cy ? .5 : -.5)); g.lineTo(V[r] + (V[r] > cx ? .5 : -.5), V[r + 1] + (V[r + 1] > cy ? .5 : -.5)); g.lineTo(V[s] + (V[s] > cx ? .5 : -.5), V[s + 1] + (V[s + 1] > cy ? .5 : -.5)); } g.fill(); }
      g.strokeStyle = LINE; g.lineWidth = mix(1, 1.7, lean); g.lineCap = 'butt'; g.beginPath(); for (let t = 0; t < 12; t++) for (let e = quads[at * 24 + t]; e >= 0; e = nextQuad[e]) { const i = e % N, j = e / N | 0, p = (j * M + i) * 8; if (i % cut === 0) { g.moveTo(V[p], V[p + 1]); g.lineTo(V[p + M * 8], V[p + M * 8 + 1]); } if (j % cut === 0) { g.moveTo(V[p], V[p + 1]); g.lineTo(V[p + 8], V[p + 9]); } } g.stroke();
      if (hair) { g.lineWidth = w * .0052; g.lineCap = 'round'; const tall = w * .03 * (lean - .5) * 2; for (let t = 0; t < 12; t++) { let f = fir[at * 12 + t]; if (f < 0) continue; g.strokeStyle = NEEDLE[t]; g.beginPath(); for (; f >= 0; f = nextFir[f]) { const e = f >> 1, i = e % N, j = e / N | 0, p = (j * M + i) * 8, s = p + M * 8, [ax, ay, bx, by, up] = NEEDLES[(j * 31 + i * 7 + (f & 1) * 53) % 97], ux = V[p + 8] - V[p], uy = V[p + 9] - V[p + 1], vx = V[s] - V[p], vy = V[s + 1] - V[p + 1], x = V[p] + ux * ax + vx * ay, y = V[p + 1] + uy * ax + vy * ay;
        g.moveTo(x, y); g.lineTo(x + ux * bx + vx * by + V[p + 4] * up * tall, y + uy * bx + vy * by + V[p + 5] * up * tall); } g.stroke(); } }
      for (const end = at === SLICES - 1 ? 1e9 : ((at + 1) / SLICES - .5) * 1.1 * w; next < body.length && body[next][0] < end; next++) { const [, c, wide, cap, p, o, q, d] = body[next]; if (!c) { drawHead(g, p[0], p[1], Math.atan2(o[1] - p[1], o[0] - p[0]), wide, golden(length()), ring); g.lineJoin = 'round'; continue; }
        g.strokeStyle = c; g.lineWidth = wide; g.lineCap = cap; const k = cap === 'butt' && !d ? wide * .06 : 0, a = k / (Math.hypot(p[0] - o[0], p[1] - o[1]) || 1), b = k / (Math.hypot(q[0] - o[0], q[1] - o[1]) || 1);
        g.beginPath(); g.moveTo(p[0] - d + (p[0] - o[0]) * a, p[1] - d + (p[1] - o[1]) * a); g.lineTo(o[0] - d, o[1] - d); g.lineTo(q[0] - d + (q[0] - o[0]) * b, q[1] - d + (q[1] - o[1]) * b); g.stroke(); } } };
  const picture = canvas(1, (g, w, h) => m > 0 ? wreath(g, w, h) : flat(g, w), 'The board with the snake');

  // ---- words
  const update = () => { const b = B[n], steps = more().dances, done = shown >= length(), s = b[ring ? 'ring' : 'snake'], long = path.length, best = el('b', {}, `${long} ${long === 1 ? 'square' : 'squares'}`), every = Array.from({ length: n * n }, (_, q) => q), stuck = !ring && long > 2 && !every.some(q => free(q) && [1, 2].includes(kind(q)));
    const limit = s.sure ? `The longest possible ${ring ? 'ring ' : ''}here is ${s.best}.` : `The longest found so far is ${s.best}.`;
    say.setAttribute('aria-live', done ? 'polite' : 'off');
    say.replaceChildren(...(!done && example ? [el('b', {}, shown < 1 ? '1 square' : `${Math.floor(shown) + 1} squares`), ' and growing …']
      : example && !ring && steps.length ? [best, s.sure ? ', the longest there is. ' : ', the longest found so far. ', `Staircase dance ${which + 1} of ${steps.length}. One more?`]
      : example ? [best, ring ? ', and it bites its own tail. ' : ' long, and it never touches itself. ', ring && more().alone ? 'No other ring is this long.' : s.ways ? `One of ${fmt(s.ways)} longest ${ring ? 'rings' : 'snakes'}.` : s.sure ? 'Nothing longer fits here.' : 'The longest found so far.']
      : !long ? ['Put a finger on any square and draw a snake.']
      : bump ? ['There the snake would touch itself. ', best, ' so far.']
      : long >= s.best ? [best, ring ? ' in a ring' : '', long > s.best ? '! That is longer than any found so far.' : s.sure ? '! That is the longest possible. You charmed it.' : '! As long as the longest found so far.', !goal && !ring && every.some(q => free(q) && kind(q) === 2) ? ' Now tap the gold dot.' : '']
      : ring ? ['It bites its own tail: a ring of ', best, '. ', limit]
      : stuck ? [best, ` and stuck. ${s.best} is possible.`, goal ? '' : n > 7 ? ' Drag back, or try a smaller board.' : ' Drag back and try another way.'] : [best, '. ', limit, record[n] > long + 2 ? ` Your best here: ${record[n]}.` : '']));
    help.textContent = music && example ? 'Now charm a snake and listen.' : goal ? 'Drag to turn the wreath. Tap it to roll it out and draw your own snake.' : example ? 'Draw your own: put a finger on any square. Out on the right is back on the left.' : 'Go out on the right and you come back on the left. A crossed square would touch the snake.';
    undo.disabled = !past.length; dirty = true; };
  const pipe = (s, half, t, dur, gain = .06) => { const c = s.ctx, f = 440 * 2 ** (half / 12), a = c.createGain(), wob = c.createOscillator(), deep = c.createGain(); a.connect(c.out); a.gain.setValueAtTime(0, t); a.gain.linearRampToValueAtTime(gain, t + .025); a.gain.setValueAtTime(gain, t + Math.max(.03, dur - .03)); a.gain.linearRampToValueAtTime(0, t + dur + .04);
    wob.frequency.value = 5.4; deep.gain.value = f * .007; wob.connect(deep); wob.start(t); wob.stop(t + dur + .06); for (const [k, v, type] of [[1, 1, 'triangle'], [2, .28, 'sine'], [3, .1, 'sine']]) { const o = c.createOscillator(), e = c.createGain(); o.type = type; o.frequency.value = f * k; e.gain.value = v; deep.connect(o.frequency); o.connect(e).connect(a); o.start(t); o.stop(t + dur + .06); } };

  // ---- the person's own snake
  const keep = () => { past.push({ path: path.slice(), ring, example }); if (past.length > 300) past.shift(); };
  const set = (p, r = false, e = null) => { path = p; ring = r; example = e; flow = 0; bump = null; lay(); };
  const grown = () => { speed = 14; if (!ring) record[n] = Math.max(record[n] || 0, path.length); shown = Math.max(0, Math.min(shown, length())); const b = B[n][ring ? 'ring' : 'snake']; if (path.length === b.best) { win = 0; const s = music && sound(); if (s) [0, 3, 7, 12].forEach((h, i) => pipe(s, h, s.now + .05 + i * .11, i === 3 ? .5 : .1)); } else { win = 9; const s = music && sound(); if (s) { const k = path.length - 1; pipe(s, SCALE[k % 8] + (k >> 3 & 1 ? 0 : -12), s.now, .09); } } };
  const step = q => { const long = path.length, head = path[long - 1]; if (q === head || ring) return; const i = path.indexOf(q);
    if (i >= 0) { if (i >= long - 4) { set(path.slice(0, i + 1)); shown = length(); win = 9; update(); } return; }
    const [r, c] = [q / n | 0, q % n]; if (!near(n, head).includes(q)) { // the finger cut a corner: go round it, on whichever side is allowed
      const around = near(n, head).filter(p => near(n, q).includes(p) && free(p) && kind(p) === 1 && touching(p)[0] === head); if (!around.length) return; add(around[0]); if (path[path.length - 1] === around[0] && near(n, around[0]).includes(q)) add(q); return; }
    add(q); };
  const add = q => { const head = path[path.length - 1], others = touching(q).filter(p => p !== head); if (!others.length) set([...path, q]); else if (others.length === 1 && others[0] === path[0] && path.length > 2) { set([...path, q], true); } else { bump = { touch: others, t: clock }; update(); return; } grown(); update(); };
  const cell = e => { const [x, y] = picture.at(e), u = picture.w / (n + 2 * RIM); return [Math.floor(y / u - RIM), Math.floor(x / u - RIM), y / u - RIM, x / u - RIM]; };
  const face = s => { const [x, y] = at(s); spin = -TAU * (x / n - .5) - .25; roll = -TAU * (y / n - .5) - .3; };
  const settle = () => { const p = past[past.length - 1]; if (p && p.path.join() === path.join() && p.ring === ring && p.example === example) past.pop(); update(); }; // nothing changed? then there is nothing to undo
  let hand = null; // what the finger is doing: { x, y, last place, turning?, moved? }
  const useful = q => example || ring || !path.length || !free(q) || near(n, path[0]).includes(q) || near(n, path[path.length - 1]).includes(q); // can a finger on this square draw something?
  const down = e => { if (m > 0 && m < 1 && (goal || example) || e.isPrimary === false || e.button > 0) return; const [x, y] = picture.at(e); picture.el.setPointerCapture?.(e.pointerId); if (m === 1) { hand = { x, y, turning: true, moved: 0 }; return; }
    if (m) { m = spin = roll = 0; dirty = true; } // somebody who cannot wait: the board lies flat at once
    const [r, c, fy, fx] = cell(e), q = mod(r, n) * n + mod(c, n); hand = { fx, fy }; keep();
    if (example || ring || !path.length) { set([q]); shown = 0; win = 9; update(); return; }
    if (path.length > 1 && q !== path[path.length - 1] && (q === path[0] || (free(q) && !near(n, path[path.length - 1]).includes(q) && near(n, path[0]).includes(q)))) { set(path.slice().reverse()); shown = length(); } // take hold of the other end
    const i = path.indexOf(q); if (i >= 0) { set(path.slice(0, i + 1)); shown = length(); win = 9; update(); } else if (near(n, path[path.length - 1]).includes(q)) step(q); else { say.textContent = 'Go on from the head or from the tail, square by square.'; past.pop(); hand = null; } };
  const move = e => { if (!hand || e.isPrimary === false) return; const [x, y] = picture.at(e); if (hand.turning) { const d = x - hand.x; hand.moved += Math.abs(d) + Math.abs(y - hand.y); spin -= d / picture.w * 3.4; hand.x = x; hand.y = y; dirty = true; return; }
    const [, , fy, fx] = cell(e), k = Math.ceil(Math.hypot(fx - hand.fx, fy - hand.fy) / .3); for (let i = 1; i <= k; i++) { const r = Math.floor(mix(hand.fy, fy, i / k)), c = Math.floor(mix(hand.fx, fx, i / k)); if (r < -1 || c < -1 || r > n || c > n) continue; const q = mod(r, n) * n + mod(c, n); if (q !== hand.q) { hand.q = q; step(q); } } hand.fx = fx; hand.fy = fy; };
  const up = e => { if (hand?.turning) { if (hand.moved < 8 && e.type === 'pointerup') turn(0); } else if (hand) settle(); hand = null; };
  for (const [t, f] of [['pointerdown', down], ['pointermove', move], ['pointerup', up], ['pointercancel', up]]) picture.el.addEventListener(t, f);
  picture.el.addEventListener('touchstart', e => { const [r, c] = cell(e.touches[0]); if ((!m || !goal && !example) && e.cancelable && useful(mod(r, n) * n + mod(c, n))) e.preventDefault(); }, { passive: false }); picture.el.style.cssText += ';touch-action:pan-y;max-width:max(300px,74vh);margin-inline:auto';
  picture.el.tabIndex = 0; picture.el.addEventListener('keydown', e => { const d = ['ArrowRight', 'ArrowDown', 'ArrowLeft', 'ArrowUp'].indexOf(e.key); if (d < 0 || m > 0) return; e.preventDefault(); keep(); if (example || ring || !path.length) { set([(n >> 1) * (n + 1)]); shown = 0; win = 9; } else step(near(n, path[path.length - 1])[d]); settle(); }); // on a computer

  // ---- buttons
  const turn = to => { goal = to; view.set(to); if (reduced) { m = to; if (to && path.length) face(ring ? flow : length()); } if (!to) { spin = mod(spin + Math.PI, TAU) - Math.PI; roll = mod(roll + Math.PI, TAU) - Math.PI; } update(); };
  const show = what => { const steps = more().dances; set(what === 'snake' && steps.length ? steps[which] : B[n][what].path, what === 'ring', what); win = 9; };
  const charm = what => { const now = music && sound(); if (example === what && shown < length()) { shown = length(); update(); return; } if (!example) keep(); if (what === 'snake' && example === what && more().dances.length) which = (which + 1) % more().dances.length; show(what); shown = reduced ? length() : 0; speed = length() / Math.max(1.6, Math.min(what === 'snake' && which && !music ? 3.4 : 8.6, length() * .11)); note = 0; if (now) noteAt = now.now + .05; update(); };
  const view = choice(['Flat', 'Wreath'], 1, i => turn(i)), undo = button('Undo', () => { const p = past.pop(); if (!p) return; set(p.path, p.ring, p.example); shown = length(); win = 9; update(); }, 'alt');
  view.append(undo, button('Clear', () => { if (path.length) keep(); set([]); shown = 0; win = 9; turn(0); }, 'alt'));
  const tune = button('Music', () => { music = !music; tune.setAttribute('aria-pressed', music); if (music) { const s = sound(); if (s) [0, 7, 12].forEach((h, i) => pipe(s, h, s.now + .03 + i * .12, .12)); } update(); }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  const size = stepper('Board', sizes, sizes.indexOf(n), v => { n = v; past = []; which = 0; show(ring ? 'ring' : 'snake'); shown = length(); update(); }, v => v + ' × ' + v); size.querySelector('output').style.minWidth = '4.4em'; size.append(tune);
  root.append(say, picture.el, view, btns(button('Charm a snake', () => charm('snake'), 'gold'), button('Charm a ring', () => charm('ring'))), size, help);

  // ---- time
  const eye = new IntersectionObserver(e => { seen = e[e.length - 1].isIntersecting; dirty = true; if (seen && !met && !reduced && e[e.length - 1].intersectionRatio > .6) { met = true; if (example && shown >= length()) charm(example); } }, { threshold: [0, .62] }); eye.observe(picture.el);
  const stop = loop((t, dt) => { clock = t; if (!seen) return;
    if (shown < length()) { const before = Math.floor(shown); shown = Math.min(length(), shown + speed * dt); dirty = true; if (example && (Math.floor(shown) !== before || shown >= length())) update();
      const s = example && music && sound(); if (s) { while (noteAt < s.now + .2) { let hold = 1; while (TUNE[(note + hold) % 48] === null) hold++; pipe(s, TUNE[note % 48], noteAt, .15 * hold); noteAt += .15 * hold; note += hold; } if (shown >= length()) { pipe(s, 0, noteAt, .7); pipe(s, 7, noteAt, .7, .03); } } }
    if (m !== goal) { m = goal > m ? Math.min(1, m + dt / 2.1) : Math.max(0, m - dt / 1.7); if (!goal) { const k = Math.max(0, 1 - dt * 3.2); spin *= k; roll *= k; if (m === 0) spin = roll = 0; } dirty = true; }
    if (goal && !reduced) { if (!hand) spin += dt * .16 * m; roll += dt * .11 * m; dirty = true; }
    if (ring && shown >= length() && !reduced) { flow = mod(flow + dt * 1.6, path.length); dirty = true; }
    if (win < 1.8) { win += dt; dirty = true; } if (bump && clock - bump.t > 1.3) { bump = null; update(); }
    const out = reduced ? .6 : Math.max(0, Math.sin((t % 2.6) / .42 * Math.PI)) * (t % 2.6 < .42); if (Math.abs(out - tongue) > .04) { tongue = out; dirty = true; } else if (!goal && path.length && !reduced && !ring && t - swayed > .05) { swayed = t; dirty = true; }
    if (goal && m === 1 && dt) { lag = mix(lag, dt, .04); if (lag > .03 && needles && t > 3) { needles--; lag = .016; } } // a slow phone gets a smoother wreath with fewer needles
    if (dirty) { dirty = false; picture.redraw(); } });
  show('ring'); shown = length(); face(reduced ? shown : 0); update();
  return () => { stop(); eye.disconnect(); picture.stop(); };
};

// ---- the check
// A snake is right when every square of it touches the square before and the square after, and no other square of the snake.
const right = (n, path, ring) => { const k = path.length, at = new Map(path.map((q, i) => [q, i])); if (at.size !== k || !path.every(q => Number.isInteger(q) && q >= 0 && q < n * n)) return false;
  return path.every((q, i) => { const want = ring ? [mod(i - 1, k), mod(i + 1, k)] : [i - 1, i + 1].filter(j => j >= 0 && j < k), got = near(n, q).filter(p => at.has(p)).map(p => at.get(p)); return got.length === want.length && want.every(j => got.includes(j)); }); };
// All snakes (or rings) of k or more squares, by a complete search that tries every way to grow from square 0. All squares are alike, so that is enough. The first step goes right and
// the first turn goes down, because the other cases are mirror images. It gives up a branch for three reasons only:
// 1. Waste. Count the sides between snake squares and empty squares in two ways: a ring of k squares leaves exactly 2n² - 3k pairs of empty squares side by side, a snake with two ends one less.
//    Once more pairs than that are certain to stay empty, the branch is dead.
// 2. Dead ends. A square with fewer than two ways in and out can never be part of a ring, and one without any way in never part of a snake. It is certain to stay empty, too.
// 3. Fair share, for rings. Look at one step of the snake: on its left and on its right lie two squares side by side; count the sides where both are empty. Every wasted pair is seen by at most two steps,
//    so all steps together see at most twice the waste. No ring can be above its own average all the way round: it has a square from which the count never gets ahead of the average. We may start there.
const hunt = async (n, k, ring, rest) => { const all = n * n, spare = 2 * all - 3 * k - (ring ? 0 : 1), need = ring ? 2 : 1, found = [], row = () => new Int32Array(all + 3); let len = 2, steps = 0, clock = performance.now(); if (spare < 0) return { found, steps };
  const side = new Int32Array(all * 4), is = new Uint8Array(all), path = row(), way = row(), tried = row(), waste = row(), seen = row(), marks = row(), straight = row(), gone = row(); // is: 0 open, 1 snake, 2 certain to stay empty (listed in gone)
  for (let q = 0; q < all; q++) near(n, q).forEach((p, i) => { side[q * 4 + i] = p; }); path[1] = is[0] = is[1] = straight[2] = 1;
  const empty = q => { const j = q * 4; return (is[side[j]] === 2) + (is[side[j + 1]] === 2) + (is[side[j + 2]] === 2) + (is[side[j + 3]] === 2); };
  const shut = (q, len) => { let top = marks[len], sum = waste[len], g = top; for (let i = q * 4, e = i + 4; i < e; i++) { const p = side[i]; if (!is[p]) { sum += empty(p); is[p] = 2; gone[top++] = p; } } // the snake has passed q: all open squares beside it stay empty
    while (g < top && sum <= spare) for (let i = gone[g++] * 4, e = i + 4; i < e; i++) { const p = side[i]; if (!is[p]) { const c = empty(p); if (4 - c < need) { sum += c; is[p] = 2; gone[top++] = p; } } } // and so do the dead ends this makes
    marks[len + 1] = top; waste[len + 1] = sum; };
  const open = (from, to) => { while (to > from) is[gone[--to]] = 0; }; if (!ring) shut(0, 1);
  const go = len => { for (let t = 1; t <= 65536; t++) { const head = path[len - 1], i = tried[len]++; // some thousand steps at a time, so that the page stays awake
    if (i > 3) { if (len === 2) { steps += t; return 0; } open(marks[len - 1], marks[len]); is[path[--len]] = 0; continue; }
    if (i === 3 && straight[len]) continue; // the first turn goes down, not up
    const q = side[head * 4 + i]; if (is[q]) continue; let bites = false, touches = false;
    for (let j = q * 4, e = j + 4; j < e; j++) { const p = side[j]; if (is[p] === 1 && p !== head) { if (ring && p === 0 && len > 2) bites = true; else touches = true; } }
    if (touches) continue; if (bites) { if (len + 1 >= k) found.push([...path.slice(0, len), q]); continue; }
    const now = way[len - 1], was = way[len - 2], sees = seen[len] + (len < 3 ? +(i === now) : was === now && now === i ? 2 : was === now || now === i || was !== i ? 1 : 0); // what the last step sees depends on the step before and the step after
    if (ring && sees * k > 2 * spare * (len - 1)) continue;
    if (!ring && len + 1 >= k) found.push([...path.slice(0, len), q]);
    is[q] = 1; shut(head, len); if (waste[len + 1] > spare) { is[q] = 0; open(marks[len], marks[len + 1]); continue; }
    path[len] = q; way[len] = i; straight[len + 1] = straight[len] && i === 0; len++; seen[len] = sees; tried[len] = 0; } steps += 65536; return len; };
  while (len = go(len)) if (performance.now() - clock > 40) { if (steps > 1.5e8) return { found: [], steps }; await rest(); clock = performance.now(); }
  return { found, steps }; };

Checks['11'] = async (data, say, kit) => {
  const { fmt, wait } = kit, start = performance.now(), B = read(data), sizes = Object.keys(B).map(Number), by = n => `${n} × ${n}`, list = a => a.length < 2 ? a.join() : a.slice(0, -1).join(', ') + ' and ' + a[a.length - 1], rest = () => wait(0), same = (a, b) => a.size === b.size && [...a].every(x => b.has(x)), top = s => Math.max(s.best, s.path.length);
  let ok = true, count = 0, squares = 0; for (const n of sizes) for (const what of ['snake', 'ring']) { const s = B[n][what]; count++; squares += s.path.length; ok &&= right(n, s.path, what === 'ring') && s.path.length === s.best; }
  await say(`Walked along all ${count} snakes and rings you can charm above, from ${by(sizes[0])} to ${by(sizes[sizes.length - 1])}, ${fmt(squares)} squares in all. ${ok ? 'Every square touches the one before and the one after and nothing else, also across the edges, and each is as long as the page says.' : 'At least one of them touches itself, is broken or has the wrong length.'}`, ok);

  // the longest rings on n × n: is there really only one, and is it the one that moves every row two squares to the right?
  const only = async n => { const s = B[n].ring, rule = []; for (let q = 0; q < n * n; q++) if (mod(q % n - 2 * (q / n | 0), n) % 3) rule.push(q); const { found, steps } = await hunt(n, top(s), true, rest), one = pictures(n, [s.path]);
    return { steps, ways: one.size, good: found.length > 0 && found.every(p => p.length === s.best) && same(pictures(n, found), one) && one.has(pictures(n, [rule]).values().next().value) && one.size === s.ways }; };
  const small = [], tiny = [5, 8]; for (const n of tiny) small.push(await only(n)); const fine = small.every(r => r.good);
  await say(`Only one longest ring, ${tiny.map(by).join(' and ')}: a complete search for rings of ${tiny.map(n => B[n].ring.best).join(' and ')} squares or more ${fine ? 'finds one single ring on each, in all its shifted, turned and mirrored places' : 'does NOT agree with the ring above'}.`, fine);
  for (const n of [11, 14]) { const r = await only(n), best = B[n].ring.best; await say(`${by(n)}: ${r.good ? `nothing longer than ${best}, and every ring of ${best} squares is the one you can charm above, shifted, turned or mirrored: ${r.ways} ways to lay it` : `the search does NOT agree with one single ring of ${best} squares`}. ${fmt(r.steps)} steps.`, r.good); }

  // the staircase dances
  let agree = true; for (const n of [6, 9]) { const s = B[n].snake, { found } = await hunt(n, top(s), false, rest), all = pictures(n, found); agree &&= found.length > 0 && found.every(p => p.length === s.best) && all.size === s.ways && same(all, pictures(n, dances(n))) && s.ways === dances(n).length * n * n; }
  await say(`Staircase dance, ${by(6)} and ${by(9)}: ${agree ? `a complete search finds exactly the ${dances(6).length} and ${dances(9).length} dances, not counting shifts, and nothing longer` : 'the search, the dances and the table do NOT agree'}.`, agree);
  let clean = true; const larger = [12, 15, 18]; for (const n of larger) { const d = dances(n); clean &&= d.every(p => right(n, p, false) && p.length === B[n].snake.best) && B[n].snake.ways === d.length * n * n; await wait(0); }
  await say(`Boards of ${list(larger)}: walked along all ${list(larger.map(n => dances(n).length))} dances. ${clean ? `They are clean snakes of ${list(larger.map(n => B[n].snake.best))} squares, exactly as many as the big search counted.` : 'They do NOT fit the table.'}`, clean);

  // how many longest snakes and rings there are on the small boards
  const line = async (ns, what) => { let good = true; const t = []; for (const n of ns) { const s = B[n][what], { found } = await hunt(n, top(s), what === 'ring', rest), ways = pictures(n, found).size; good &&= found.length > 0 && found.every(p => p.length === s.best) && ways === s.ways; t.push(`${s.best} (${fmt(ways)})`); } return { good, t: t.join(', ') }; };
  const up9 = [3, 4, 5, 6, 7, 8, 9], a = await line(up9, 'snake'); await say(`Longest snakes from ${by(3)} to ${by(9)}, and in brackets how many there are, counted from scratch: ${a.t}. ${a.good ? 'My other programs found the same.' : 'NOT what my other programs found.'}`, a.good);
  const c = await line(up9, 'ring'); await say(`The same for rings: ${c.t}. ${c.good ? 'Again they found the same.' : 'NOT what my other programs found.'}`, c.good);
  // the largest job: listing all longest snakes on 11 × 11 takes 27 million steps. A slow device only looks for a longer one, which takes 2 million.
  const quick = performance.now() - start < 2500, e = B[11].snake, x = await hunt(11, top(e) + (quick ? 0 : 1), false, rest), ways = pictures(11, x.found).size, fits = quick ? x.found.length > 0 && x.found.every(p => p.length === e.best) && ways === e.ways : !x.found.length && x.steps < 1.5e8;
  await say(`${by(11)}: a complete search ${fits ? `finds no snake with a head and a tail longer than ${e.best} squares${quick ? `, and ${fmt(ways)} ways to lay one of ${e.best}` : ''}` : 'for snakes with a head and a tail does NOT agree with the table'}. ${fmt(x.steps)} steps.${quick ? '' : ` To count all snakes of ${e.best} squares as well would take too long on this device.`}`, fits);
  await say('Not checked here: the single ring on 17 × 17 and beyond, which rests on a proof. For the other large boards, and so for most of the table: that nothing longer fits, and how many ways there are. That took long searches on a larger computer.');
};
}
