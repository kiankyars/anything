// Eleven pipers piping: charm the longest snake on a board whose opposite edges are joined, flat or rolled up into a wreath.
{
// The only place that knows the layout of data.json -> { n: { snake: {path, best, sure, old}, ring: the same } }. sure = proved or searched completely; old = the number in the encyclopedia.
const read = data => Object.fromEntries(data.table.map(t => { const n = t.n, side = k => ({ path: (data.snakes[k][n] || []).map(([r, c]) => r * n + c), best: t[k], old: t[k + 'Published'], sure: t[k + 'Status'] ? t[k + 'Status'] !== 'at least' : !!(t[k + 'Theorem'] || t[k + 'Searched']) });
  return [n, { snake: side('open'), ring: side('closed') }]; }));
const mod = (a, n) => ((a % n) + n) % n, mix = (a, b, t) => a + (b - a) * t, clamp = t => Math.max(0, Math.min(1, t)), ease = t => t * t * (3 - 2 * t), TAU = Math.PI * 2;
const STEP = [[0, 1], [1, 0], [0, -1], [-1, 0]]; // right, down, left, up as [row, column]
const near = (n, q) => { const r = q / n | 0, c = q % n; return [r * n + (c + 1) % n, ((r + 1) % n) * n + c, r * n + (c + n - 1) % n, ((r + n - 1) % n) * n + c]; };
const TUNE = [7, 8, 7, 5, 3, 2, 3, 5, 3, 2, 0, -1, 0, 2, 3, 2, 0, -1, 0, null, null, -5, null, null, 7, 8, 11, 12, 11, 8, 7, 8, 7, 5, 3, 2, 3, 2, 0, -1, 0, 2, 0, null, null, null, null, null], SCALE = [0, 2, 3, 5, 7, 8, 11, 12]; // half tones above A

Toys['11'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, canvas, loop, sound, reduced } = kit, { THREAD, shade } = Stitch, B = read(data), sizes = Object.keys(B).map(Number).sort((a, b) => a - b);
  let n = sizes.includes(11) ? 11 : sizes[0], path = [], ring = false, example = 'snake', past = [];       // the snake: squares from tail to head
  let shown = 0, speed = 0, m = 1, goal = 1, spin = .4, roll = 0, flow = 0, clock = 0, win = 9, bump = null, tongue = 0, music = false, note = 0, noteAt = 0, dirty = true, seen = true, met = false;
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), help = el('p', { class: 'dim', style: 'min-height:2.9em' });
  const tones = (hex, lo, hi, k = 12) => Array.from({ length: k }, (_, i) => shade(hex, lo + (hi - lo) * i / (k - 1)));
  const FIR = tones(C.light, .5, 1.5), FIR2 = tones('#23805f', .5, 1.45), INSIDE = tones(C.deep, .7, 1.3), RED = tones(THREAD.R, .55, 1.25, 6), CREAM = tones(C.white, .62, 1, 6), GOLD = tones(C.gold, .6, 1.12, 6), EDGE = '#4a0716';

  // ---- the snake as a curve: place s = 0 is the middle of its first square, s = i the middle of square i. X, Y never jump: they run on beyond the edges.
  let X = [], Y = [], turnsX = 0, turnsY = 0;
  const lay = () => { X = []; Y = []; path.forEach((q, i) => { if (!i) { X.push(q % n + .5); Y.push((q / n | 0) + .5); return; } const d = STEP[Math.max(0, near(n, path[i - 1]).indexOf(q))]; X.push(X[i - 1] + d[1]); Y.push(Y[i - 1] + d[0]); });
    if (ring) { const d = STEP[Math.max(0, near(n, path[path.length - 1]).indexOf(path[0]))], e = path.length - 1; turnsX = X[e] + d[1] - X[0]; turnsY = Y[e] + d[0] - Y[0]; } };
  const mid = (A, turn, i) => { const len = path.length; if (ring) return A[mod(i, len)] + Math.floor(i / len) * turn; return i < 0 ? 2 * A[0] - (A[1] ?? A[0]) : i >= len ? 2 * A[len - 1] - (A[len - 2] ?? A[len - 1]) : A[i]; };
  const curve = (A, turn, s) => { const i = Math.round(s), t = s - i + .5, c = mid(A, turn, i), p = (mid(A, turn, i - 1) + c) / 2, q = (mid(A, turn, i + 1) + c) / 2; return (1 - t) * (1 - t) * p + 2 * t * (1 - t) * c + t * t * q; };
  const at = s => [curve(X, turnsX, s), curve(Y, turnsY, s)], length = () => ring ? path.length : Math.max(0, path.length - 1);
  // cut the body into short pieces with their colour band and thickness; f(x0, y0, x1, y1, band, thickness, distance from the tail)
  const pieces = f => { const end = Math.min(shown, length()), closed = ring && shown >= length(), base = closed ? flow : 0, d = n > 14 ? .5 : .25; if (path.length && end <= 0) return;
    let [x, y] = at(base); for (let s = 0; s < end - 1e-6; s += d) { const e = Math.min(end, s + d), [u, v] = at(base + e); f(x, y, u, v, Math.floor(s * 2 + .01) & 1, Math.min(1, .4 + s * .45), s); x = u; y = v; } };
  const golden = s => { const b = B[n][ring ? 'ring' : 'snake']; return path.length >= b.best && !example && s > length() - win * path.length / .9; };
  const headAt = () => { const e = ring && shown >= length() ? flow : Math.min(shown, length()), [x, y] = at(e), [u, v] = path.length > 1 ? at(e - .2) : [x - 1, y]; return [x, y, x - u, y - v]; };

  const drawHead = (g, x, y, angle, s, gold, bites) => { g.save(); g.translate(x, y); g.rotate(angle + Math.sin(clock * 2.6) * (reduced || bites ? 0 : .16));
    if (tongue > .05 && !bites) { const l = s * (.95 + .75 * tongue); g.strokeStyle = C.red; g.lineWidth = Math.max(1.5, s * .12); g.lineCap = 'round'; g.beginPath(); g.moveTo(s * .8, 0); g.lineTo(l, 0); g.lineTo(l + s * .28, -s * .22); g.moveTo(l, 0); g.lineTo(l + s * .28, s * .22); g.stroke(); }
    const blob = (k, c) => { g.fillStyle = c; g.beginPath(); g.ellipse(s * .18, 0, s * .92 * k, s * .74 * k, 0, 0, TAU); g.fill(); }; blob(1, EDGE); blob(.84, gold ? C.gold : THREAD.R);
    for (const side of [-1, 1]) { g.fillStyle = C.white; g.beginPath(); g.arc(s * .42, side * s * .36, s * .25, 0, TAU); g.fill(); g.fillStyle = C.ink; g.beginPath(); g.arc(s * .5, side * s * .36, s * .13, 0, TAU); g.fill(); } g.restore(); };

  // ---- the flat board, with a strip of the neighbouring squares beyond every edge
  const RIM = .72, free = q => !path.includes(q), touching = q => near(n, q).filter(p => !free(p));
  const kind = q => { const t = touching(q), head = path[path.length - 1], tail = path[0]; if (!t.length) return 0; if (t.length === 1 && (t[0] === head || t[0] === tail)) return 1; return t.length === 2 && path.length > 2 && t.includes(head) && t.includes(tail) ? 2 : 3; }; // 0 far away, 1 next step, 2 closes the ring, 3 would touch
  const flat = (g, w) => { const u = w / (n + 2 * RIM), o = RIM * u, own = !example && !ring && path.length; g.fillStyle = C.deep; g.fillRect(0, 0, w, w); g.save(); g.beginPath(); g.rect(0, 0, w, w); g.clip(); g.lineCap = 'round';
    for (let r = -1; r <= n; r++) for (let c = -1; c <= n; c++) { const out = r < 0 || c < 0 || r === n || c === n, q = mod(r, n) * n + mod(c, n), k = own && free(q) ? kind(q) : 0, x = o + c * u, y = o + r * u;
      g.fillStyle = out ? '#0d3f31' : k === 3 ? '#124a3a' : C.light; g.fillRect(x + .5, y + .5, u - 1, u - 1);
      if (k === 3) { const a = u * .13; g.strokeStyle = out ? 'rgba(255,250,245,.2)' : 'rgba(255,250,245,.42)'; g.lineWidth = Math.max(1.2, u * .05); g.beginPath(); g.moveTo(x + u / 2 - a, y + u / 2 - a); g.lineTo(x + u / 2 + a, y + u / 2 + a); g.moveTo(x + u / 2 + a, y + u / 2 - a); g.lineTo(x + u / 2 - a, y + u / 2 + a); g.stroke(); }
      if (k === 1 || k === 2) { g.fillStyle = k === 2 ? C.gold : C.white; g.globalAlpha = out ? .55 : 1; g.beginPath(); g.arc(x + u / 2, y + u / 2, u * (k === 2 ? .2 : .13), 0, TAU); g.fill(); g.globalAlpha = 1; } }
    if (bump) for (const q of bump.touch) { g.strokeStyle = C.gold; g.lineWidth = Math.max(2, u * .09); g.strokeRect(o + (q % n) * u + 2, o + (q / n | 0) * u + 2, u - 4, u - 4); }
    const all = [], put = (x0, y0, x1, y1, band, thick, s) => { const mx = (x0 + x1) / 2, my = (y0 + y1) / 2, bx = Math.floor(mx / n) * n, by = Math.floor(my / n) * n; for (const dx of [0, -n, n]) for (const dy of [0, -n, n]) { const x = mx - bx + dx, y = my - by + dy; if (x > -RIM - .3 && x < n + RIM + .3 && y > -RIM - .3 && y < n + RIM + .3) all.push([o + (x0 - bx + dx) * u, o + (y0 - by + dy) * u, o + (x1 - bx + dx) * u, o + (y1 - by + dy) * u, band, thick, s, dx || dy]); } };
    pieces(put); const line = ([x0, y0, x1, y1], c, t) => { g.strokeStyle = c; g.lineWidth = t; g.beginPath(); g.moveTo(x0, y0); g.lineTo(x1, y1); g.stroke(); };
    for (const p of all) line(p, EDGE, u * .66 * p[5]);
    for (const p of all) { const k = p[7] ? 1 : 4; g.lineCap = 'butt'; const l = Math.hypot(p[2] - p[0], p[3] - p[1]) || 1, e = .6 / l, ex = (p[2] - p[0]) * e, ey = (p[3] - p[1]) * e; line([p[0] - ex, p[1] - ey, p[2] + ex, p[3] + ey], p[4] ? CREAM[p[7] ? 1 : 5] : golden(p[6]) ? GOLD[k] : RED[k], u * .52 * p[5]); }
    if (n < 15) for (const p of all) if (!p[7]) line([p[0] - u * .1, p[1] - u * .1, p[2] - u * .1, p[3] - u * .1], 'rgba(255,255,255,.3)', u * .09 * p[5]);
    if (path.length) { const [x, y, dx, dy] = headAt(), hx = mod(x, n), hy = mod(y, n); for (const ax of [0, -n, n]) for (const ay of [0, -n, n]) if (hx + ax > -1.2 && hx + ax < n + 1.2 && hy + ay > -1.2 && hy + ay < n + 1.2) { g.globalAlpha = ax || ay ? .5 : 1; drawHead(g, o + (hx + ax) * u, o + (hy + ay) * u, Math.atan2(dy, dx), u * .46, golden(length()), ring); } g.globalAlpha = 1; }
    g.restore(); g.strokeStyle = 'rgba(255,250,245,.55)'; g.lineWidth = 1.5; g.setLineDash([5, 5]); g.strokeRect(o, o, n * u, n * u); g.setLineDash([]); };

  // ---- the same board in space: rolled up into a tube, then bent into a ring
  const wreath = (g, w, h) => { const a = Math.max(.001, ease(clamp(m / .58))), b = Math.max(.001, ease(clamp((m - .36) / .64))), lean = ease(m), side = w * n / (n + 2 * RIM), D = 2.7 * w;
    const rho = mix(side, TAU * w * .148, a) / TAU / a, R = mix(side, TAU * w * .302, b) / TAU / b, ma = Math.sin(Math.PI * a) / (Math.PI * a), mb = Math.sin(Math.PI * b) / (Math.PI * b), tilt = lean * (.72 + (reduced ? 0 : .13 * Math.sin(clock * .5))), yaw = lean * (reduced ? .15 : .2 * Math.sin(clock * .37));
    const q0 = rho * ma * Math.sin(roll), z0 = rho * ma * Math.cos(roll), x0 = R * mb * Math.sin(spin), y0 = R * mb * Math.cos(spin), ct = Math.cos(tilt), st = Math.sin(tilt), cy = Math.cos(yaw), sy = Math.sin(yaw);
    // place (x, y) of the board, lifted by up -> [across, down, towards us, magnification, how much the surface faces us, light]
    const spot = (x, y, up) => { const A = TAU * a * (y / n - .5) + roll, F = TAU * b * (x / n - .5) + spin, sa = Math.sin(A), ca = Math.cos(A), sf = Math.sin(F), cf = Math.cos(F), q = (rho + up) * sa - q0, z = (rho + up) * ca - z0, px = (R + q) * sf - x0, py = (R + q) * cf - y0;
      const v = py * st + z * ct, k = D / (D - (v * cy - px * sy)), nx = sa * sf, ny = sa * cf, nv = ny * st + ca * ct, nz = nv * cy - nx * sy, nX = nx * cy + nv * sy, nY = ny * ct - ca * st;
      return [w / 2 + (px * cy + v * sy) * k, h / 2 + (py * ct - z * st) * k, v * cy - px * sy, k, nz, Math.max(0, -.42 * nX - .62 * nY + .66 * nz)]; };
    const cut = Math.max(1, Math.ceil(30 / n)), N = n * cut, V = [], keys = [], items = [];
    for (let j = 0; j <= N; j++) for (let i = 0; i <= N; i++) V.push(spot(i / cut, j / cut, 0));
    const add = (z, f) => { keys.push(Math.round((z + w) * 8) * 65536 + items.length); items.push(f); };
    for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) { const p = V[j * (N + 1) + i], q = V[j * (N + 1) + i + 1], r = V[(j + 1) * (N + 1) + i + 1], s = V[(j + 1) * (N + 1) + i], front = (r[0] - p[0]) * (s[1] - q[1]) - (s[0] - q[0]) * (r[1] - p[1]) > 0; if (!front && m > .999) continue;
      add((p[2] + r[2]) / 2, () => { const cx = (p[0] + r[0]) / 2, cy = (p[1] + r[1]) / 2, l = Math.min(11, (p[5] + r[5]) * 5.8 + ((i + j) & 1) * .9 | 0); g.fillStyle = front ? FIR[l] : INSIDE[l]; g.beginPath();
        for (const c of [p, q, r, s]) g.lineTo(c[0] + (c[0] > cx ? .5 : -.5), c[1] + (c[1] > cy ? .5 : -.5)); g.fill();
        if (front) { g.strokeStyle = C.deep; g.lineWidth = 1.1; g.beginPath(); if (i % cut === 0) { g.moveTo(p[0], p[1]); g.lineTo(s[0], s[1]); } if (j % cut === 0) { g.moveTo(p[0], p[1]); g.lineTo(q[0], q[1]); } g.stroke(); } }); }
    const fat = .56 * mix(side, TAU * w * .148, a) / n, gap = fat * 1.8;
    pieces((x0, y0, x1, y1, band, thick, s) => { const bx = Math.floor((x0 + x1) / 2 / n) * n, by = Math.floor((y0 + y1) / 2 / n) * n, p = spot(x0 - bx, y0 - by, fat * .45), q = spot(x1 - bx, y1 - by, fat * .45), nz = (p[4] + q[4]) / 2, z = (p[2] + q[2]) / 2; if (nz < -.3) return;
      const t = fat * thick * (p[3] + q[3]) / 2, l = Math.min(5, (p[5] + q[5]) * 3 + .6 | 0), stroke = (c, wide, cap, dx = 0, dy = 0) => { g.strokeStyle = c; g.lineWidth = wide; g.lineCap = cap; g.beginPath(); g.moveTo(p[0] + dx, p[1] + dy); g.lineTo(q[0] + dx, q[1] + dy); g.stroke(); };
      add(z + nz * gap * .55, () => stroke(EDGE, t * 1.28, 'round')); add(z + nz * gap, () => stroke(band ? CREAM[l] : golden(s) ? GOLD[l] : RED[l], t, n > 14 ? 'round' : 'butt')); if (n < 15) add(z + nz * gap * 1.3, () => stroke('rgba(255,255,255,.34)', t * .2, 'butt', -t * .16, -t * .2)); });
    if (path.length) { const [x, y, dx, dy] = headAt(), bx = Math.floor(x / n) * n, by = Math.floor(y / n) * n, l = Math.hypot(dx, dy) || 1, p = spot(x - bx, y - by, fat * .6), q = spot(x - bx + dx / l * .1, y - by + dy / l * .1, fat * .6); if (p[4] > -.25) add(p[2] + p[4] * gap * 1.9, () => drawHead(g, p[0], p[1], Math.atan2(q[1] - p[1], q[0] - p[0]), fat * .86 * p[3], golden(length()), ring)); }
    const order = Float64Array.from(keys).sort(); for (const k of order) items[k % 65536](); };
  const picture = canvas(1, (g, w, h) => m > 0 ? wreath(g, w, h) : flat(g, w), 'The board with the snake');

  // ---- words
  const update = () => { const b = B[n], done = shown >= length(), s = b[ring ? 'ring' : 'snake'], long = path.length, best = el('b', {}, `${long} ${long === 1 ? 'square' : 'squares'}`), stuck = !ring && long > 2 && !Array.from({ length: n * n }, (_, q) => q).some(q => free(q) && [1, 2].includes(kind(q)));
    const limit = s.sure ? `The longest possible ${ring ? 'ring ' : ''}here is ${s.best}.` : `The longest found so far is ${s.best}.`;
    say.setAttribute('aria-live', done ? 'polite' : 'off');
    say.replaceChildren(...(!done && example ? [el('b', {}, `${Math.floor(shown) + 1} squares`), ' and growing …']
      : example ? [best, ring ? ', and it bites its own tail. ' : ' long, and it never touches itself. ', s.sure ? 'Nothing longer fits here.' : 'The longest found so far.', ring && s.old && s.old !== s.best ? ` The encyclopedia says ${s.old}.` : '']
      : !long ? ['Put a finger on any square and draw a snake.']
      : bump ? ['There the snake would touch itself. ', best, ' so far.']
      : long >= s.best ? [best, long > s.best ? '! That is longer than any snake found so far.' : s.sure ? '! That is the longest possible. You charmed it.' : '! As long as the longest found so far.']
      : ring ? ['It bites its own tail: a ring of ', best, '. ', limit]
      : stuck ? [best, ', and stuck. ', limit, ' Drag back and try another way.'] : [best, ' long. ', limit]));
    help.textContent = music ? 'Now charm a snake and listen. No sound? Check the silent switch.' : goal ? 'Drag to turn the wreath. Tap it to roll it out and draw your own snake.' : 'Opposite edges are joined: leave on the right and you come back on the left. A square with a cross would touch the snake.';
    undo.disabled = !past.length; charmRing.disabled = !b.ring.path.length; dirty = true; };
  const pipe = (s, half, t, dur, gain = .06) => { const c = s.ctx, f = 440 * 2 ** (half / 12), a = c.createGain(), wob = c.createOscillator(), deep = c.createGain(); a.connect(c.out); a.gain.setValueAtTime(0, t); a.gain.linearRampToValueAtTime(gain, t + .025); a.gain.setValueAtTime(gain, t + Math.max(.03, dur - .03)); a.gain.linearRampToValueAtTime(0, t + dur + .04);
    wob.frequency.value = 5.4; deep.gain.value = f * .007; wob.connect(deep); wob.start(t); wob.stop(t + dur + .06); for (const [k, v, type] of [[1, 1, 'triangle'], [2, .28, 'sine'], [3, .1, 'sine']]) { const o = c.createOscillator(), e = c.createGain(); o.type = type; o.frequency.value = f * k; e.gain.value = v; deep.connect(o.frequency); o.connect(e).connect(a); o.start(t); o.stop(t + dur + .06); } };

  // ---- the person's own snake
  const keep = () => { past.push({ path: path.slice(), ring, example }); if (past.length > 300) past.shift(); };
  const set = (p, r = false, e = null) => { path = p; ring = r; example = e; flow = 0; bump = null; lay(); };
  const grown = () => { speed = 14; shown = Math.max(0, Math.min(shown, length())); const b = B[n][ring ? 'ring' : 'snake']; if (path.length === b.best) { win = 0; const s = music && sound(); if (s) [0, 3, 7, 12].forEach((h, i) => pipe(s, h, s.now + .05 + i * .11, i === 3 ? .5 : .1)); } else { win = 9; const s = music && sound(); if (s) { const k = path.length - 1; pipe(s, SCALE[k % 8] + (k >> 3 & 1 ? 0 : -12), s.now, .09); } } };
  const step = q => { const long = path.length, head = path[long - 1]; if (q === head || ring) return; const i = path.indexOf(q);
    if (i >= 0) { if (i >= long - 4) { set(path.slice(0, i + 1)); shown = length(); win = 9; update(); } return; }
    const [r, c] = [q / n | 0, q % n]; if (!near(n, head).includes(q)) { // the finger cut a corner: go round it, on whichever side is allowed
      const around = near(n, head).filter(p => near(n, q).includes(p) && free(p) && kind(p) === 1 && touching(p)[0] === head); if (!around.length) return; add(around[0]); if (path[path.length - 1] === around[0] && near(n, around[0]).includes(q)) add(q); return; }
    add(q); };
  const add = q => { const head = path[path.length - 1], others = touching(q).filter(p => p !== head); if (!others.length) set([...path, q]); else if (others.length === 1 && others[0] === path[0] && path.length > 2) { set([...path, q], true); } else { bump = { touch: others, t: clock }; update(); return; } grown(); update(); };
  const cell = e => { const [x, y] = picture.at(e), u = picture.w / (n + 2 * RIM); return [Math.floor(y / u - RIM), Math.floor(x / u - RIM), y / u - RIM, x / u - RIM]; };
  let hand = null; // what the finger is doing: { x, y, last place, turning?, moved? }
  const down = e => { if (m > 0 && m < 1) return; const [x, y] = picture.at(e); picture.el.setPointerCapture?.(e.pointerId); if (m === 1) { hand = { x, y, turning: true, moved: 0 }; return; }
    const [r, c, fy, fx] = cell(e), q = mod(r, n) * n + mod(c, n); hand = { fx, fy }; keep();
    if (example || ring || !path.length) { set([q]); shown = 0; win = 9; update(); return; }
    if (path.length > 1 && q !== path[path.length - 1] && (q === path[0] || (free(q) && !near(n, path[path.length - 1]).includes(q) && near(n, path[0]).includes(q)))) { set(path.slice().reverse()); shown = length(); } // take hold of the other end
    const i = path.indexOf(q); if (i >= 0) { set(path.slice(0, i + 1)); shown = length(); win = 9; update(); } else if (near(n, path[path.length - 1]).includes(q)) step(q); else { say.textContent = 'Go on from the head or from the tail, square by square.'; past.pop(); hand = null; } };
  const move = e => { if (!hand) return; const [x, y] = picture.at(e); if (hand.turning) { const d = x - hand.x; hand.moved += Math.abs(d) + Math.abs(y - hand.y); spin -= d / picture.w * 3.4; hand.x = x; hand.y = y; dirty = true; return; }
    const [, , fy, fx] = cell(e), k = Math.ceil(Math.hypot(fx - hand.fx, fy - hand.fy) / .3); for (let i = 1; i <= k; i++) { const r = Math.floor(mix(hand.fy, fy, i / k)), c = Math.floor(mix(hand.fx, fx, i / k)); if (r < -1 || c < -1 || r > n || c > n) continue; const q = mod(r, n) * n + mod(c, n); if (q !== hand.q) { hand.q = q; step(q); } } hand.fx = fx; hand.fy = fy; };
  const up = () => { if (hand?.turning && hand.moved < 8) turn(0); else if (hand && !hand.turning) { const p = past[past.length - 1]; if (p && p.path.join() === path.join() && p.ring === ring && p.example === example) past.pop(); update(); } hand = null; };
  for (const [t, f] of [['pointerdown', down], ['pointermove', move], ['pointerup', up], ['pointercancel', up]]) picture.el.addEventListener(t, f);
  picture.el.addEventListener('touchstart', e => { if (m === 0 && e.cancelable) e.preventDefault(); }, { passive: false }); // while drawing the page must not scroll

  // ---- buttons
  const turn = to => { goal = to; view.set(to); if (reduced) { m = to; } if (!to) { spin = mod(spin + Math.PI, TAU) - Math.PI; roll = mod(roll + Math.PI, TAU) - Math.PI; } update(); };
  const charm = what => { const now = music && sound(); if (example === what && shown < length()) { shown = length(); update(); return; } if (example !== what || path !== B[n][what].path) keep(); set(B[n][what].path, what === 'ring', what); win = 9; shown = reduced ? length() : 0; speed = length() / Math.max(1.6, Math.min(8.6, length() * .11)); note = 0; if (now) noteAt = now.now + .05; update(); };
  const view = choice(['Flat', 'Wreath'], 1, i => turn(i)), undo = button('Undo', () => { const p = past.pop(); if (!p) return; set(p.path, p.ring, p.example); shown = length(); win = 9; update(); }, 'alt');
  view.append(undo, button('Clear', () => { if (path.length) keep(); set([]); shown = 0; win = 9; turn(0); }, 'alt'));
  const charmRing = button('Charm a ring', () => charm('ring')), tune = button('Music', () => { music = !music; tune.setAttribute('aria-pressed', music); if (music) { const s = sound(); if (s) [0, 7, 12].forEach((h, i) => pipe(s, h, s.now + .03 + i * .12, .12)); } update(); }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  root.append(say, picture.el, view, btns(button('Charm a snake', () => charm('snake'), 'gold'), charmRing, tune), stepper('Board', sizes, sizes.indexOf(n), v => { n = v; past = []; set(B[n].snake.path, false, 'snake'); shown = length(); win = 9; update(); }, v => v + ' × ' + v), help);

  // ---- time
  const eye = new IntersectionObserver(e => { seen = e[e.length - 1].isIntersecting; dirty = true; if (seen && !met && !reduced && e[e.length - 1].intersectionRatio > .6) { met = true; if (example === 'snake' && shown >= length()) charm('snake'); } }, { threshold: [0, .62] }); eye.observe(picture.el);
  const stop = loop((t, dt) => { clock = t; if (!seen) return;
    if (shown < length()) { const before = Math.floor(shown); shown = Math.min(length(), shown + speed * dt); dirty = true; if (example && (Math.floor(shown) !== before || shown >= length())) update();
      const s = example && music && sound(); if (s) { while (noteAt < s.now + .2) { let hold = 1; while (TUNE[(note + hold) % 48] === null) hold++; pipe(s, TUNE[note % 48], noteAt, .15 * hold); noteAt += .15 * hold; note += hold; } if (shown >= length()) { pipe(s, 0, noteAt, .7); pipe(s, 7, noteAt, .7, .03); } } }
    if (m !== goal) { m = goal > m ? Math.min(1, m + dt / 2.1) : Math.max(0, m - dt / 1.7); if (!goal) { const k = Math.max(0, 1 - dt * 3.2); spin *= k; roll *= k; if (m === 0) spin = roll = 0; } dirty = true; }
    if (goal && !reduced) { if (!hand) spin += dt * .16 * m; roll += dt * .11 * m; dirty = true; }
    if (ring && shown >= length() && !reduced) { flow = mod(flow + dt * 1.6, path.length); dirty = true; }
    if (win < 1.2) { win += dt; dirty = true; } if (bump && clock - bump.t > 1.3) { bump = null; update(); }
    const out = reduced ? .6 : Math.max(0, Math.sin((t % 2.6) / .42 * Math.PI)) * (t % 2.6 < .42); if (Math.abs(out - tongue) > .04) { tongue = out; dirty = true; } else if (!goal && path.length && !reduced && !ring) dirty = true;
    if (dirty) { dirty = false; picture.redraw(); } });
  set(B[n].snake.path, false, 'snake'); shown = length(); update();
  return () => { stop(); eye.disconnect(); picture.stop(); };
};

Checks['11'] = async (data, say, kit) => { await say('The check is being written.'); };
}
