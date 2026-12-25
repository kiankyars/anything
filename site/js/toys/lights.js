// The lights on the tree: Lights Out, stitched. Press a lamp and it flips, together with the lamps it is wired to.
{
// A set of lamps is one long whole number: bit r * n + c stands for the lamp in row r, column c. read() is the only place that knows the layout of data.json.
const read = data => { const S = data.story, big = x => BigInt(x), row = n => data.table.find(t => t.n === n) || {};
  const hardest = n => { const { hard: h, hybrid, peel } = data.boards[n] || {};  // most = nobody ever needs more than this, and that is proved
    return h ? { press: big(h.press), lamps: big(h.lamps), need: h.presses, most: (hybrid || peel).bound } : { press: (1n << BigInt(n * n)) - 1n, need: n * n, most: n * n }; };  // without quiet patterns: the puzzle that needs every single lamp
  return { n: S.n, old: S.oeis_claim, solutions: S.solutions_per_puzzle, average: S.averaging_bound, most: S.proved_upper, hardest, value: n => row(n).oeis,
    others: Object.values(data.boards).filter(b => b.hard && b.n > S.n && b.nullity > 2).map(b => b.n),   // boards with only 4 quiet patterns are not news: William Boyles solved them all
    layers: n => { const b = data.boards[n]; return { quiet: b.kernel.map(big), flag: (b.hybrid || b.peel).flag, block: b.hybrid?.block_dim || 0 }; } }; };

const bit = q => 1n << BigInt(q), all = list => list.reduce((x, q) => x | bit(q), 0n), cells = x => [...x.toString(2)].reverse().flatMap((b, q) => b === '1' ? [q] : []);
const ones = v => { v -= v >>> 1 & 0x55555555; v = (v & 0x33333333) + (v >>> 2 & 0x33333333); return Math.imul(v + (v >>> 4) & 0x0f0f0f0f, 0x01010101) >>> 24; };   // how many bits are set
const near = (n, q) => { const c = q % n, out = [q]; if (c) out.push(q - 1); if (c < n - 1) out.push(q + 1); if (q >= n) out.push(q - n); if (q < n * n - n) out.push(q + n); return out; };
// everything that flips when the lamps x are pressed: x itself, and x moved right, left, down and up
const flips = (n, x) => { const N = BigInt(n), first = all(Array.from({ length: n }, (_, r) => r * n)); return (x ^ (x & ~(first << N - 1n)) << 1n ^ (x & ~first) >> 1n ^ x << N ^ x >> N) & (1n << N * N) - 1n; };
// QUIET PATTERNS are presses that together change nothing. The top row decides all the others, because every row has to repair the row above it.
// What a row below the board would still have to press must be nothing. quiet() returns a basis: all quiet patterns are combinations of these.
const quiet = n => { const N = BigInt(n), row = (1n << N) - 1n, rest = [], good = [];
  for (let j = 0n; j < N; j++) { let a = 0n, b = 1n << j, x = 0n; for (let r = 0n; r < N; r++) { x |= b << r * N; [a, b] = [b, (a ^ b ^ b << 1n ^ b >> 1n) & row]; }
    for (const [u, y] of rest) if ((b ^ u) < b) { b ^= u; x ^= y; } b ? rest.push([b, x]) : good.push(x); } return good; };
// One combination of quiet patterns: bit j of c says whether Q[j] takes part. Two quiet patterns, one after the other, are again a quiet pattern.
const combine = (Q, c) => Q.reduce((y, q, j) => c >> j & 1 ? y ^ q : y, 0n), some = Q => combine(Q, 1 + Math.random() * (2 ** Q.length - 1) | 0);
// All solutions of a puzzle are one solution x plus any combination of the quiet patterns Q. Walk through all of them, changing by one pattern at a time, and keep the shortest.
const shortest = (n, x, Q) => { const len = n * n + 31 >> 5, words = y => Int32Array.from({ length: len }, (_, i) => Number(BigInt.asUintN(32, y >> BigInt(32 * i)))), now = words(x), P = Q.map(words); let need = 1e9, at = 0;
  for (let i = 0; i < 2 ** Q.length; i++) { const p = i && P[31 - Math.clz32(i & -i)]; let w = 0; for (let j = 0; j < len; j++) w += ones(p ? now[j] ^= p[j] : now[j]); if (w < need) { need = w; at = i ^ i >> 1; } }
  return { need, x: x ^ combine(Q, at) }; };
// A new puzzle that takes exactly `need` presses (or nearly, where that is rare). It is mirrored or turned onto itself, so that it looks like an ornament.
const invent = (n, Q, need) => { const m = n - 1, end = performance.now() + 25, any = k => Math.random() * k | 0; let best = null;
  const turns = [(r, c) => [[r, c], [r, m - c]], (r, c) => [[r, c], [r, m - c], [m - r, c], [m - r, m - c]], (r, c) => [[r, c], [c, m - r], [m - r, m - c], [m - c, r]], (r, c) => [[r, c]]];
  for (let t = 0; !best || best.need !== need && performance.now() < end; t++) { const turn = turns[t < 40 ? any(3) : t & 3], set = new Set();
    for (let i = 0; i < 99 && set.size < need; i++) { const more = new Set(turn(any(n), any(n)).map(([r, c]) => r * n + c).filter(q => !set.has(q))); if (set.size + more.size <= need) more.forEach(q => set.add(q)); }
    const s = shortest(n, all([...set]), Q); if (!best || Math.abs(s.need - need) < Math.abs(best.need - need)) best = s; }
  return best; };

Toys.lights = (root, data, kit) => {
  const { C, el, button, btns, choice, canvas, loop, reduced, fmt } = kit, T = Stitch.THREAD, known = read(data);
  const SIZES = [3, 4, 5, 7, 9, 19], ACROSS = [15, 13, 11, 9, 7, 5], GLASS = [5.4, 4.3, 3.4, 2.4, 2.4, 1.5], EASY = [2, 3, 3, 4, 5, 12];   // stitches from lamp to lamp, half a lamp, presses of the first puzzle
  let size = 2, n = 5, N = 25, Q = quiet(5), first = 0n, x = 0n, lit = 0n, need = 0, used = 0, level = 3, marks = new Set(), dots = false, stage = 0, auto = null, dark = -1, dusk = 0, watched = false, fresh = true, title = [], last = 0, here = -1;

  /* ---------- the picture: one cloth, a grid of stitches with the lamps, the wires and the light all in it ---------- */
  const mix = (a, b, t) => '#' + [1, 3, 5].map(i => Math.round(parseInt(a.slice(i, i + 2), 16) * (1 - t) + parseInt(b.slice(i, i + 2), 16) * t).toString(16).padStart(2, '0')).join('');
  const NIGHT = mix(C.deep, '#000000', .22), SUN = mix(T.L, C.gold, .6), CLOTH = [NIGHT, C.felt, C.light, mix(C.light, SUN, .3), mix(C.light, SUN, .55)], STEP = [130, 440, 900, 1550], WIRE = CLOTH.map((c, i) => mix(c, T.L, i < 3 ? .5 : .7));
  // four colours of glass; each part of a lamp (edge, glass, heart, shine) has nine tones from off to on
  const TONES = [[C.gold, .4], [C.red, .4], [C.blue, .4], [C.ice, .8]].map(([c, pale]) => { const off = mix(c, mix(C.deep, T.K, .5), .8), on = mix(c, C.white, pale);
    return [[off, mix(c, T.K, .16)], [mix(off, c, .08), mix(c, on, .25)], [mix(off, c, .08), on], [mix(off, C.white, .36), C.white]].map(([a, b]) => Array.from({ length: 9 }, (_, i) => mix(a, b, i / 8))); });
  const hue = q => [0, 1, 0, 2, 0, 3, 0, 1, 0, 2, 0, 3, 0][(q % n * 3 + (q / n | 0) * 5) % 13];
  let g, s, off, W, m, k, part, ring, owner, light, seen, reach, tone, now = new Float32Array(N), late = new Float32Array(N), hot = new Map(), sparks = [], sky = new Map(), stars = [], pulse = 0; const tiles = new Map();
  const tile = c => { let t = tiles.get(c); if (!t) { t = el('canvas', { width: s, height: s }); Stitch.stitch(t.getContext('2d'), 0, 0, s, c); tiles.set(c, t); } return t; };
  const mid = q => (m + (q / n | 0) * k + (k >> 1)) * W + m + q % n * k + (k >> 1);
  const colour = i => { const q = owner[i], p = part[i]; if (q === here && ring[i] === 1) return C.gold;   // the lamp chosen with the arrow keys
    if (dots ? ring[i] > 1 && marks.has(q) : ring[i] === 1 && marks.has(q)) return dots ? tone[q] > 4 ? T.K : C.white : pulse > .6 ? C.gold : C.white;   // a mark is a ring around the lamp, or a dot in it when there are many
    if (p > 1) return TONES[hue(q)][p - 2][tone[q]]; if (p && hot.has(i)) return C.gold;
    const v = light[i] * ((i % W + (i / W | 0)) % 2 ? 1.22 : 1), l = STEP.findIndex(a => v < a), z = l < 0 ? 4 : l; return p ? WIRE[z] : sky.get(i) || CLOTH[z]; };
  const put = i => { const c = colour(i); if (seen[i] !== c) { seen[i] = c; g.drawImage(tile(c), off + i % W * s, off + (i / W | 0) * s); } };
  const around = (q, r, fn) => { const c = mid(q), X = c % W, Y = c / W | 0; for (let y = Math.max(0, Y - r); y <= Math.min(W - 1, Y + r); y++) for (let z = Math.max(0, X - r); z <= Math.min(W - 1, X + r); z++) fn(y * W + z, z - X, y - Y); };
  const shine = (q, v) => { const d = v - tone[q]; tone[q] = v; around(q, reach.r, (i, a, b) => { light[i] += d * reach[Math.abs(a) * 99 + Math.abs(b)]; }); };   // light adds up in whole numbers, so nothing drifts
  const board = canvas(1, pen => {
    g = pen; g.setTransform(1, 0, 0, 1, 0, 0); const px = g.canvas.width, old = s; k = ACROSS[size]; s = Math.max(1, Math.floor(px / (n * k + 2))); m = Math.ceil((px / s - n * k) / 2); W = n * k + 2 * m; off = Math.round((px - W * s) / 2); if (old !== s) tiles.clear();
    part = new Uint8Array(W * W); ring = new Uint8Array(W * W); owner = new Int16Array(W * W).fill(-1); light = new Int32Array(W * W); seen = Array(W * W); tone = new Uint8Array(N); hot = new Map(); sky = new Map(); if (dark >= 0) { night(); run(); }
    reach = { r: Math.ceil(k * 1.3) }; for (let a = 0; a <= reach.r; a++) for (let b = 0; b <= reach.r; b++) reach[a * 99 + b] = Math.round(240 * Math.max(0, 1 - Math.hypot(a, b) / k / 1.3) ** 2);
    const R = GLASS[size]; for (let q = 0; q < N; q++) around(q, k >> 1, (i, a, b) => { const d = Math.hypot(a, b); owner[i] = q; ring[i] = d <= (k > 5 ? 1 : 0) ? 2 : Math.round(d) === k >> 1 ? 1 : 0;
      part[i] = d <= R ? (Math.hypot(a + R * .42, b + R * .42) < R * .3 ? 5 : d <= R * .45 ? 4 : d > R - .9 && a + b > 0 ? 2 : 3) : !a && (b < 0 ? q >= n : q < N - n) || !b && (a < 0 ? q % n : q % n < n - 1) ? 1 : 0; });
    for (let q = 0; q < N; q++) shine(q, Math.round(now[q] * 8));
    // the whole cloth at once: first the night, then every run of equal stitches on top
    const weave = new Map(), cloth = c => weave.get(c) || weave.set(c, g.createPattern(tile(c), 'repeat')).get(c), fill = (c, i, len, rows) => { g.fillStyle = cloth(c); g.fillRect(i % W * s, (i / W | 0) * s, len * s, rows * s); };
    g.translate(off, off); fill(NIGHT, 0, W, W); for (let i = 0; i < W * W;) { const c = colour(i); let j = i + 1; while (j % W && colour(j) === c) j++; seen.fill(c, i, j); if (c !== NIGHT) fill(c, i, j - i, 1); i = j; } g.translate(-off, -off);
  }, 'A net of lamps');

  /* ---------- light and dark take a moment ---------- */
  let stop = null; const run = () => { stop ||= loop((t, dt) => part && tick(dt)); }, rest = () => { stop?.(); stop = null; }, wants = q => Number(lit >> BigInt(q) & 1n);
  const tick = dt => { let busy = !!auto; const moved = [];
    for (let q = 0; q < N; q++) { if (late[q] > 0) { late[q] -= dt; busy = true; continue; } const w = wants(q); if (now[q] !== w) { now[q] = w ? Math.min(1, now[q] + dt / .14) : Math.max(0, now[q] - dt / .3); busy = true; const v = Math.round(now[q] * 8); if (v !== tone[q]) { shine(q, v); moved.push(q); } } }
    for (const q of moved) around(q, reach.r, put);
    // a spark runs along the wires from the pressed lamp to its neighbours
    if (sparks.length || hot.size) { const was = hot; hot = new Map(); sparks = sparks.filter(p => (p.t += dt) < .34); for (const p of sparks) for (const o of near(n, p.q).slice(1)) { const d = o - p.q, step = d === n ? W : d === -n ? -W : d; for (let j = 1; j < k && j < p.t * k / .1; j++) hot.set(mid(p.q) + j * step, 1); } for (const i of [...was.keys(), ...hot.keys()]) put(i); busy = true; }
    if (marks.size === 1 && !dots && stage < 2 && !auto && !reduced) { pulse = (pulse + dt) % 1.2; marks.forEach(q => around(q, k >> 1, put)); busy = true; }   // a single ring blinks slowly
    if (auto && (auto.wait -= dt) <= 0) { auto.wait = auto.gap; for (let i = 0; i < auto.many && auto.todo.length; i++) flip(auto.todo.shift()); if (auto.todo.length) auto.calm || tell(); else if (auto.calm) quit(); else { auto = null; tell(); } }
    if (dark >= 0 && stars.length) { dark += dt; busy = true; while (stars.length && stars[0][0] <= dark) { const [, i, c] = stars.shift(); sky.set(i, c); put(i); } }
    if (!busy) rest(); };
  // When all the lamps are out you can see the stars. After a perfect game they are golden and come out around the last lamp first.
  const night = () => { stars = []; if (!part) return; const gold = !watched && used === need, tint = gold ? C.gold : C.ice, tones = [C.white, mix(tint, C.white, .3), mix(NIGHT, tint, .8), mix(NIGHT, tint, .45)], any = v => Math.random() * v | 0;
    const star = (y, z, t, arms) => { for (let j = 0; j <= arms; j++) for (const [a, b] of j ? [[j, 0], [-j, 0], [0, j], [0, -j]] : [[0, 0]]) { const i = (y + a) * W + z + b; if (y + a >= 0 && y + a < W && z + b >= 0 && z + b < W && !part[i]) stars.push([reduced ? 0 : t + j * .08, i, tones[arms ? Math.min(3, j + (arms < 3 && j ? 1 : 0)) : any(4)]]); } };
    for (let j = 0; j < W * W / 90; j++) star(any(W), any(W), .5 + Math.random() * 1.8, 0);
    for (let r = 0; r <= n; r++) for (let c = 0; c <= n; c++) if (Math.random() < (gold ? .62 : .2)) star(m + r * k - (r ? 1 : 0), m + c * k - (c ? 1 : 0), .45 + Math.hypot(r - .5 - (last / n | 0), c - .5 - last % n) * (gold ? .9 : 1.6) / n, 1 + any(Math.min(3, (k - 3) / 2)));
    stars.sort((a, b) => a[0] - b[0]); };

  /* ---------- the game ---------- */
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), presses = v => v + (v === 1 ? ' press' : ' presses'), b = t => el('b', {}, t);
  const nightfall = () => { dark = 0; dusk = performance.now(); night(); }, dawn = () => { dark = -1; stars = []; const old = [...sky.keys()]; sky = new Map(); if (part) old.forEach(put); };
  // Stop. A quiet pattern is finished first: whatever is left of it is pressed at once, and every lamp is as it was.
  const quit = () => { const { calm, todo } = auto || {}; auto = null; if (calm) { const left = all(todo); x ^= left; lit ^= flips(n, left); if (!lit) nightfall(); } mark([]); calm ? tell(b('Nothing has changed. '), `${calm} presses, and every lamp is as it was.`) : tell(); };
  const tell = (...t) => { const idle = lit && !auto; say.setAttribute('aria-live', auto ? 'off' : 'polite'); say.replaceChildren(...(t.length ? t : !lit ? done() : used ? [`${presses(used)} so far. Best possible: ${need}.`] : title));
    watch.textContent = auto && !auto.calm ? 'Stop' : 'Watch it go out'; hush.textContent = auto?.calm ? 'Stop' : 'Quiet pattern'; hint.disabled = !idle; hint.textContent = idle && stage ? stage === 1 ? 'Show all' : Q.length ? 'Another' : 'Hide' : 'Hint'; };
  const done = () => watched ? [b(`Dark after ${presses(used)}. `), used > need ? `The best possible is ${need}.` : Q.length ? `None of the ${fmt(2 ** Q.length)} solutions is shorter.` : 'There is no other solution.']
    : used === need ? [b(`All dark in ${presses(used)}, the best possible! `), 'Tap the lamps for the next one.'] : [b(`All dark after ${presses(used)}. `), `Best possible: ${need}. Tap the lamps to try again.`];
  const flip = q => { x ^= bit(q); lit ^= all(near(n, q)); last = q; if (marks.delete(q)) around(q, k >> 1, put); if (!auto?.calm) { used++; if (!lit) { nightfall(); if (!watched && used === need) level++; } }   // the presses of a quiet pattern do not count
    if (reduced) { near(n, q).forEach(p => { now[p] = wants(p); shine(p, now[p] * 8); }); near(n, q).forEach(p => around(p, reach.r, put)); } else { near(n, q).slice(1).forEach(p => { late[p] = .09; }); sparks.push({ q, t: 0 }); } run(); };
  const mark = (list, st = 0, many = list.length > 1) => { const old = marks; marks = new Set(list); dots = many && size > 2; stage = st; pulse = 0; if (part) for (const q of [...old, ...marks]) if (q < N) around(q, k >> 1, put); run(); };
  const begin = (sol, words) => { auto = null; first = x = sol.x; need = sol.need; lit = flips(n, x); used = 0; watched = false; dawn(); mark([]); title = words;
    late = late.map((_, q) => ((q / n | 0) + q % n) * .4 / n); if (reduced) { late.fill(0); now = now.map((_, q) => wants(q)); board.redraw(); } tell(); run(); };
  // not the puzzle just played again, nor a part of it (on the smallest boards there is sometimes no other)
  const next = () => { let p, tries = 0; do p = invent(n, Q, Math.min(level, known.hardest(n).need)); while (!(p.x & ~first) && ++tries < 6); begin(p, [b('A new puzzle. '), `Best possible: ${presses(p.need)}.`]); }, again = () => begin({ x: first, need }, title);
  const hardest = () => { const h = known.hardest(n), name = `The hardest ${n} × ${n}`; begin({ x: h.press, need: h.need }, h.need === N ? [b(name + '. '), `Every single lamp has to be pressed: ${presses(N)}.`]
    : h.most > h.need ? [b(`${name} found so far: ${presses(h.need)}. `), `None can need more than ${h.most}.`] : [b(name + '. '), `Even a perfect player needs ${presses(h.need)}.`]); };
  // first tap: one lamp of a shortest solution. Second tap: all of them. After that: other solutions, as many as you like, if there are any.
  const gain = q => near(n, q).reduce((v, p) => v + (wants(p) ? 1 : -1), 0), hint = button('Hint', () => { if (stage === 2 && !Q.length) return quit(); const best = shortest(n, x, Q);
    if (!stage) { mark([cells(best.x).reduce((a, q) => gain(q) > gain(a) ? q : a)], 1); tell('Press the lamp in the ', b('ring'), '. Or see the whole solution.'); }
    else if (stage === 1) { mark(cells(best.x), 2); tell(b(Q.length ? 'The shortest solution: ' : 'The only solution: '), `press ${best.need === 1 ? 'this lamp' : `these ${best.need} lamps`}, in any order.`); }
    else { const other = cells(best.x ^ some(Q)); mark(other, 2); tell(b(`Another way: ${presses(other.length)}. `), `None of the ${fmt(2 ** Q.length)} ways has fewer than ${best.need}.`); } });
  const watch = button('Watch it go out', () => { const { calm } = auto || {}; if (auto) quit(); if (calm === 0) return; if (!lit) again(); const todo = stage === 2 ? [...marks].sort((a, b) => a - b) : cells(shortest(n, x, Q).x); watched = true; mark(todo, 2); auto = { todo, calm: 0, wait: 1, gap: reduced ? .7 : Math.min(.45, 13 / todo.length), many: reduced ? Math.ceil(todo.length / 18) : 1 }; tell(b('Watch: '), `${presses(todo.length)}, from top to bottom.`); run(); }, 'gold');
  // The heart of this door, to watch: many presses that together change nothing. It works at any moment of a game, also in the dark.
  const hush = button('Quiet pattern', () => { const { calm } = auto || {}; if (auto) quit(); if (calm) return; if (!Q.length) return tell(b('There is none here. '), `On ${n} × ${n}, every puzzle has only one solution.`);
    const todo = cells(some(Q)), len = todo.length; dawn(); mark(todo, 2); auto = { todo, calm: len, wait: 1.1, gap: reduced ? .7 : Math.min(.4, 9 / len), many: reduced ? Math.ceil(len / 12) : 1 }; tell(b('A quiet pattern: '), `watch ${len} presses that change nothing in the end.`); run(); });
  const pick = choice(SIZES.map(v => `${v}×${v}`), size, i => { size = i; n = SIZES[i]; N = n * n; Q = quiet(n); level = EASY[i]; auto = null; dark = here = -1; sparks = []; lit = 0n; marks = new Set(); now = new Float32Array(N); late = new Float32Array(N); board.redraw(); n === known.n ? hardest() : next(); });
  // rows with fixed columns, so that no button moves when a label changes
  const row = (columns, e) => { e.style.cssText = `display:grid;align-items:stretch;gap:8px;grid-template-columns:${columns}`; [...e.children].forEach(c => { c.style.paddingInline = 0; }); return e; };
  pick.setAttribute('role', 'group'); pick.setAttribute('aria-label', 'Size of the board');
  root.append(say, board.el, row('repeat(3,1fr)', btns(button('New puzzle', next), button('The hardest', hardest), button('Start again', again))), row('repeat(5,1fr) 1.3fr', pick), row('1fr 1.5fr 1.65fr', btns(hint, hush, watch)), el('p', { class: 'dim' }, 'The order does not matter, and pressing a lamp twice changes nothing.'));
  for (const e of root.children) e.style.cssText += ';width:100%;max-width:clamp(20rem,100vh - 20rem,34rem);margin-inline:auto';   // on a wide screen the board and its buttons still fit in one view
  const press = q => { if (auto) return quit(); if (!lit) { if (performance.now() - dusk < 700) return; return watched || used > need ? again() : next(); }   // a double tap must not skip the stars
    const extra = stage === 2 && !marks.has(q); if (stage < 2) mark([]); flip(q); if (extra) mark([...marks, q], 2, true);   // a press that is not in the shown solution has to be taken back, so it gets a mark
    fresh && lit && !stage && used === 1 && shortest(n, x, Q).need < need ? tell(b('Good start. '), `Can you find the other ${need > 2 ? presses(need - 1) : 'one'}?`) : tell(); fresh = false; };
  const point = q => { const old = here; here = q; if (part) for (const p of [old, q]) if (p >= 0) around(p, k >> 1, put); };
  board.el.addEventListener('click', e => { const [X, Y] = board.at(e), f = v => Math.max(0, Math.min(n - 1, Math.floor(((v * g.canvas.width / board.w - off) / s - m) / k))); point(-1); press(f(Y) * n + f(X)); });
  // on a computer: the arrow keys move a golden ring, Enter or the space bar presses the lamp in it
  board.el.tabIndex = 0; board.el.addEventListener('keydown', e => { const d = { ArrowLeft: [0, -1], ArrowRight: [0, 1], ArrowUp: [-1, 0], ArrowDown: [1, 0] }[e.key], go = e.key === 'Enter' || e.key === ' '; if (!d && !go) return; e.preventDefault();
    if (here < 0) point(N >> 1); else if (go) press(here); else { const r = (here / n | 0) + d[0], c = here % n + d[1]; if (r >= 0 && r < n && c >= 0 && c < n) point(r * n + c); } });
  board.redraw(); begin({ x: all([0, 4, 12, 20, 24]), need: 5 }, [b('Switch all the lamps off. '), 'Best possible: 5 presses.']); mark([12]); tell(b('Switch all the lamps off. '), 'Start with the one in the ring.');
  return () => { rest(); board.stop(); };
};

