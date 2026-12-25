// The lights on the tree: Lights Out, stitched. Press a lamp and it flips, together with the lamps it is wired to.
{
// A set of lamps is one long whole number: bit r * n + c stands for the lamp in row r, column c.
// read() is the only place that knows the layout of data.json.
const read = data => ({ n: data.story.n, old: data.story.oeis_claim, solutions: data.story.solutions_per_puzzle, average: data.story.averaging_bound, most: data.story.proved_upper,
  hardest: n => { const h = data.boards[n]?.hard, t = data.table[n - 1]; // without quiet patterns the hardest puzzle is the one that needs every single lamp
    return h ? { press: BigInt(h.press), lamps: BigInt(h.lamps), need: h.presses, most: t.lower === t.upper || t.lower === t.oeis ? h.presses : t.upper } : { press: (1n << BigInt(n * n)) - 1n, need: n * n, most: n * n }; } });

const bit = q => 1n << BigInt(q), cells = x => [...x.toString(2)].reverse().flatMap((b, q) => b === '1' ? [q] : []), ones = v => { v -= v >>> 1 & 0x55555555; v = (v & 0x33333333) + (v >>> 2 & 0x33333333); return Math.imul(v + (v >>> 4) & 0x0f0f0f0f, 0x01010101) >>> 24; };
const near = (n, q) => [q, q % n && q - 1, q % n < n - 1 && q + 1, q >= n && q - n, q < n * n - n && q + n].filter((p, i) => !i || p !== false && (p || q === 1 || q === n));
// everything that flips when the lamps x are pressed: x itself and x moved right, left, down and up
const flips = (n, x) => { const N = BigInt(n), first = BigInt('0b' + ('0'.repeat(n - 1) + '1').repeat(n)); return (x ^ (x & ~(first << N - 1n)) << 1n ^ (x & ~first) >> 1n ^ x << N ^ x >> N) & (1n << N * N) - 1n; };
// QUIET PATTERNS are presses that together change nothing. The top row decides the rest, because every row must repair the row above it.
// What a row below the board would still have to press has to vanish; quiet() finds a basis of all top rows for which it does.
const quiet = n => { const N = BigInt(n), row = (1n << N) - 1n, rest = [], good = [];
  for (let j = 0n; j < N; j++) { let a = 0n, b = 1n << j, x = 0n; for (let r = 0n; r < N; r++) { x |= b << r * N; [a, b] = [b, (a ^ b ^ b << 1n ^ b >> 1n) & row]; }
    for (const [u, y] of rest) if ((b ^ u) < b) { b ^= u; x ^= y; } b ? rest.push([b, x]) : good.push(x); } return good; };
// All solutions of a puzzle are one solution x plus any combination of quiet patterns Q. Walk through all of them, changing by one pattern at a time, and keep the shortest.
const shortest = (n, x, Q) => { const len = n * n + 31 >> 5, words = y => Int32Array.from({ length: len }, (_, i) => Number(BigInt.asUintN(32, y >> BigInt(32 * i)))), now = words(x), P = Q.map(words); let need = 1e9, at = 0;
  for (let i = 0; i < 2 ** Q.length; i++) { const p = i && P[31 - Math.clz32(i & -i)]; let w = 0; for (let j = 0; j < len; j++) w += ones(p ? now[j] ^= p[j] : now[j]); if (w < need) { need = w; at = i ^ i >> 1; } }
  return { need, x: Q.reduce((y, q, j) => at >> j & 1 ? y ^ q : y, x) }; };
// A new puzzle that takes exactly `need` presses (or nearly, when that is very hard). It is mirrored or turned onto itself, so that it looks like an ornament.
const invent = (n, Q, need) => { const m = n - 1, end = performance.now() + 25, any = k => Math.random() * k | 0; let best = null;
  const turns = [(r, c) => [[r, c], [r, m - c]], (r, c) => [[r, c], [r, m - c], [m - r, c], [m - r, m - c]], (r, c) => [[r, c], [c, m - r], [m - r, m - c], [m - c, r]], (r, c) => [[r, c]]];
  for (let t = 0; !best || best.need !== need && performance.now() < end; t++) { const turn = turns[t < 40 ? any(3) : t & 3], set = new Set();
    for (let i = 0; i < 99 && set.size < need; i++) { const more = new Set(turn(any(n), any(n)).map(([r, c]) => r * n + c).filter(q => !set.has(q))); if (set.size + more.size <= need) more.forEach(q => set.add(q)); }
    const s = shortest(n, [...set].reduce((x, q) => x | bit(q), 0n), Q); if (!best || Math.abs(s.need - need) < Math.abs(best.need - need)) best = s; }
  return best; };

Toys.lights = (root, data, kit) => {
  const { C, el, button, btns, choice, canvas, loop, reduced, fmt } = kit, T = Stitch.THREAD, known = read(data), SIZES = [3, 4, 5, 7, 9, 19], EASY = [2, 3, 4, 5, 6, 12], ACROSS = [15, 13, 11, 9, 7, 5]; // stitches from lamp to lamp
  let size = 2, n = 5, N = 25, Q = quiet(5), first = 0n, x = 0n, lit = 0n, need = 0, used = 0, level = 4, marks = new Set(), stage = 0, auto = null, dark = -1, shown_ = false, title = [], last = 0;

  /* ---------- the picture: one cloth, a grid of stitches with the lamps, the wires and the light all in it ---------- */
  const mix = (a, b, t) => '#' + [1, 3, 5].map(i => Math.round(parseInt(a.slice(i, i + 2), 16) * (1 - t) + parseInt(b.slice(i, i + 2), 16) * t).toString(16).padStart(2, '0')).join('');
  const NIGHT = '#072a20', SUN = mix(T.L, C.gold, .6), CLOTH = [NIGHT, C.felt, C.light, mix(C.light, SUN, .3), mix(C.light, SUN, .62)], STEP = [130, 440, 900, 1500], WIRE = CLOTH.map((c, i) => mix(c, T.L, i < 3 ? .5 : .75));
  // four colours of glass; each part of a lamp (edge, glass, heart, shine) has nine tones from off to on
  const GLASS = [C.gold, C.red, C.blue, mix(C.white, C.ice, .6)].map(c => { const off = mix(c, '#10231d', .8); return [[off, mix(c, T.K, .16)], [mix(off, c, .08), c], [mix(off, c, .08), mix(c, '#ffffff', .4)], [mix(off, C.white, .36), '#ffffff']].map(([a, b]) => Array.from({ length: 9 }, (_, i) => mix(a, b, i / 8))); });
  const hue = q => [0, 1, 0, 2, 0, 3, 0, 1, 0, 2, 0, 3, 0][(q % n * 3 + (q / n | 0) * 5) % 13];
  let g, s, off, W, m, k, part, owner, light, seen, reach, now = new Float32Array(N), late = new Float32Array(N), tone, hot = new Map(), sparks = [], sky = new Map(), stars = []; const tiles = new Map();
  const tile = c => { let t = tiles.get(c); if (!t) { t = el('canvas', { width: s, height: s }); Stitch.stitch(t.getContext('2d'), 0, 0, s, c); tiles.set(c, t); } return t; };
  const mid = q => (m + (q / n | 0) * k + (k >> 1)) * W + m + q % n * k + (k >> 1);
  const colour = i => { const q = owner[i], p = part[i];
    if (marks.has(q) && (k > 5 ? p === 6 : i === mid(q))) return k > 5 ? hue(q) === 3 && tone[q] > 4 ? C.gold : C.white : tone[q] > 4 ? T.K : C.white;  // the ring; on the big board a dot
    if (p && p < 5) return GLASS[hue(q)][p - 1][tone[q]]; if (p === 5 && hot.has(i)) return C.gold;
    const v = light[i] * ((i % W + (i / W | 0)) % 2 ? 1.25 : 1), l = STEP.findIndex(a => v < a), z = l < 0 ? 4 : l; return p === 5 ? WIRE[z] : sky.get(i) || CLOTH[z]; };
  const put = i => { const c = colour(i); if (seen[i] !== c) { seen[i] = c; g.drawImage(tile(c), off + i % W * s, off + (i / W | 0) * s); } };
  const around = (q, r, fn) => { const c = mid(q), X = c % W, Y = c / W | 0; for (let y = Math.max(0, Y - r); y <= Math.min(W - 1, Y + r); y++) for (let z = Math.max(0, X - r); z <= Math.min(W - 1, X + r); z++) fn(y * W + z, z - X, y - Y); };
  const shine = (q, v) => { const d = v - tone[q]; tone[q] = v; around(q, reach.r, (i, a, b) => { light[i] += d * reach[Math.abs(a) * 99 + Math.abs(b)]; }); };  // light adds up in whole numbers, so nothing drifts
  const board = canvas(1, pen => {
    g = pen; g.setTransform(1, 0, 0, 1, 0, 0); const px = g.canvas.width, old = s; k = ACROSS[size]; s = Math.floor(px / (n * k + 2)); m = Math.ceil((px / s - n * k) / 2); W = n * k + 2 * m; off = Math.round((px - W * s) / 2); if (old !== s) tiles.clear();
    part = new Uint8Array(W * W); owner = new Int16Array(W * W).fill(-1); light = new Int32Array(W * W); seen = Array(W * W); tone = new Uint8Array(N); hot = new Map(); sky = new Map(); if (dark > 0) night();
    reach = { r: Math.ceil(k * 1.3) }; for (let a = 0; a <= reach.r; a++) for (let b = 0; b <= reach.r; b++) reach[a * 99 + b] = Math.round(240 * Math.max(0, 1 - Math.hypot(a, b) / k / 1.3) ** 2);
    const h = k >> 1, R = [5, 4.3, 3.4, 2.4, 2.4, 1.5][size];
    for (let q = 0; q < N; q++) around(q, h, (i, a, b) => { const d = Math.hypot(a, b); owner[i] = q;
      part[i] = d <= R ? (Math.hypot(a + R * .42, b + R * .42) < R * .3 ? 4 : d <= R * .45 ? 3 : d > R - .9 && a + b > 0 ? 1 : 2) : Math.round(d) === h ? 6 : !a && (b < 0 ? q >= n : q < N - n) || !b && (a < 0 ? q % n : q % n < n - 1) ? 5 : 0; });
    for (let q = 0; q < N; q++) shine(q, Math.round(now[q] * 8)); for (let i = 0; i < W * W; i++) put(i);
  }, 'A net of lamps'); board.el.style.cssText = 'max-width:36rem;margin-inline:auto';

  /* ---------- light and dark take a moment ---------- */
  let stop = null; const run = () => { stop ||= loop((t, dt) => part && tick(dt)); }, rest = () => { stop?.(); stop = null; }, wants = q => Number(lit >> BigInt(q) & 1n);
  const tick = dt => { let busy = !!auto; const fresh = [];
    for (let q = 0; q < N; q++) { if (late[q] > 0) { late[q] -= dt; busy = true; continue; } const w = wants(q); if (now[q] !== w) { now[q] = w ? Math.min(1, now[q] + dt / .14) : Math.max(0, now[q] - dt / .3); busy = true; const v = Math.round(now[q] * 8); if (v !== tone[q]) { shine(q, v); fresh.push(q); } } }
    for (const q of fresh) around(q, reach.r, put);
    // a spark runs along the wires from the pressed lamp to its neighbours
    if (sparks.length || hot.size) { const was = hot; hot = new Map(); sparks = sparks.filter(p => (p.t += dt) < .34); for (const p of sparks) for (const o of near(n, p.q).slice(1)) { const d = o - p.q, step = d === n ? W : d === -n ? -W : d; for (let j = 1; j < k && j < p.t * k / .1; j++) hot.set(mid(p.q) + j * step, 1); } for (const i of [...was.keys(), ...hot.keys()]) put(i); busy = true; }
    if (auto && (auto.wait -= dt) <= 0) { auto.wait = auto.gap; for (let i = 0; i < auto.many && auto.todo.length; i++) flip(auto.todo.shift()); if (!auto.todo.length) auto = null; tell(); }
    if (dark >= 0 && stars.length) { dark += dt; busy = true; while (stars.length && stars[0][0] <= dark) { const [, i, c] = stars.shift(); sky.set(i, c); put(i); } }
    if (!busy) rest(); };
  // when all the lamps are out you can see the stars: small ones, and after a perfect game big golden ones at the crossings, starting around the last lamp
  const night = () => { stars = []; if (!part) return; const star = (y, z, t, big, c) => { for (const [a, b] of big ? [[0, 0], ...[1, 2].slice(0, k > 7 ? 2 : 1).flatMap(j => [[j, 0], [-j, 0], [0, j], [0, -j]])] : [[0, 0]]) { const i = (y + a) * W + z + b; if (y + a >= 0 && y + a < W && z + b >= 0 && z + b < W && (!part[i] || part[i] === 6)) stars.push([reduced ? 0 : t + Math.hypot(a, b) * .07, i, a || b ? c : C.white]); } };
    for (let j = 0; j < W * W / 70; j++) star(Math.random() * W | 0, Math.random() * W | 0, .5 + Math.random() * 1.6, false, C.white); stars.forEach(e => { if (Math.random() < .7) e[2] = mix(NIGHT, C.white, .4); });
    const gold = !shown_ && used === need; for (let r = 0; r <= n; r++) for (let c = 0; c <= n; c++) if (gold || Math.random() < 2.5 / n) star(m + r * k - (r ? 1 : 0), m + c * k - (c ? 1 : 0), .45 + Math.hypot(r - .5 - (last / n | 0), c - .5 - last % n) * .8 / n, true, gold ? C.gold : mix(NIGHT, C.ice, .6)); stars.sort((a, b) => a[0] - b[0]); };

  /* ---------- the game ---------- */
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), presses = v => v + (v === 1 ? ' press' : ' presses'), b = t => el('b', {}, t), quit = () => { auto = null; mark([]); tell(); };
  const tell = (...t) => { say.replaceChildren(...(t.length ? t : !lit ? done() : used ? [`${presses(used)} so far. Best possible: ${need}.`] : title)); watch.textContent = auto ? 'Stop' : 'Watch it go out'; hint.textContent = ['Hint', 'Show all', 'Another'][stage]; hint.disabled = !lit || !!auto; };
  const done = () => shown_ ? [b(`Dark after ${presses(used)}. `), used > need ? `The best possible is ${need}.` : Q.length ? `This puzzle has ${fmt(2 ** Q.length)} solutions. None is shorter.` : 'There is no other solution.', ' Tap the lamps to try it yourself.']
    : used === need ? [b(`All dark in ${presses(used)}, the best possible! `), 'Tap the lamps for a harder one.'] : [b(`All dark after ${presses(used)}. `), `The best possible is ${need}. Tap the lamps to try again.`];
  const flip = q => { x ^= bit(q); lit ^= near(n, q).reduce((y, p) => y | bit(p), 0n); used++; last = q; if (marks.delete(q)) around(q, k >> 1, put); if (!lit) { dark = 0; night(); }
    if (reduced) { near(n, q).forEach(p => { now[p] = wants(p); shine(p, now[p] * 8); }); near(n, q).forEach(p => around(p, reach.r, put)); } else { near(n, q).slice(1).forEach(p => { late[p] = .09; }); sparks.push({ q, t: 0 }); } run(); };
  const mark = (list, st = 0) => { const old = marks; marks = new Set(list); stage = st; if (part) for (const q of [...old, ...marks]) if (q < N) around(q, k >> 1, put); };
  const begin = (sol, words) => { auto = null; first = x = sol.x; need = sol.need; lit = flips(n, x); used = 0; shown_ = false; dark = -1; stars = []; const old = [...sky.keys()]; sky = new Map(); if (part) old.forEach(put); mark([]); title = words;
    late = late.map((_, q) => ((q / n | 0) + q % n) * .4 / n); if (reduced) { late.fill(0); now = now.map((_, q) => wants(q)); board.redraw(); } tell(); run(); };
  const next = () => { const p = invent(n, Q, Math.min(level, known.hardest(n).need)); begin(p, [b('A new puzzle. '), `Best possible: ${presses(p.need)}.`]); }, again = () => begin({ x: first, need }, title);
  const hardest = () => { const h = known.hardest(n), name = `${n} × ${n}`; begin({ x: h.press, need: h.need }, h.need === N ? [b(`The hardest ${name}. `), `Every single lamp has to be pressed: ${presses(N)}.`]
    : [b(`The hardest ${name}${h.most > h.need ? ' found so far' : ''}. `), `Even a perfect player needs ${presses(h.need)}.`, h.most > h.need ? ` No puzzle needs more than ${h.most}.` : '']); };
  // first tap: one lamp of a shortest solution. Second tap: all of them. After that: other solutions, one after the other.
  const gain = q => near(n, q).reduce((v, p) => v + (wants(p) ? 1 : -1), 0), hint = button('Hint', () => { const best = shortest(n, x, Q); if (!stage) { mark([cells(best.x).reduce((a, q) => gain(q) > gain(a) ? q : a)], 1); return tell('Press the lamp in the ', b('ring'), '. Or tap “Show all”.'); }
    if (stage === 1) { mark(cells(best.x), Q.length ? 2 : 0); return tell(b(Q.length ? 'The shortest solution: ' : 'The only solution: '), `press ${best.need === 1 ? 'this lamp' : `these ${best.need} lamps`}, in any order.`); }
    const c = 1 + Math.random() * (2 ** Q.length - 1) | 0, other = cells(Q.reduce((y, q, j) => c >> j & 1 ? y ^ q : y, best.x)); mark(other, 2); tell(b(`Another solution: ${presses(other.length)}. `), `There are ${fmt(2 ** Q.length)}, and none has fewer than ${best.need}.`); });
  const watch = button('Watch it go out', () => { if (auto) return quit(); if (!lit) again(); const todo = stage === 2 ? [...marks].sort((a, b) => a - b) : cells(shortest(n, x, Q).x); shown_ = true; mark(todo); auto = { todo, wait: 1, gap: reduced ? .7 : Math.min(.45, 13 / todo.length), many: reduced ? Math.ceil(todo.length / 18) : 1 }; tell(b('Watch. '), `${presses(todo.length)}, from top to bottom.`); watch.textContent = 'Stop'; run(); }, 'gold');
  const pick = choice(SIZES.map(String), size, i => { size = i; n = SIZES[i]; N = n * n; Q = quiet(n); level = EASY[i]; auto = null; dark = -1; sparks = []; lit = 0n; marks = new Set(); now = new Float32Array(N); late = new Float32Array(N); board.redraw(); n === known.n ? hardest() : next(); }); pick.setAttribute('role', 'group'); pick.setAttribute('aria-label', 'Lamps in a row'); [...pick.children].forEach(c => { c.style.cssText = 'flex:1;padding-inline:0'; });
  root.append(say, board.el, btns(button('New puzzle', next), button('Start again', again), hint), pick, btns(button('The hardest', hardest), watch),
    el('p', { class: 'dim' }, 'A press flips a lamp and the ones it is wired to. The order does not matter, and pressing a lamp twice changes nothing.'));
  board.el.addEventListener('click', e => { if (auto) return quit(); if (!lit) { if (shown_ || used > need) return again(); level++; return next(); }
    const [X, Y] = board.at(e), f = v => Math.max(0, Math.min(n - 1, Math.floor(((v * g.canvas.width / board.w - off) / s - m) / k))), q = f(Y) * n + f(X); if (stage < 2) { mark([], 0); } else if (!marks.has(q)) mark([...marks, q], 2); flip(q); tell(); });
  board.redraw(); begin({ x: [0, 4, 12, 20, 24].reduce((y, q) => y | bit(q), 0n), need: 5 }, [b('Switch all the lamps off. '), 'Start with the one in the ring.']); mark([12]); stage = 1; tell();
  return () => { rest(); board.stop(); };
};

