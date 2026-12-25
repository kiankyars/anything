// Ten lords a-leaping: a lord leaps n squares one way and n + 1 the other, and pulls a coloured thread through the cloth behind him.
{
// The only place that knows the layout of data.json. halls[n] = { n, rows, cols, short: longest hall that counting rules out, fresh: a new value, word: his leaps, as letters }
const read = data => { const far = unpack(data); return Object.fromEntries(data.table.map(t => [t.n, { n: t.n, rows: t.rows, cols: t.columns, short: t.triangle_2n, fresh: !t.known_before, get word() { return data.tours[t.n]?.moves ?? far(t.n); } }])); };
// the eight leaps [rows, columns], in the order of the letters a to h
const leaps = n => [[n, n + 1], [n, -n - 1], [-n, n + 1], [-n, -n - 1], [n + 1, n], [n + 1, -n], [-n - 1, n], [-n - 1, -n]];
// The tours for the longest legs, a million leaps, are stored in 50 KB: his next leap is guessed from the squares that are still free and from his last leaps, and only the surprises are
// kept (arithmetic coding, the twin of pack() in src/make_data.py). They are unpacked when somebody asks. A mistake in here cannot fool the check below: it replays every tour square by square.
const unpack = data => {
  const words = {}; let next = data.packed_tours.first_n, text = null, pos = 4, lo = 0, hi = 2 ** 32 - 1, x = 0, p, c;
  const bit = (i, j) => { const s = c[i] + .3, t = c[j] * c[j] * 4 + .02, q = (p[i] * s + p[j] * t) / (s + t), mid = lo + Math.floor((hi - lo) * Math.min(.9995, Math.max(.0005, q))), b = x <= mid ? 1 : 0;
    if (b) hi = mid; else lo = mid + 1;
    while (lo >>> 24 === hi >>> 24) { lo = lo << 8 >>> 0; hi = (hi << 8 | 255) >>> 0; x = (x << 8 | text.charCodeAt(pos++)) >>> 0; }
    for (const k of [i, j]) { p[k] += (b - p[k]) / (c[k] + 1.6); if (c[k] < 60) c[k]++; } return b; };
  return n => { if (!text) { text = atob(data.packed_tours.base64); for (let i = 0; i < 4; i++) x = x * 256 + text.charCodeAt(i); p = new Float64Array(1064960).fill(.5); c = new Uint8Array(1064960); }
    for (; next <= n; next++) { const { rows, columns: cols } = data.table[next - 1], m = leaps(next), seen = new Uint8Array(rows * cols), word = []; let r = 0, k = 0, h = 0;
      while (word.length < rows * cols) { let free = 0, node = 1, letter = 0; for (let i = 0; i < 8; i++) { const y = r + m[i][0], z = k + m[i][1]; if (y >= 0 && y < rows && z >= 0 && z < cols && !seen[y * cols + z]) free |= 1 << i; }
        if (!free) break; let left = free; for (const half of [4, 2, 1]) { const low = left & (1 << half) - 1, high = left >> half, b = low && high ? bit((free * 8 + h % 8) * 8 + node, 16384 + (free * 512 + h) * 8 + node) : high ? 1 : 0; left = b ? high : low; node = node * 2 + b; letter = letter * 2 + b; }
        r += m[letter][0]; k += m[letter][1]; h = (h * 8 + letter) % 512; seen[r * cols + k] = 1; word.push('abcdefgh'[letter]); }
      words[next] = word.join(''); }
    return words[n]; };
};
// squares are numbered row by row; near() lists the squares one leap away
const near = (n, cols, q) => { const r = q / cols | 0, c = q % cols, out = []; for (const [dr, dc] of leaps(n)) { const y = r + dr, x = c + dc; if (y >= 0 && y <= 2 * n && x >= 0 && x < cols) out.push(y * cols + x); } return out; };
const walk = h => { const m = leaps(h.n), p = [0]; let r = 0, c = 0; for (const a of h.word) { const [dr, dc] = m[a.charCodeAt(0) - 97]; r += dr; c += dc; p.push(r * h.cols + c); } return p; };

// Every closed tour of a small hall, found by trying: each square keeps two of its leaps, and no loop may close before the end. Yields null now and then, so that the page can breathe.
const tours = function* (n, cols) {
  const V = (2 * n + 1) * cols, E = [], at = Array.from({ length: V }, () => []); let chosen = 0, steps = 0;
  for (let q = 0; q < V; q++) for (const p of near(n, cols, q)) if (p > q) { at[q].push(E.length); at[p].push(E.length); E.push([q, p]); }
  const is = new Int8Array(E.length).fill(-1), used = new Uint8Array(V), open = at.map(a => a.length), end = [...at.keys()], trail = [];
  const set = (e, v) => { const [a, b] = E[e], A = end[a], B = end[b]; if (v && (used[a] > 1 || used[b] > 1 || A === b && chosen < V - 1)) return false;
    trail.push([e, A, end[A], B, end[B]]); is[e] = v; open[a]--; open[b]--; if (v) { used[a]++; used[b]++; chosen++; end[A] = B; end[B] = A; } return true; };
  const undo = mark => { while (trail.length > mark) { const [e, A, endA, B, endB] = trail.pop(), [a, b] = E[e]; open[a]++; open[b]++; if (is[e]) { used[a]--; used[b]--; chosen--; end[A] = endA; end[B] = endB; } is[e] = -1; } };
  const settle = todo => { while (todo.length) { const q = todo.pop(), k = used[q] + open[q]; if (k < 2) return false;                        // too few leaps left for this square
    if (open[q] && (used[q] === 2 || k === 2)) for (const e of at[q]) if (is[e] < 0) { if (!set(e, used[q] === 2 ? 0 : 1)) return false; todo.push(...E[e]); } } return true; };
  const go = function* () { if (++steps % 60 === 0) yield null; let best = -1, low = 1e9; for (let q = 0; q < V; q++) if (open[q] && q % cols + open[q] * n < low) { best = q; low = q % cols + open[q] * n; }
    if (best < 0) { if (chosen === V) yield E.filter((_, e) => is[e] === 1); return; }
    const e = at[best].find(e => is[e] < 0), mark = trail.length; for (const v of [1, 0]) { if (set(e, v) && settle([...E[e]])) yield* go(); undo(mark); } };
  if (settle([...at.keys()])) yield* go();
};

// Why a short hall fails: two sets of columns, hosts (gold in the picture) and guests (green), such that gold needs more landings than there can be. The README of this door explains the choice (proof A).
const crowded = (n, N) => N <= n * (2 * n + 1) || N > 2 * n * (n + 1) && N <= (n + 1) * (2 * n + 1);
const hosts = (n, N, mark) => { const s = n + 1, put = (p, q) => { mark[p * s + q * n] = (p + q) % 2 ? 2 : 1; }; let k = 1; while (N > 2 * s * k + k) k++;   // 1 = host, 2 = guest
  if (k <= n && N <= 2 * s * k - k || k === s) { const c = Math.max(0, N - (2 * k - 1) * s); for (let i = 0; i < k; i++) for (let j = 0; j < k; j++) { mark[c + 2 * s * i + j] = 1; if (i < k - 1) mark[c + s + 2 * s * i + j] = 2; } return; }
  const j = N - 2 * s * k, t = Math.min(k + 1, n); for (let p = 0; p < t; p++) for (let q = -p; q <= 0; q++) { put(p, q); put(2 * k + j - 1 - p, 1 - j - q); }
  for (let p = t; p < 2 * k + j - t; p++) for (let q = 1 - j; q <= 0; q++) put(p, q); for (let p = 2 * k + j - t; p < t; p++) for (let q = 1; q < 1 - j; q++) put(p, q); };
// leaps between two columns that are d apart, counted square by square
const joined = (n, d) => { let k = 0; for (let r = 0; r <= 2 * n; r++) for (const [dr, dc] of leaps(n)) if (dc === d && r + dr >= 0 && r + dr <= 2 * n) k++; return k; };
// [landings that the hosts need: two leaps for each of their squares, landings there can be: two on every guest square, and every leap that may go elsewhere]
const landings = (n, N, mark, a = joined(n, n), b = joined(n, n + 1)) => { const m = n + 1; let host = 0, guest = 0, away = 0;
  for (let y = 0; y < N; y++) if (mark[y] === 2) guest++; else if (mark[y]) { host++; if (y >= n && mark[y - n] !== 2) away += a; if (y + n < N && mark[y + n] !== 2) away += a; if (y >= m && mark[y - m] !== 2) away += b; if (y + m < N && mark[y + m] !== 2) away += b; }
  return [2 * (2 * n + 1) * host, 2 * (2 * n + 1) * guest + away]; };

Toys['10'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, slider, canvas, loop, sound, fmt, reduced } = kit, T = Stitch.THREAD, halls = read(data), sizes = Object.keys(halls).map(Number);
  const spools = [T.B, T.G, T.L, T.R, T.O, T.Y].map(c => [Stitch.shade(c, .5), c, Stitch.shade(c, 1.35)]);
  // the lord of the sampler, with a white seam around him so that he stands out on any thread
  const px = 12, lord = el('canvas', { width: 12 * px, height: 12 * px }), pen = lord.getContext('2d'); pen.fillStyle = C.white;
  Stitch.MOTIF[10].px.forEach((row, y) => [...row].forEach((ch, x) => ch !== '.' && pen.fillRect((x + .3) * px, (y + .3) * px, 2.4 * px, 2.4 * px))); pen.drawImage(Stitch.sprite(10, px), px, px);
  // numerals and a border, as on every old sampler, for the short hall that leaves some cloth free
  const DIGIT = ['XXXX.XX.XX.XXXX', '.X.XX..X..X.XXX', 'XXX..XXXXX..XXX', 'XXX..XXXX..XXXX', 'X.XX.XXXX..X..X', 'XXXX..XXX..XXXX', 'XXXX..XXXX.XXXX', 'XXX..X..X.X..X.', 'XXXX.XXXXX.XXXX', 'XXXX.XXXX..XXXX'];
  const figure = (g, text, x, y, s, hex) => [...text].forEach((ch, i) => [...DIGIT[ch]].forEach((c, j) => c === 'X' && Stitch.stitch(g, x + (i * 4 + j % 3) * s, y + (j / 3 | 0) * s, s, hex)));
  const TREE = ['...Y...', '..GGG..', '.GGGGG.', '..GGG..', '.GGGGG.', 'GGGGGGG', '...N...'], HEART = ['.....', '.R.R.', 'RRRRR', 'RRRRR', '.RRR.', '..R..', '.....'];
  const border = Stitch.sprite(TREE.map((row, y) => Array(4).fill(row + '..' + HEART[y] + '..').join('') + row), 10);
  const heart = Stitch.sprite(HEART.slice(1, 6), 12), star = Stitch.sprite(['..R..', '.RRR.', 'RRRRR', '.RRR.', '.R.R.'], 12);

  const small3 = sizes.filter(n => n <= 3);   // short enough for a person to try
  let h, you = false, path = [0], at = 0, fly = 0, going = false, rush = 0, speed = 4, music = false, sung = 0;   // at = leaps made, fly = how much of the next one
  let cam = 0, free = false, away = 0, party = 0, tour = -1, hint = -1, dirty = true, idle = 0, view = {}, big = null, small = null, sewn = 0, batch = 1500, why = false, rest = 0, told = false;
  const total = () => h.rows * h.cols;

  /* ---------- the cloth ---------- */
  const measure = (w, hh) => { const all = h.n === 1, sh = all ? 0 : Math.min(hh * .245, w * h.rows / h.cols), cloth = hh - (all ? 0 : sh + 8), pad = all ? 8 : 26, head = w > 500 ? 32 : 26, u = all ? (w - 16) / h.cols : (cloth - 22 - head) / (h.rows - .5);   // head room above the first row, 22 px for words below the last
    return { w, hh, all, sh, cloth, u, pad, top: all ? 12 + (cloth - 34 - u * h.rows) / 2 : head - u / 2, long: 2 * pad + u * h.cols, su: sh / h.rows, sx: (w - sh / h.rows * h.cols) / 2 }; };
  // the embroidery so far is kept on two hidden canvases, sharp but never larger than a phone can bear
  const linen = [el('canvas'), el('canvas')], sheet = (c, u, k) => { c.width = Math.ceil(h.cols * u * k); c.height = Math.ceil(h.rows * u * k); const g = c.getContext('2d'); g.scale(k, k); g.fillStyle = C.white; g.fillRect(0, 0, c.width, c.height);
    if (u > 2.4) { g.fillStyle = 'rgba(122,74,43,.14)'; for (let r = 0; r < h.rows; r++) for (let c = 1 - r % 2; c < h.cols; c += 2) g.fillRect(c * u, r * u, u, u); } if (h.mark) for (let c = 0; c < h.cols; c++) if (h.mark[c]) { g.fillStyle = h.mark[c] === 1 ? 'rgba(243,181,47,.72)' : 'rgba(20,97,74,.42)'; g.fillRect(c * u, 0, u, h.rows * u); } g.lineCap = 'round'; return { c, g, u, k }; };
  const unpick = () => { big = null; sewn = 0; dirty = true; };
  const spot = (q, u) => [(q % h.cols + .5) * u, ((q / h.cols | 0) + .5) * u];
  const thread = (g, u, i, x, y, X, Y, s = spools[(i * 6 * (h.n < 7 ? 1 : h.n < 10 ? 2 : 3) / total() | 0) % 6]) => { const t = Math.max(.8, Math.min(u * .2, Math.max(5.5, u * .13))); // a new colour now and then; dark edge, thread, and a light twist where there is room
    for (const [width, ink] of [[t * 1.75, s[0]], [t, s[1]], [t * .28, s[2]]]) { if (width < .5) continue; g.lineWidth = width; g.strokeStyle = ink; g.beginPath(); g.moveTo(x, y); g.lineTo(X, Y); g.stroke(); } };
  const sew = i => { for (const s of [big, small]) if (s && (s === big || i % Math.ceil(total() / 2e4) === 0)) thread(s.g, s.u, i, ...spot(path[i], s.u), ...spot(path[i + 1], s.u)); };
  const most = () => Math.max(0, view.long - view.w);
  const where = () => { const a = path[at], b = path[at + 1] ?? a, t = b === a || reduced ? 0 : Math.min(1, fly / .8), e = t * t * (3 - 2 * t), [x, y] = spot(a, view.u), [X, Y] = spot(b, view.u);
    return { x: view.pad + x + (X - x) * e - cam, y: view.top + y + (Y - y) * e, up: Math.sin(Math.PI * t), t }; };

  const pic = canvas(w => Math.round(Math.max(292, Math.min(400, w * .57))), (g, w, hh) => {
    if (!h) return; if (view.w !== w || view.hh !== hh || view.h !== h) { view = { ...measure(w, hh), h }; big = null; }
    const v = view, d = Math.min(3, devicePixelRatio || 1);
    if (!big) { big = sheet(linen[0], v.u, Math.min(d, Math.sqrt(6e6 / total()) / v.u, 8e3 / h.cols / v.u)); small = v.all ? null : sheet(linen[1], v.su, d); sewn = 0; if (you) for (const q of path) { const [x, y] = spot(q, v.u); big.g.fillStyle = 'rgba(140,195,164,.55)'; big.g.fillRect(x - v.u / 2, y - v.u / 2, v.u, v.u); } }
    for (let i = 0; i < batch && sewn < at; i++) sew(sewn++);
    cam = Math.max(0, Math.min(most(), cam));
    // the close-up
    g.save(); g.beginPath(); g.rect(0, 0, w, v.cloth); g.clip(); g.fillStyle = C.white; g.fillRect(0, 0, w, v.cloth);
    g.drawImage(big.c, v.pad - cam, v.top, h.cols * v.u, h.rows * v.u);
    const p = where(), hop = idle > 0 ? Math.abs(Math.sin(idle * Math.PI * 2)) : 0, home = spot(0, v.u), size = Math.max(Math.min(62, w * .13), Math.min(62, v.u * 1.6), v.u * 1.15);
    if (why) for (const q of near(h.n, h.cols, path[0])) { const [x, y] = spot(path[0], v.u), [X, Y] = spot(q, v.u), guest = h.mark[q % h.cols] === 2, r = Math.max(4, Math.min(11, v.u * .3)); thread(g, Math.max(v.u, 13), 0, v.pad + x - cam, v.top + y, v.pad + X - cam, v.top + Y, spools[guest ? 1 : 3]); g.fillStyle = C.white; g.beginPath(); g.arc(v.pad + X - cam, v.top + Y, r, 0, 7); g.fill(); g.fillStyle = guest ? T.G : T.R; g.beginPath(); g.arc(v.pad + X - cam, v.top + Y, r * .66, 0, 7); g.fill(); }
    else if (at < path.length - 1 && p.t > 0) { const [x, y] = spot(path[at], v.u); thread(g, v.u, at, v.pad + x - cam, v.top + y, p.x, p.y); }
    const heartSize = Math.max(16, v.u * .62); if (!why) g.drawImage(heart, v.pad + home[0] - cam - heartSize / 2, v.top + home[1] - heartSize / 2, heartSize, heartSize);
    if (you && fly === 0) for (const q of open()) { const [x, y] = spot(q, v.u), s = Math.min(52, v.u * .84) * (1 + hop * .14), X = v.pad + x - cam, Y = v.top + y; Stitch.stitch(g, X - s / 2, Y - s / 2, s, T.Y); if (q === hint) g.drawImage(star, X - s * .32, Y - s * .32, s * .64, s * .64); else if (q === path[0]) g.drawImage(heart, X - s * .3, Y - s * .3, s * .6, s * .6); }
    const lift = Math.min(p.up * Math.min(34, v.u * h.n * .45) + hop * 7, Math.max(3, p.y - size * .52)), s = size * (1 + p.up * .12); g.save(); g.translate(p.x, v.all ? p.y - lift : Math.min(p.y - lift, v.cloth - 21 - size / 2)); if (at % 7 === 4 && p.t > 0 && rate() < 9) g.rotate(2 * Math.PI * p.t * (2 - p.t)); g.drawImage(lord, -s / 2, -s / 2, s, s); g.restore();   // every seventh leap is a somersault
    if (v.all) { const s = Math.min(8, (v.top - 22) / 6), done = String(Math.min(total(), at + 1)), W = (done.length * 4 - 1) * s, x = w / 2 - 22 - W, y = (v.top - 5 * s) / 2 - 1; figure(g, done, x, y, s, T.R); figure(g, String(total()), w / 2 + 22, y, s, T.G); g.fillStyle = C.ink; g.font = `600 ${Math.max(15, s * 2.4)}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText('of', w / 2, y + 2.6 * s);
      if (party <= 0) { const bottom = v.top + 3 * v.u, b = Math.min((w - 16) / 71, (v.cloth - bottom - 44) / 7); g.drawImage(border, w / 2 - 35.5 * b, bottom + (v.cloth - 20 - bottom - 7 * b) / 2, 71 * b, 7 * b); } }
    if (party > 0) for (let i = 0; i < 10; i++) { const s = Math.min(48, w / 9.2), t = reduced ? 0 : Math.max(0, Math.sin(party * 7 + i * .63)); g.drawImage(lord, (i + .5) * w / 10 - s / 2, v.cloth - s - 22 - t * 40, s, s); }
    g.fillStyle = C.ink; g.font = '600 13px Schibsted Grotesk, sans-serif'; g.textBaseline = 'middle'; const right = v.all ? '' : why ? `${fmt(h.need - h.room)} landings too few` : `${fmt(Math.min(total(), at + 1))} of ${fmt(total())} squares`, left = [`${why ? 'A' : 'His'} hall${why ? '' : ':'} ${h.rows} wide, ${h.cols} long`, `${h.rows} wide, ${h.cols} long`, `${h.rows} by ${h.cols}`].find(t => g.measureText(t + right).width < w - 40) || ''; g.textAlign = 'left'; g.fillText(left, 9, v.cloth - 11); g.textAlign = 'right'; g.fillText(right, w - 9, v.cloth - 11);
    g.restore();
    // the whole hall below, with a frame around the part we see, and the red mark: a hall that ends there is too short
    const mark = (x, y, high) => { if (you || why) return; const text = String(h.short); g.font = '700 12px Schibsted Grotesk, sans-serif'; const W = g.measureText(text).width + 8, X = Math.max(W, x); g.fillStyle = C.white; g.fillRect(x - 2, y, 4, high); g.fillRect(X - W - 1, y - 1, W + 2, 17); g.fillStyle = T.R; g.fillRect(x - 1, y, 2, high); g.fillRect(X - W, y, W, 15); g.fillStyle = C.white; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(text, X - W / 2, y + 8); };
    if (v.all) mark(v.pad + h.short * v.u, v.top - 19, h.rows * v.u + 19);
    if (!v.all) { const y = hh - v.sh, W = v.su * h.cols, k = v.su / v.u; g.drawImage(small.c, v.sx, y, W, v.sh); const a = Math.max(0, cam - v.pad) * k, b = Math.min(W, (cam - v.pad + w) * k); g.fillStyle = 'rgba(15,71,55,.34)'; g.fillRect(v.sx, y, a, v.sh); g.fillRect(v.sx + b, y, W - b, v.sh);
      g.strokeStyle = C.white; g.lineWidth = 2; g.strokeRect(v.sx + a + 1, y + 1, b - a - 2, v.sh - 2); const X = v.sx + (p.x + cam - v.pad) * k, Y = y + (p.y - v.top) * k; g.fillStyle = C.white; g.beginPath(); g.arc(X, Y, 5.5, 0, 7); g.fill(); g.fillStyle = T.R; g.beginPath(); g.arc(X, Y, 3.8, 0, 7); g.fill(); mark(v.sx + h.short * v.su, y - 4, v.sh + 4); }
  }, 'A long hall of squares. A little lord leaps from square to square and leaves a bright thread behind him.');
  pic.el.style.touchAction = 'pan-y'; pic.el.style.cursor = 'pointer';

  /* ---------- leaping ---------- */
  // with every leap, row plus column changes by 1 or by 2n + 1: so his tune moves by a step or by a jump, on five notes to the octave
  const note = () => { if (!music || performance.now() - sung < 95) return; sung = performance.now(); const q = path[at], i = 10 - Math.abs(((q / h.cols | 0) + q % h.cols) % 20 - 10); sound()?.pluck(196 * 2 ** (Math.floor(i / 5) + [0, 2, 4, 7, 9][i % 5] / 12), undefined, .13, .45); };
  const land = () => { at++; note(); if (you) unpick(); if (at === total()) { going = false; rush = 0; fly = 0; cheer(); } else if (you) tell(); };
  const cheer = () => { party = reduced ? 1e9 : 4.6; tour = 0; if (music) { const s = sound(); [392, 494, 587, 784].forEach((f, i) => s?.pluck(f, s.now + i * .09, .14, .8)); } tell(); };
  const rate = () => rush || (you ? 3.6 : reduced ? Math.min(speed, 2) : speed), step = dt => { fly += dt * rate(); while (fly >= 1 && (you ? at < path.length - 1 : going)) { fly--; land(); } if (you ? at === path.length - 1 : !going) fly = 0; };
  let hold = null, seen = true; const eye = new IntersectionObserver(e => { seen = e[0].isIntersecting; }); eye.observe(pic.el);
  const stop = loop((t, dt) => {
    if (!seen || !view.w) { if (dirty) { dirty = false; pic.redraw(); } return; }
    if (why) stroll(dt);
    const moving = why ? false : you ? at < path.length - 1 : going; if (moving) { step(dt); idle = 0; dirty = true; }
    if (party > 0 && !reduced) { party -= dt; dirty = true; }
    if (!moving && party <= 0 && !reduced) { if (idle > 0) { idle -= dt * 1.7; dirty = true; } else if (t % 2.6 < dt) idle = 1; }
    if (tour >= 0 && party <= 0 && !free) { const T = Math.min(70, Math.max(8, most() / 55)); tour += dt / T; if (tour >= 1) tour = -1; }          // once along the finished cloth and back
    if (!free) { const p = where(), to = Math.max(0, Math.min(most(), rush ? 0 : tour > 0 ? most() * (.5 - .5 * Math.cos(tour * 2 * Math.PI)) : p.x + cam - view.w / 2)), gap = to - cam; if (reduced ? Math.abs(gap) > view.w * .3 : Math.abs(gap) > .4) { cam = reduced ? to : cam + gap * (1 - Math.exp(-dt * (you ? 6 : 2.8))); dirty = true; } }
    if (free && moving && !hold && (away += dt) > 2.5) free = false;                                  // after a look around, back to him
    if (sewn < at) { batch = Math.max(150, Math.min(4000, batch * (dt > .045 ? .7 : 1.1))); dirty = true; }   // as many threads per frame as this phone can sew without stumbling
    if (dirty) { dirty = false; pic.redraw(); }
  });

  /* ---------- you leap ---------- */
  const open = () => { if (at < path.length - 1 || at === total()) return []; const been = new Set(path), last = path[at]; return near(h.n, h.cols, last).filter(q => !been.has(q) || q === path[0] && at === total() - 1); };
  const known = {}, id = (a, b) => a < b ? a * 1e4 + b : b * 1e4 + a, all = n => known[n] ||= [...tours(n, halls[n].cols)].filter(Boolean).map(t => new Set(t.map(([a, b]) => id(a, b))));
  const fits = len => all(h.n).filter(s => { for (let i = 0; i < len; i++) if (!s.has(id(path[i], path[i + 1]))) return false; return true; });
  const back = k => { path.length = Math.max(1, path.length - k); at = path.length - 1; fly = 0; hint = -1; party = 0; tour = -1; free = false; unpick(); };
  const arrive = () => { if (you && at < path.length - 1) { fly = 0; land(); } };
  const help = () => { arrive(); if (at === total()) return; let len = path.length - 1; const from = len, count0 = all(h.n).length; let ok; while (!(ok = fits(len)).length) len--; if (len < from) back(from - len); at = len; fly = 0; const last = path[len], count = q => ok.filter(s => s.has(id(last, q))).length;
    hint = open().sort((a, b) => count(b) - count(a))[0] ?? -1; free = false; dirty = true;
    tell(len < from ? [`That way nobody gets home. I took back ${from - len === 1 ? 'one leap' : from - len + ' leaps'}. `, el('b', {}, 'Try the star.')] : [!len ? `There are ${count0} tours in this hall. ` : ok.length === count0 ? `Good so far: all ${count0} tours begin like this. ` : ok.length > 1 ? `Good so far: ${ok.length} of the ${count0} tours begin like this. ` : `Good so far: one of the ${count0} tours begins like this. `, el('b', {}, 'Try the star.')]); };
  const tap = (x, y) => { if (why) { point(x, y); return; } if (at === total()) { cheer(); return; } if (!you) { play(); return; } arrive(); let best = null, reach = view.u * 1.1 + 8; for (const q of open()) { const [X, Y] = spot(q, view.u), d = Math.hypot(view.pad + X - cam - x, view.top + Y - y); if (d < reach) { reach = d; best = q; } }   // the nearest gold stitch, so that small squares are easy to hit
    if (best === null) { idle = 1; if (open().length) tell(['He cannot leap there. ', el('b', {}, 'Tap a gold stitch.')]); return; } path.push(best); hint = -1; free = false; dirty = true; buttons(); };

  /* ---------- too short: gold columns are hosts, green ones guests, and he strolls from square to square ---------- */
  const tooShort = n => { const { rows, short } = halls[n], cols = short - short % 2, mark = new Uint8Array(cols); hosts(n, cols, mark); const [need, room] = landings(n, cols, mark); return { n, rows, cols, short, mark, need, room }; };
  const inView = q => { const x = view.pad + spot(q, view.u)[0] - cam; return x > 14 && x < view.w - 14; };
  const gold = () => { const from = Math.max(0, Math.floor((cam + view.w * .4 - view.pad) / view.u)); for (let i = 0; i < h.cols; i++) if (h.mark[(from + i) % h.cols] === 1) return h.n * h.cols + (from + i) % h.cols; return 0; };   // a host square near the middle of the picture
  const stroll = dt => { if (path.length > 1) { fly += dt * 1.6; dirty = true; if (fly >= 1) { path = [path[1]]; fly = 0; rest = 0; } return; }
    if (hold || reduced || (rest += dt) < 1.5) return; const next = near(h.n, h.cols, path[0]).filter(inView); path = next.length && inView(path[0]) ? [path[0], next[Math.floor(Math.random() * next.length)]] : [gold()];
    fly = rest = 0; dirty = true; if (told) { told = false; tell(); } };
  const point = (x, y) => { const c = Math.floor((x + cam - view.pad) / view.u), r = Math.floor((y - view.top) / view.u); if (c < 0 || c >= h.cols || r < 0 || r >= h.rows) return; path = [r * h.cols + c]; fly = 0; rest = -3; told = true; const to = near(h.n, h.cols, path[0]), k = to.filter(q => h.mark[q % h.cols] === 2).length, what = ['a plain', 'a gold', 'a green'][h.mark[c]];
    tell([`From ${what} square he can leap to ${to.length} others. `, el('b', {}, k === to.length ? k === 2 ? 'Both are green.' : 'All are green.' : k === 1 ? 'One of them is green.' : k ? `${['', '', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven'][k]} of them are green.` : 'None of them is green.')]); };

  /* ---------- words and buttons ---------- */
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), dim = el('p', { class: 'dim', style: 'min-height:4.35em' });
  const tell = words => {
    const k = path.length, all2 = fmt(total()), ways = open().length;
    if (!words && why) words = [el('b', {}, `${h.cols} is too short. `), `Gold needs ${fmt(h.need)} landings. There is room for ${fmt(h.room)}.`];
    if (!words) words = !you ? at === total() ? [el('b', {}, 'Home again! '), `He landed on all ${all2} squares, each exactly once.`] : ['He leaps ', el('b', {}, `${h.n} one way and ${h.n + 1} the other. `), 'Every square once, then home.']
      : at === total() ? [el('b', {}, `All ${all2} squares, and home again! `), `Only ${all(h.n).length} tours do that.${small3.includes(h.n + 1) ? ` Next lord: ${h.n + 1} and ${h.n + 2}.` : ''}`] : k === 1 ? ['Your turn. ', el('b', {}, 'Tap a gold stitch. '), `Can you visit all ${all2} squares and get home?`]
      : ways ? [el('b', {}, `${k} of ${all2} squares. `), k === total() ? 'Now home to the heart!' : ways === 1 ? 'One way to go on.' : `${ways} ways to go on.`] : [el('b', {}, k === total() ? `All ${all2} squares, ` : `Stuck after ${k} squares. `), k === total() ? 'but the heart is too far for one leap. Undo a few.' : 'Undo a few leaps, or ask for help.'];
    say.replaceChildren(...words);
    const sum = h.n === 1 ? '1 + 2' : h.n === 2 ? '1 + 2 + 3 + 4' : `1 + 2 + … + ${2 * h.n}`;
    dim.textContent = why ? 'A gold square needs two leaps, one in, one out. Nearly all end on green, and a green square has room for two. Tap any square to try.' : you ? 'He starts on the heart. Green squares are used up. Help shows a good leap, or takes back the leaps that went wrong.' : `Any hall that ends at the red mark or before it is too short: ${sum} = ${h.short}. The first length that works is ${h.cols}${h.fresh ? ', and that is new' : ''}.`;
    buttons(); dirty = true;
  };
  const buttons = () => { go.textContent = going ? 'Pause' : at === total() ? 'Again' : 'Leap!'; done.disabled = at === total(); undo.disabled = clear.disabled = path.length < 2; hlp.disabled = you && at === total(); for (const [e, on] of [[watchRow, !you && !why], [youRow, you], [watchSize, !you && !why], [youSize, you], [whySize, why], [tempo, !you && !why]]) e.hidden = !on; };
  const play = () => { party = 0; tour = -1; free = false; if (going) { going = false; rush = 0; } else { if (at === total()) { at = 0; unpick(); } going = true; } tell(); };
  const mine = {}, before = [[10, .6], [small3[0], 0], []];   // your own path in each hall, and what each mode showed last
  const hall = (n, part) => { h = why ? tooShort(n) : halls[n]; fly = 0; hint = -1; party = 0; tour = -1; free = false; rush = 0; if (you) { path = mine[n] ||= [0]; at = path.length - 1; going = false; } else if (why) { path = [0]; at = 0; going = false; } else { path = walk(h); at = Math.round(part * total()); if (at === total()) going = false; }
    view = {}; unpick(); if (pic.w) { view = { ...measure(pic.w, pic.h), h }; cam = 0; if (why) { path = [gold()]; free = true; rest = 0; } else cam = Math.max(0, where().x - view.w / 2); } tell(); };
  const go = button('Leap!', play, 'gold'), done = button('Finish it', () => { party = 0; tour = -1; if (reduced) { at = total(); going = false; fly = 0; cheer(); dirty = true; return; } free = false; going = true; rush = Math.max(80, (total() - at) / 1.7); tell(); });
  const tune = button('Music', () => { music = !music; tune.setAttribute('aria-pressed', music); if (music) sound(); }, 'alt'); tune.setAttribute('aria-pressed', 'false'); go.style.minWidth = '5.6em';
  const undo = button('Undo', () => { back(1); tell(); }), hlp = button('Help', help, 'gold'), clear = button('Start again', () => { back(1e9); tell(); }, 'alt');
  const watchRow = btns(go, done, tune), youRow = btns(undo, hlp, clear), show = n => `${n} and ${n + 1}`;
  const watchSize = stepper('His leap', sizes, 9, n => hall(n, at / total()), show), youSize = stepper('His leap', small3, 0, n => hall(n, 0), show), whySize = stepper('His leap', sizes.slice(1), 2, n => hall(n, 0), show);
  const pace = v => { const s = 1.5 * 250 ** (v / 100); return s < 10 ? Math.round(s) : Math.round(s / 5) * 5; }, tempo = slider('Leaps', 0, 100, 18, v => { speed = pace(v); if (!going && at < total()) play(); }, v => pace(v) + ' a second');
  tempo.style.cssText = 'grid-template-columns:auto minmax(0,1fr);gap:14px;align-items:center'; tempo.firstChild.style.minWidth = '9.4em'; for (const s of [watchSize, youSize, whySize]) s.querySelector('output').style.minWidth = '6.2em';
  const mode = choice(['Watch', 'You leap', 'Too short'], 0, i => { const was = why ? 2 : +you; if (was === i) return; before[was] = [h.n, why ? 0 : at / total()]; you = i === 1; why = i === 2; going = false; if (why) { before[2] = [Math.max(2, h.n), 0]; whySize.set(before[2][0] - 2); } hall(...before[i]); });   // the same lord, in the longest hall that is too short for him

  /* ---------- drag the cloth sideways, or tap ---------- */
  pic.el.addEventListener('pointerdown', e => { const [x, y] = pic.at(e); hold = { x, y, cam, low: !view.all && y > view.cloth + 2, moved: false }; if (hold.low) slide(x); });
  const slide = x => { free = true; away = 0; cam = (x - view.sx) / view.su * view.u + view.pad - view.w / 2; cam = Math.max(0, Math.min(most(), cam)); dirty = true; };
  pic.el.addEventListener('pointermove', e => { if (!hold) return; const [x, y] = pic.at(e); if (hold.low) { slide(x); return; } if (!hold.moved && Math.abs(x - hold.x) < 9) return; hold.moved = true; if (most() > 0) { free = true; away = 0; cam = Math.max(0, Math.min(most(), hold.cam + hold.x - x)); dirty = true; } });
  pic.el.addEventListener('pointerup', e => { const was = hold; hold = null; if (was && !was.low && !was.moved) tap(...pic.at(e)); });
  for (const name of ['pointercancel', 'pointerleave']) pic.el.addEventListener(name, () => { hold = null; });

  root.append(mode, say, pic.el, watchRow, youRow, watchSize, youSize, whySize, tempo, dim); hall(10, .6); while (at < total() && path[at] % h.cols > 6) at++; cam = 0;   // begin with the tenth lord in the middle of his work, near the heart
  document.fonts?.ready.then(() => { dirty = true; });   // the small words in the picture wait for their typeface
  return () => { stop(); eye.disconnect(); pic.stop(); going = false; };
};

Checks['10'] = async (data, print, kit) => {
  const say = (text, ...ok) => print(text.replaceAll('n = ', 'n\u00a0=\u00a0'), ...ok);   // "n = 32" stays on one line
  const { fmt, wait } = kit, halls = Object.values(read(data)), top = halls.at(-1).n, list = a => a.length > 2 ? a.slice(0, -1).join(', ') + ' and ' + a.at(-1) : a.join(' and ');
  const span = a => { const runs = []; for (const n of a) runs.length && runs.at(-1)[1] === n - 1 ? runs.at(-1)[1] = n : runs.push([n, n]); return list(runs.flatMap(([p, q]) => q > p + 1 ? `${p} to ${q}` : q > p ? [p, q] : p)); };   // 3, 5, 7, 8, 9 is "3, 5 and 7 to 9"
  let clock = performance.now(); const breathe = async () => { if (performance.now() - clock > 60) { await wait(0); clock = performance.now(); } };
  const count = async (n, cols) => { let k = 0; for (const t of tours(n, cols)) { if (t) k++; await breathe(); } return k; };

  // 1. replay every stored tour: inside the hall, every square once, home at the end
  const broken = []; let leapsMade = 0, longest = halls[0];
  for (const h of halls) { const m = leaps(h.n), seen = new Uint8Array(h.rows * h.cols), word = h.word || ''; let r = 0, c = 0, ok = h.rows === 2 * h.n + 1 && word.length === h.rows * h.cols;
    for (let i = 0; ok && i < word.length; i++) { const [dr, dc] = m[word.charCodeAt(i) - 97] || [NaN, NaN]; r += dr; c += dc; ok = r >= 0 && r < h.rows && c >= 0 && c < h.cols && !seen[r * h.cols + c]; if (ok) { seen[r * h.cols + c] = 1; leapsMade++; } }
    if (!ok || r !== 0 || c !== 0) broken.push(h.n); if (h.cols > longest.cols) longest = h; await breathe(); }
  await say(broken.length ? `Broken, these are not tours: n = ${span(broken)}.` : `Replayed ${halls.length} tours, one for each n from ${halls[0].n} to ${top}: ${fmt(leapsMade)} leaps. Each tour lands on every square of its hall exactly once and ends at home. The longest hall is ${longest.rows} by ${longest.cols}.`, !broken.length);

  // 2. paint hosts and guests in every hall that is 1 + 2 + ... + 2n long or shorter, and in a second band of lengths that fails for the same reason
  let counted = 0, wrong = null, example = '';
  for (const { n, short } of halls) { let sum = 0; for (let i = 1; i <= 2 * n; i++) sum += i; if (sum !== short) wrong ||= [n, short];
    const a = joined(n, n), b = joined(n, n + 1);
    for (let N = 1; N <= (n + 1) * (2 * n + 1); N++) { if (!crowded(n, N)) continue; const mark = new Uint8Array(N); hosts(n, N, mark);
      const [need, room] = landings(n, N, mark, a, b); if (need <= room) wrong ||= [n, N]; if (n === 10 && N === short) example = ` In 21 by ${N}, for example, it needs ${need} and there is room for at most ${room}.`; counted++; if (counted % 50 === 0) await breathe(); } }
  await say(wrong ? `The count of gold and green columns fails for n = ${wrong[0]}, length ${wrong[1]}.` : `Painted gold and green columns in ${fmt(counted)} halls: every length up to 1 + 2 + … + 2n, for n = 1 to ${top}, and some more. Each time gold needs more landings than there are, so there is no tour.${example}`, !wrong);

  // 3. an odd length has an odd number of squares, and every leap changes the colour of the square: so the next even number is the first chance
  const next = halls.filter(h => h.cols === 2 * Math.floor(h.short / 2) + 2), fresh = halls.filter(h => h.fresh), sound = !broken.length && !wrong;
  await say(!sound ? 'Something above went wrong, so these halls are not proved to be the shortest.' : fresh.some(h => !next.includes(h)) ? 'One of the new lengths is not the next even number.' : `An odd length never works: every leap goes from a light square to a dark one or back, and such a hall has one light square too many. So the next even number is the first chance, and for n = ${span(next.map(h => h.n))} the tour fits exactly there. That proves all ${fresh.length} new answers: ${list(fresh.map(h => h.cols))}.`, sound && fresh.every(h => next.includes(h)));

  // 4. the other small halls: here the count leaves a few even lengths open. Up to n = 4 a phone can try everything.
  const tried = [], settled = [], left = []; let found = null;
  for (const h of halls.filter(h => !next.includes(h))) { const open = []; for (let N = 2; N < h.cols; N += 2) if (!crowded(h.n, N)) open.push(N); if (h.n > 4) { left.push([h.n, open]); continue; } for (const N of open) { if (await count(h.n, N)) found ||= [h.rows, N]; tried.push(`${h.rows} by ${N}`); } settled.push(h.n); }
  await say(found ? `There is a tour in the shorter hall ${found[0]} by ${found[1]}.` : `Tried every way through ${list(tried)}, which the count leaves open: no tour.${sound ? ` So the halls for n = ${list(settled)} are the shortest too.` : ''}`, !found);
  // 5. the hall that others left open. To see that the search does find tours where there are some, count them in two halls and compare with the stored numbers.
  const none = await count(2, 18), known = data.join_the_dance.filter(d => d.n < 3), seen = []; for (const d of known) seen.push(await count(d.n, d.columns)); const same = known.every((d, i) => d.closed_tours === seen[i] && seen[i] > 0);
  await say(none ? 'There is a tour in 5 by 18.' : !same ? 'The search does not find the stored numbers of tours.' : `Tried every way through 5 by 18: no tour. The same search finds ${list(known.map((d, i) => `${seen[i]} tours in ${d.rows} by ${d.columns}`))}.`, !none && same);
  await say(`Not checked here: that 1 + 2 + … + 2n is too short after n = ${top}. For that there is a proof, in the folder of this present, days/10-lords.${left.map(([n, open]) => ` For n = ${n} the lengths ${list(open)} are not tried here either; verify.py in the same folder rules them out.`).join('')}`);
  await say(`Not proved, here or anywhere: that the next even length goes on working after n = ${top}.`);
};
}