// ---- the check
// An upper limit, proved with the quiet patterns K alone. Give every lamp its type: which of the patterns press it. The stored `flag` lists types; group i holds the lamps whose type is a
// combination of the first i types but not of fewer. Then some quiet pattern presses all of group i and nothing in the groups before it. So take any solution, go through the groups in order,
// and add that pattern whenever more than half of a group is pressed: at most half of every group is left. On one board the first groups (`block`) are taken together and solved exactly.
const limit = (n, { quiet: K, flag, block }) => { const type = Array(n * n).fill(0), group = new Map([[0, 0]]), sets = Array(flag.length + 1).fill(0n), size = x => cells(x).length, first = [];
  K.forEach((q, j) => cells(q).forEach(c => { type[c] |= 1 << j; })); flag.forEach((f, i) => { for (const t of [...group.keys()]) if (!group.has(t ^ f)) group.set(t ^ f, i + 1); });
  for (const [c, t] of type.entries()) { if (!group.has(t)) return Infinity; sets[group.get(t)] |= bit(c); }
  let left = K, sum = size(sets[0]);   // sets[0]: the lamps that no quiet pattern presses. `left`: patterns that stay away from all the groups we have dealt with
  for (let i = 1; i < sets.length; i++) { const S = sets[i], P = left.find(q => q & S); if (!S) continue; if (!P || left.some(q => q & S && (q & S) !== S)) return Infinity;   // each of them must press all of the group or none of it
    left = left.filter(q => q !== P).map(q => q & S ? q ^ P : q); if (i > block) sum += size(S) >> 1; else first.push(P); }
  if (!block) return sum;
  const inside = cells(sets.slice(1, block + 1).reduce((a, S) => a | S)), words = [0]; for (const P of first) { const w = inside.reduce((y, c, i) => P >> BigInt(c) & 1n ? y | 1 << i : y, 0); words.push(...words.map(v => v ^ w)); }
  let far = 0; for (let y = 0; y < 2 ** inside.length; y++) { let d = 99; for (const w of words) d = Math.min(d, ones(y ^ w)); far = Math.max(far, d); } return sum + far; };