// ---- the check
Checks.lights = async (data, say, kit) => {
  const { fmt, wait } = kit, D = read(data), n = D.n, h = D.hardest(n), full = 2 ** n - 1; let clock = performance.now(); const breathe = async () => { if (performance.now() - clock > 40) { await wait(0); clock = performance.now(); } };
  // 1. Small boards from scratch: every set of presses, compared with everything that lights the same lamps
  const small = []; for (let a = 1; a <= 5; a++) { const P = [0]; for (const q of quiet(a).map(Number)) P.push(...P.map(p => p ^ q)); let worst = 0; for (let y = 0; y < 2 ** (a * a); y++) { let w = 99; for (const p of P) { const o = ones(y ^ p); if (o < w) w = o; } if (w > worst) worst = w; if (!(y & 65535)) await breathe(); } small.push(worst); }
  await say(`Tried every puzzle on the boards up to 5 by 5. The hardest ones need ${small.slice(0, 4).join(', ')} and ${small[4]} presses, as in the encyclopedia.`, small.every((v, i) => v === data.table[i].oeis));
  // 2. The big board
  const lamps = cells(h.press).length; await say(`${n} by ${n}: pressing the ${lamps} stored lamps lights exactly the stored puzzle, ${cells(h.lamps).length} lamps.`, lamps === h.need && flips(n, h.press) === h.lamps);
  const press = Array.from({ length: n }, (_, r) => Number(h.press >> BigInt(r * n) & BigInt(full))), row = Array(n), times = new Uint32Array(n * n); let patterns = 0, min = 1e9, ways = 0, sum = 0;
  for (let top = 0; top <= full; top++) { let a = 0, b = top; for (let r = 0; r < n; r++) { row[r] = b; const below = (a ^ b ^ b << 1 ^ b >> 1) & full; a = b; b = below; }
    if (!(top & 4095)) await breathe(); if (b) continue;   // a row below the board would have to be pressed as well: not a quiet pattern
    let w = 0; for (let r = 0; r < n; r++) for (let v = row[r] ^ press[r]; v; v &= v - 1) { w++; times[r * n + 31 - Math.clz32(v & -v)]++; } patterns++; sum += w; if (w < min) { min = w; ways = 0; } if (w === min) ways++; }
  await say(`Tried all ${fmt(full + 1)} ways to press the top row. Exactly ${fmt(patterns)} of them can be continued to a quiet pattern, so every puzzle that can be solved has ${fmt(patterns)} solutions.`, patterns === D.solutions);
  await say(`Counted the presses in all ${fmt(patterns)} solutions of this puzzle. The shortest has ${min}, the average is ${Math.round(sum / patterns * 10) / 10}.`, min === h.need);
  const half = times.filter(v => v * 2 === patterns).length, fixed = n * n - half, limit = half / 2 + fixed;
  await say(`${half} lamps are pressed in exactly half of the solutions, ${fixed === 1 ? 'only one' : fixed} is not. So a solution has at most ${half} / 2 + ${fixed} = ${limit} presses on average, for any puzzle, and the best is never worse than the average. The ${D.old} in the encyclopedia is impossible.`, limit === D.average && limit < D.old && times.every(v => v * 2 === patterns || v === 0 || v === patterns));
};
}