// The counting loops are plain functions, because a phone runs those much faster than loops that stop to breathe.
// the hardest puzzle among the solutions y = from ... to: each y is compared with the other solutions of the same puzzle, y plus a pattern of P
const worstOf = (P, from, to) => { let most = 0; for (let y = from; y < to; y += P.length) { let w = 99; for (let j = 0; j < P.length; j++) { const o = ones(y ^ P[j]); if (o < w) w = o; } if (w > most) most = w; } return most; };
// press the lamps `top` in the first row and repair every row from the one below it. The answer is what a row below the board would have to press: 0 means that `row` is a quiet pattern
const chase = (n, top, row) => { const full = (1 << n) - 1; let a = 0, b = top; for (let r = 0; r < n; r++) { row[r] = b; const below = (a ^ b ^ b << 1 ^ b >> 1) & full; a = b; b = below; } return b; };
// how many presses are left when the quiet pattern `row` is added to `press`; also counts for every lamp in how many quiet patterns it is
const tally = (n, row, press, times) => { let w = 0; for (let r = 0; r < n; r++) { w += ones(row[r] ^ press[r]); for (let v = row[r]; v; v &= v - 1) times[r * n + 31 - Math.clz32(v & -v)]++; } return w; };

Checks.lights = async (data, say, kit) => {
  const { fmt, wait } = kit, D = read(data), n = D.n, h = D.hardest(n), full = 2 ** n - 1; let clock = performance.now(); const breathe = async () => { if (performance.now() - clock > 40) { await wait(0); clock = performance.now(); } };
  // 1. Small boards from scratch. The quiet patterns already differ in their first few lamps, so every puzzle has exactly one solution y that leaves those lamps alone; compare it with all the others.
  const worst = [], puzzles = []; let fine = true; for (let a = 1; a <= 5; a++) { const P = [0]; for (const q of quiet(a).map(Number)) P.push(...P.map(p => p ^ q)); const step = P.length, end = 2 ** (a * a), part = 2 ** 18; fine &&= new Set(P.map(p => p & step - 1)).size === step; let most = 0;
    for (let y = 0; y < end; y += part) { most = Math.max(most, worstOf(P, y, Math.min(end, y + part))); await breathe(); } worst.push(most); puzzles.push(end / step); }
  await say(`Solved every puzzle on the boards from 1 by 1 to 5 by 5, ${fmt(puzzles[4])} of them on the last one. The hardest need ${worst.slice(0, 4).join(', ')} and ${worst[4]} presses, as the encyclopedia says.`, fine && worst.every((v, i) => v === D.value(i + 1)));
  // 2. The big board: the stored puzzle, all quiet patterns, all solutions
  const lamps = cells(h.press).length; await say(`The hardest ${n} by ${n} puzzle found has ${cells(h.lamps).length} lamps on. Pressing ${lamps} lamps switches all of them off.`, lamps === h.need && flips(n, h.press) === h.lamps);
  const press = Int32Array.from({ length: n }, (_, r) => Number(h.press >> BigInt(r * n) & BigInt(full))), row = new Int32Array(n), times = new Uint32Array(n * n); let patterns = 0, min = 1e9;
  for (let top = 0; top <= full; top++) { if (!(top & 4095)) await breathe(); if (chase(n, top, row)) continue; patterns++; min = Math.min(min, tally(n, row, press, times)); }
  await say(`Tried all ${fmt(full + 1)} ways to press the top row. Exactly ${fmt(patterns)} of them continue to a quiet pattern, so every puzzle that can be solved has ${fmt(patterns)} solutions.`, patterns === D.solutions);
  await say(`Counted the presses in all ${fmt(patterns)} solutions of that puzzle. The shortest takes ${min}.`, min === h.need);
  const half = times.filter(v => v * 2 === patterns).length, fixed = n * n - half, mean = half / 2 + fixed;
  await say(`${half} lamps are in exactly half of the quiet patterns, so they are pressed in half of the solutions of any puzzle. ${fixed === 1 ? 'One lamp is' : fixed + ' lamps are'} in none. So a solution has at most ${half} / 2 + ${fixed} = ${mean} presses on average, and the best is never worse than the average. The ${D.old} in the encyclopedia is impossible.`, mean === D.average && mean < D.old && times.every(v => v * 2 === patterns || !v));
  const top = K => K.quiet.every(q => q && flips(K.n, q) === 0n) ? limit(K.n, K) : Infinity, best = top({ n, ...D.layers(n) });
  await say(best < Infinity ? `The sharper limit: the ${half} lamps fall into ${D.layers(n).flag.length} groups. Each group has a quiet pattern that presses all of it and nothing in the groups before it. Add it whenever more than half of a group is pressed. At most ${best} presses are left, for any puzzle.`
    : 'The sharper limit: the stored groups and quiet patterns do not fit together, so they prove nothing.', best === D.most);
  // 3. The other boards of the table, the same way
  const settled = [], open = []; let right = true; for (const v of D.others) { const o = D.hardest(v), Q = quiet(v), s = shortest(v, o.press, Q), up = top({ n: v, ...D.layers(v) }); await breathe(); right &&= flips(v, o.press) === o.lamps && s.need === o.need && up === o.most && s.need <= up; (s.need === up ? settled : open).push(`${s.need === up ? up : `${s.need} to ${up}`} on ${v} by ${v}`); }
  await say(`Nine larger boards, checked the same way. My two limits meet here: ${settled.join(', ')}. They leave a gap here: ${open.join(', ')}.`, right);
  await say(`Not checked here: whether some ${n} by ${n} puzzle needs more than ${min} presses. Nobody knows. For 29, 49 and 50 the proof by csjune, named above, closes the gap: the lower number is right. That proof is not checked here either.`);
};
}
