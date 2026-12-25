// Nine ladies dancing: queens that each hold hands with exactly two others.
{
const WAYS = [[0, 1], [1, 1], [1, 0], [1, -1], [0, -1], [-1, -1], [-1, 0], [-1, 1]]; // the eight directions; i ^ 4 is the opposite of i
const range = (a, b, step = 1) => { const out = []; for (let i = a; i <= b; i += step) out.push(i); return out; };
// A floor has n x n squares, numbered row by row from 0. hands(n, set) -> for every lady the nearest lady she sees in each direction
const hands = (n, set) => { const here = new Uint8Array(n * n), out = new Map(); for (const q of set) here[q] = 1;
  for (const q of set) { const seen = [], r = q / n | 0, c = q % n;
    for (const [a, b] of WAYS) for (let y = r + a, x = c + b; y >= 0 && y < n && x >= 0 && x < n; y += a, x += b) if (here[y * n + x]) { seen.push(y * n + x); break; }
    out.set(q, seen); } return out; };
// when everybody holds two hands the ladies fall into rings; each ring is listed in dancing order, clockwise
const rings = (n, h) => { const left = new Set(h.keys()), out = []; while (left.size) { const first = left.values().next().value, ring = []; let q = first, from = -1;
  do { ring.push(q); left.delete(q); const next = h.get(q)[0] === from ? h.get(q)[1] : h.get(q)[0]; from = q; q = next; } while (q !== first && ring.length < 999);
  let area = 0; ring.forEach((a, i) => { const b = ring[(i + 1) % ring.length]; area += (a % n) * (b / n | 0) - (b % n) * (a / n | 0); }); out.push(area < 0 ? ring.reverse() : ring); } return out; };

// THE RECIPE (proved in days/09-ladies/proof.md). Odd floors: two places p <= q where a wall of ladies takes a side-step, on two walls (type 1 or 2), and a coin for
// every pair a, m-1-a beyond q. Even floors: a coin for every pair a, m-a from 4 on (type 3), and one extra dance (type 4). bits = the coins, free = how many there are.
const recipe = n => { const out = [], k = (n - 3) >> 1;
  if (n % 2) for (const q of range(1, k)) for (const bits of range(0, 2 ** (k - q) - 1)) { for (const p of range(1, q)) out.push({ type: 1, p, q, bits, free: k - q }); for (const p of range(1, q - 1)) out.push({ type: 2, p, q, bits, free: k - q }); }
  else { for (const bits of range(0, 2 ** ((n - 8) / 2) - 1)) out.push({ type: 3, bits, free: (n - 8) / 2 }); out.push({ type: 4, free: 0 }); }
  return out; };
const place = (n, { type, p, q, bits, free }) => { const m = n - 1, sum = type === 3 ? m : m - 1, first = type === 3 ? 4 : q + 1;
  const A = [...(type === 3 ? [2, m - 3] : range(1, q || 0)), ...range(0, free - 1).map(i => bits >> i & 1 ? sum - first - i : first + i)];
  const Q = type === 1 ? [[0, 0], [1, m], [m, 0], [m, m - 1], ...A.flatMap(a => [[a < p ? 0 : 1, a], [a + 1, a < q ? m : m - 1], [m - a, 0], [m, m - 1 - a]])]
    : type === 2 ? [...range(1, p).map(j => [0, j]), [1, m], [m, 0], [m, m], ...A.filter(a => a >= p).map(a => [1, a + 1]), ...A.flatMap(a => [[a + 1, m], [m - a, a < q ? 0 : 1], [m, m - a]])]
    : type === 3 ? [[m, 0], [m, m], [0, 1], [1, 0], [m - 1, 0], [2, m - 1], ...A.flatMap(a => [[0, a], [m, m - a], [m - a, 0], [a, m]])]
    : [[0, 0], [0, 1], [0, 3], ...range(4, m - 3, 2).map(j => [1, j]), [1, m], ...range(2, m - 1, 2).map(i => [i, 0]), ...range(3, m - 2, 2).map(i => [i, m]), [m - 2, 2], ...range(5, m - 2, 2).map(j => [m - 1, j]), [m, 2], [m, m - 1]];
  return Q.map(([r, c]) => r * n + c); };
const formula = n => n % 2 ? 3 * 2 ** ((n - 3) / 2) - n : 2 ** ((n - 8) / 2) + 1; // from 7 on, and for 5

// the only place that knows how data.json is laid out
const book = data => { const all = { ...data.boards, 9: data.nine, ...data.big_examples };
  return { count: n => data.counts.find(c => c.n === n)?.different, top: data.exhaustively_checked_to, two: data.found_by_two_programs_to, known: Math.max(...data.counts.filter(c => !c.new).map(c => c.n)),
    stored: Object.keys(all).map(Number), complete: n => n === 9 || n in data.boards, dances: n => all[n].map(d => d.rings.map(ring => ring.map(([r, c]) => r * n + c))) }; };
// the floors 3, 4 and 6 are too small for the recipe; their dances come from the data
const SMALL = [3, 4, 6], TOP = 25, listOf = (facts, n) => SMALL.includes(n) ? facts.dances(n).map(d => ({ given: d.flat(), free: 0 })) : recipe(n), squaresOf = (n, d) => d.given || place(n, d);
// a dance as one long number, the same for all its turned and mirrored copies: the smallest of the eight pictures
const views = {}, turned = (n, Q) => { const m = n - 1, all = views[n] ||= range(0, 7).map(g => range(0, n * n - 1).map(q => { let r = q / n | 0, c = q % n; if (g & 1) r = m - r; if (g & 2) c = m - c; return 1n << BigInt(g & 4 ? c * n + r : r * n + c); }));
  let best = null; for (const v of all) { let s = 0n; for (const q of Q) s += v[q]; if (best === null || s < best) best = s; } return best; };

// four ladies who changed places and the four squares they left are the corners of a cube: OLD[i] and NOW[i] are opposite corners, and the other twelve pairs are its edges
const OLD = [[0, 0, 0], [0, 1, 1], [1, 0, 1], [1, 1, 0]], NOW = [[1, 1, 1], [1, 0, 0], [0, 1, 0], [0, 0, 1]];

Toys['09'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, sound, reduced, fmt } = kit, facts = book(data);
  let n = 9, list = [], at = -1, set = new Set(), h = new Map(), circles = []; // the floor, its dances, which one we see (-1 = the visitor's own), the ladies, their hands, the rings
  let dancing = false, phase = 0, turn = 0, third = -1, wave = 0, glide = null, cube = null, coin = 0, player = null, music = false, seen = true, own = false; // own = the visitor started from an empty floor
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' });
  const [white, gold, red, blue] = [{}, { W: C.gold, Y: '#c4122f' }, { W: C.red, Y: C.white }, { W: C.blue, Y: C.white }].map(dress => Stitch.sprite(9, 8, dress));
  const mix = (a, b, t) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t], ease = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  const line = (g, a, b) => { g.beginPath(); g.moveTo(...a); g.lineTo(...b); g.stroke(); }, dot = (g, [x, y], r) => { g.beginPath(); g.arc(x, y, r, 0, 7); g.fill(); };

  const floor = canvas(1, (g, w) => {
    const u = w / n, mid = q => [(q % n + .5) * u, ((q / n | 0) + .5) * u], where = new Map(), hop = new Map(), t = dancing && !reduced ? ease(phase / .9) : 0;
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) { g.fillStyle = (r + c) % 2 ? C.light : '#185d49'; g.fillRect(c * u, r * u, u + .5, u + .5); }
    for (const q of set) where.set(q, mid(q));
    if (dancing) for (const ring of circles) ring.forEach((q, i) => { where.set(q, mix(mid(q), mid(ring[(i + 1) % ring.length]), t)); hop.set(q, Math.sin(Math.PI * t) * .16); });
    else if (glide) for (const [q, old] of glide.from) where.set(q, mix(mid(old), mid(q), ease(glide.t)));
    else if (wave) for (const ring of circles) ring.forEach((q, i) => { const x = wave * 9 % (ring.length + 16) - i; if (x > 0 && x < 3) hop.set(q, Math.sin(Math.PI * x / 3) * .17); }); // a small wave runs around the ring
    g.lineCap = 'round'; g.lineWidth = Math.max(3, u * .13);
    for (const [q, near] of h) for (const p of near) if (q < p) { g.strokeStyle = near.length === 2 && h.get(p).length === 2 ? C.gold : 'rgba(255,250,245,.5)'; line(g, where.get(q), where.get(p)); }
    if (cube) { const s = reduced ? +(cube.t > 2) : ease((cube.t - .7) / 1.2), size = w * .27, flat = ([x, y, z]) => [w / 2 + (x - .72 + z * .44) * size, w / 2 + (.7 - y - z * .4) * size], A = cube.old.map((q, i) => mix(mid(q), flat(OLD[i]), s)), B = cube.now.map((q, i) => mix(mid(q), flat(NOW[i]), s));
      g.strokeStyle = C.white; g.lineWidth = 2.2; A.forEach((a, i) => B.forEach((b, j) => { if (i !== j) line(g, a, b); })); const r = Math.max(5, w * .016); g.fillStyle = C.white; for (const a of A) dot(g, a, r * .7); g.fillStyle = C.gold; for (const b of B) dot(g, b, r * 1.35); }
    const leads = new Set(circles.map(ring => ring[turn % ring.length])), walks = q => glide?.from.has(q) || leads.has(q);
    for (const q of [...set].sort((a, b) => walks(a) - walks(b) || a - b)) { const [x, y] = where.get(q), k = h.get(q).length, s = u * (glide?.from.has(q) ? 1.2 : .94);
      const foot = y + u * .47 - (hop.get(q) || 0) * u, head = Math.max(0, foot - s); // nobody hops out of the picture
      g.drawImage(k > 2 ? red : k < 2 ? white : leads.has(q) ? blue : gold, Math.max(0, Math.min(w - s, x - s / 2)), head, s, foot - head);
      if (k !== 2) { const d = Math.max(u * .19, 7); g.fillStyle = C.ink; dot(g, [x + u * .3, y - u * .3], d); g.fillStyle = C.white; g.font = `700 ${Math.max(12, d * 1.5)}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(k, x + u * .3, y - u * .29); } }
  }, 'A dance floor seen from above, with the ladies and the hands they hold');

  // one clock for everything that moves; it rests while the floor is out of sight
  const beat = reduced ? 1.4 : .82, plink = i => { const chord = [[196, 247, 294], [220, 262, 330], [147, 220, 294], [196, 247, 294]][turn % 4]; if (i) { player.pluck(chord[1], undefined, .1, .3); player.pluck(chord[2], undefined, .1, .3); } else player.pluck(chord[0] / 2, undefined, .22, .6); };
  const clock = loop((t, dt) => { if (!seen) return;
    if (dancing) { phase += dt / beat; if (phase >= 1) { phase %= 1; turn++; third = -1; } if (music && player && (phase * 3 | 0) !== third) plink(third = phase * 3 | 0); }
    else if (glide) { glide.t += dt / .7; if (glide.t >= 1) glide = null; }
    else if (cube && cube.t < 2.2) cube.t += dt; // first the twelve lines lie on the floor, then they fold up (with reduced motion the cube is there at once)
    else if (circles.length && !cube && !reduced) wave += dt; else return;
    floor.redraw(); });
  const watch = new IntersectionObserver(e => { seen = e[e.length - 1].isIntersecting; }); watch.observe(floor.el);

  const rest = () => { dancing = false; phase = wave = 0; glide = cube = null; dance.textContent = 'Dance'; };
  const update = note => {
    h = hands(n, set); const best = 2 * n - 2, two = [...h.values()].filter(v => v.length === 2).length, all = set.size > 0 && two === set.size; circles = all ? rings(n, h) : []; dance.disabled = !all;
    const mine = at < 0 && all && set.size === best && n <= 15 ? list.findIndex(d => turned(n, squaresOf(n, d)) === turned(n, [...set])) : -1, one = circles.length === 1 ? 'in one single ring' : `in ${circles.length} rings`, them = set.size === 1 ? 'lady' : 'ladies';
    say.replaceChildren(...(at >= 0 ? [el('b', {}, `Dance ${fmt(at + 1)} of ${fmt(facts.count(n))}: `), note || `${set.size} ladies in one ring, the most that fit.`]
      : !set.size ? [el('b', {}, 'Your turn. '), `Tap a square to send in a lady. ${n > 5 ? '4\u00a0×\u00a04 is a good floor to start.' : `Up to ${best} can dance here.`}`]
      : mine >= 0 ? [el('b', {}, own ? `You found dance ${mine + 1} of ${facts.count(n)}! ` : `This is dance ${mine + 1} of ${facts.count(n)}. `), `Everyone holds two hands, ${one}.`]
      : all ? [el('b', {}, 'Everyone holds two hands, '), `${one}. ${set.size} ladies dance, ` + (set.size === best ? 'the most that fit!' : `${best} would fit.`)]
      : [`${set.size} ${them} on the floor, ${two} holding exactly two hands. At most ${best} can dance.`])); floor.redraw(); return all && set.size === best;
  };
  const showDance = (i, note) => { rest(); own = false; at = (i + list.length) % list.length; set = new Set(squaresOf(n, list[at])); turn = 0; update(note); };
  const clear = () => { rest(); own = true; at = -1; set = new Set(); update(); };
  const go = () => { rest(); if (music) player = sound(); dancing = true; third = -1; dance.textContent = 'Stop'; };
  // turn one coin over: four ladies walk along their walls to the mirrored places
  const flipCoin = () => { if (at < 0) showDance(0); const now = list[at]; if (!now.free) { showDance(at, 'no coin to flip here. Try the next dance or a larger floor.'); return; }
    const bits = now.bits ^ 1 << coin++ % now.free, old = set; showDance(list.findIndex(d => d.type === now.type && d.p === now.p && d.q === now.q && d.bits === bits), 'four ladies moved. Eight squares, twelve lines, one cube.');
    const gone = [...old].filter(q => !set.has(q)), came = [...set].filter(q => !old.has(q)), far = (a, b) => { const r = Math.abs((a / n | 0) - (b / n | 0)), c = Math.abs(a % n - b % n); return r && c ? 999 : r + c; };
    const from = new Map(came.map(q => [q, gone.reduce((a, b) => far(b, q) < far(a, q) ? b : a)])); cube = { now: came, old: came.map(q => from.get(q)), t: 0 }; if (!reduced) glide = { from, t: 0 }; floor.redraw(); };
  floor.el.addEventListener('click', e => { rest(); const [x, y] = floor.at(e), u = floor.w / n, q = Math.min(n - 1, Math.max(0, y / u | 0)) * n + Math.min(n - 1, Math.max(0, x / u | 0)); at = -1; turn = 0; set.has(q) ? set.delete(q) : set.add(q); const full = update(); if (full && !reduced || music && circles.length) go(); });

  const dance = button('Dance', () => { if (dancing) { rest(); update(); return; } go(); if (at >= 0) update('follow the lady in blue. One ring takes her to every place.'); }, 'gold');
  const tune = button('Music', () => { music = !music; tune.setAttribute('aria-pressed', music); if (music) { player = sound(); if (dance.disabled) say.replaceChildren('The music starts when everybody holds exactly two hands.'); else if (!dancing) dance.click(); } else if (dance.disabled) update(); }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  const size = stepper('Floor', range(3, TOP), n - 3, v => { n = v; list = listOf(facts, n); coin = 0; at < 0 ? clear() : showDance(0); }, v => v + ' × ' + v); size.querySelector('output').style.minWidth = '4.1em';
  root.append(say, el('div', { style: 'display:flex;flex-wrap:wrap;gap:14px 24px;align-items:flex-start' }, el('div', { style: 'flex:3 1 324px;max-width:500px' }, floor.el), el('div', { style: 'flex:1 1 200px;display:grid;gap:14px' },
    btns(...[dance, button('Flip a coin', flipCoin), button('Next dance', () => showDance(at + 1))].map(b => { b.style.cssText = 'flex:1 1 auto;padding-inline:10px'; return b; })),
    size,
    btns(tune, button('Clear the floor', clear, 'alt')),
    el('p', { class: 'dim' }, 'Tap any square to send a lady in or out. A number tells how many hands she holds, if it is not two.'))));
  list = listOf(facts, n); showDance(0);
  return () => { clock(); watch.disconnect(); floor.stop(); };
};

// ---- the check
// how many rings there are if Q is a full dance on an n x n floor; 0 if it is none
const legal = (n, Q) => { const set = new Set(Q); if (set.size !== 2 * n - 2 || Q.length !== set.size || Q.some(q => !(q >= 0 && q < n * n))) return 0; const h = hands(n, set); for (const v of h.values()) if (v.length !== 2) return 0; return rings(n, h).length; };
// every way to put ladies on a tiny floor, 2^(n*n) in all: the largest dances among them
const everyWay = async (n, breathe) => { let best = [[]]; for (let bits = 1; bits < 2 ** (n * n); bits++) { if (!(bits & 1023)) await breathe(); const Q = range(0, n * n - 1).filter(q => bits >> q & 1); if (Q.length < best[0].length) continue;
  if ([...hands(n, Q).values()].every(near => near.length === 2)) { if (Q.length > best[0].length) best = []; best.push(Q); } } return best; };
// ALL full dances on an n x n floor (up to turning and mirroring), by complete search. It knows neither the recipe nor the coins, only three facts, proved in proof.md:
//  1. The 2n-2 ladies leave exactly four of the 6n-2 rows, columns and diagonals empty.
//  2. The budget. For t = 1 ... n-1 take the diagonals with |row - column| >= t or |row + column - (n-1)| >= n - t. There are 2n of them and no square lies on two, so with only four
//     empty lines at most two ladies can stand off these lines or be the second one on such a line. An empty line that is not among them costs one of the two as well.
//  3. A lady with two hands must not see anybody else, and a square that sees three ladies stays free.
// The search takes the line that still needs a lady and has the fewest open squares, tries every square of it, and in the end tries to leave the line empty.
const search = async (n, wait) => {
  const m = n - 1, S = n * n, N = 2 * m, K = 6 * n - 2, squares = range(0, S - 1), ones = range(0, 255).map(x => WAYS.filter((_, i) => x >> i & 1).length);
  // A floor is one row of numbers: is a square open; in which directions does it see a lady (+256: a lady stands here); open squares and ladies on every line; what is left of the budgets; the list of the ladies; ...
  const SEES = S, OPEN = 2 * S, HIT = OPEN + K, LEFT = HIT + K, LIST = LEFT + n, LADIES = LIST + N, EMPTY = LADIES + 1, NEWS = LADIES + 2, DEAD = LADIES + 3;
  const seen = [], end = [0], four = [], on = range(1, K).map(() => []), from = [], to = [], rim = [], near = new Uint8Array(S), far = new Uint8Array(S); 
  for (const q of squares) { const r = q / n | 0, c = q % n, x = near[q] = Math.abs(r - c), y = far[q] = m - Math.abs(r + c - m); // a lady here is off the lines of fact 2 for near < t <= far
    for (const [a, b] of WAYS) { for (let i = r + a, j = c + b; i >= 0 && i < n && j >= 0 && j < n; i += a, j += b) seen.push(i * n + j); end.push(seen.length); }
    [[r, 1, m, r], [n + c, 1, m, c], [2 * n + r - c + m, x + 1, m, x], [4 * n - 1 + r + c, 1, y, y]].forEach(([l, a, b, z]) => { four.push(l); on[l].push(q); from[l] = a; to[l] = b; rim[l] = Math.min(z, m - z); }); }
  const ray = Uint16Array.from(seen), of = Uint16Array.from(four), cut = Uint32Array.from(end); // ray[cut[i]] ... ray[cut[i + 1] - 1] = the squares seen from square i >> 3 in direction i & 7; of = the four lines of a square; on = the squares of a line
  const edge = q => Math.min(q / n | 0, q % n, m - (q / n | 0), m - q % n); for (const l of on) l.sort((p, q) => edge(p) - edge(q) || p - q);
  const spend = (b, t, stop) => { for (; t <= stop; t++) { if (!b[LEFT + t]) { b[DEAD] = 1; return; } if (!--b[LEFT + t]) b[NEWS] = 1; } };
  const shut = (b, q) => { b[q] = 0; for (let i = 4 * q; i < 4 * q + 4; i++) { const l = of[i]; if (!--b[OPEN + l] && !b[HIT + l]) { if (++b[EMPTY] > 4) b[DEAD] = 1; else spend(b, from[l], to[l]); } } };
  const calm = (b, q) => { for (let d = 0; d < 8; d++) if (!(b[SEES + q] >> d & 1)) for (let i = cut[8 * q + d]; i < cut[8 * q + d + 1]; i++) if (b[ray[i]]) shut(b, ray[i]); }; // she has two hands: nobody else may come into her sight
  const put = (b, q) => { if (b[LADIES] === N || !b[q]) { b[DEAD] = 1; return; } b[LIST + b[LADIES]++] = q; b[NEWS] = 1;
    spend(b, near[q] + 1, far[q]); if (b[HIT + of[4 * q + 2]]) spend(b, 1, near[q]); if (b[HIT + of[4 * q + 3]]) spend(b, far[q] + 1, m); if (b[DEAD]) return;
    for (let i = 4 * q; i < 4 * q + 4; i++) b[HIT + of[i]]++; shut(b, q); b[SEES + q] |= 256;
    for (let d = 0; d < 8; d++) for (let i = cut[8 * q + d]; i < cut[8 * q + d + 1]; i++) { const x = ray[i], bit = 1 << (d ^ 4); if (b[SEES + x] & bit) break; const now = b[SEES + x] |= bit, k = ones[now & 255];
      if (now & 256) { if (k > 2) b[DEAD] = 1; else if (k === 2) calm(b, x); break; } if (k > 2 && b[x]) shut(b, x); }
    const k = ones[b[SEES + q] & 255]; if (k > 2) b[DEAD] = 1; else if (k === 2) calm(b, q); };
  const spent = new Uint8Array(n); // spent[t] = how many budgets up to t are used up
  const settle = b => { while (!b[DEAD] && b[NEWS]) { b[NEWS] = 0; for (let t = 1; t < n; t++) spent[t] = spent[t - 1] + (b[LEFT + t] ? 0 : 1); if (!spent[m]) break; // close every square that would cost too much
      for (let q = 0; q < S; q++) if (b[q]) { const x = spent[near[q]], y = spent[far[q]]; if (y > x || x && b[HIT + of[4 * q + 2]] || spent[m] > y && b[HIT + of[4 * q + 3]]) shut(b, q); } }
    for (let j = LIST; !b[DEAD] && j < LIST + b[LADIES]; j++) { const q = b[j]; let k = ones[b[SEES + q] & 255]; // can she still get two hands?
      for (let d = 0; d < 8 && k < 2; d++) if (!(b[SEES + q] >> d & 1)) for (let i = cut[8 * q + d]; i < cut[8 * q + d + 1]; i++) if (b[ray[i]]) { k++; break; } if (k < 2) b[DEAD] = 1; } };
  const start = new Uint16Array(DEAD + 1).fill(1, 0, S).fill(2, LEFT + 1, LEFT + n), old = [], copy = b => { const c = old.pop() || new Uint16Array(DEAD + 1); c.set(b); return c; }; on.forEach((l, i) => { start[OPEN + i] = l.length; });
  const todo = [], found = [], low = [9], high = [], corners = [0, m, S - n, S - 1]; let clock = performance.now(), steps = 0;
  for (const set of [[], [0], [0, m], [0, S - 1], [0, m, S - 1], corners]) { const b = copy(start); for (const q of corners) if (set.includes(q)) put(b, q); for (const q of corners) if (b[q] && !set.includes(q)) shut(b, q); settle(b); todo.push(b); } // which corners are taken: six cases, the others are turned or mirrored
  while (todo.length) { if (!(++steps & 63) && performance.now() - clock > 60) { await wait(0); clock = performance.now(); }
    const b = todo.pop(); if (b[LADIES] === N && !b[DEAD]) found.push([...b.subarray(LIST, LADIES)]); if (b[LADIES] === N || b[DEAD]) { old.push(b); continue; }
    high[n] = 9; for (let t = 1; t < n; t++) low[t] = Math.min(low[t - 1], b[LEFT + t]); for (let t = m; t; t--) high[t] = Math.min(high[t + 1], b[LEFT + t]); // the smallest budget up to t, and from t on
    let pick = -1, best = 1e9; for (let l = 0; l < K; l++) if (b[OPEN + l] && !b[HIT + l]) { let cost = 1000 * b[OPEN + l] + rim[l]; if (cost < best && b[EMPTY] < 4 && (to[l] < m ? low[to[l]] : high[from[l]]) > 0) cost += 1000; if (cost < best) { best = cost; pick = l; } } // a line that may stay empty has one choice more
    if (pick >= 0) { for (const q of on[pick]) if (b[q] && !b[DEAD]) { const next = copy(b); put(next, q); settle(next); (next[DEAD] ? old : todo).push(next); shut(b, q); settle(b); } todo.push(b); } else old.push(b); } // no pick: every line has a lady or stays empty, so one more lady would see four others
  return found.filter(Q => legal(n, Q));
};

Checks['09'] = async (data, say, kit) => {
  const { fmt, wait } = kit, facts = book(data), began = performance.now(), by = n => `${n} by ${n}`, lists = {}; let clock = began, looked = 0, made = 0, wrong = 0;
  const breathe = async () => { if (performance.now() - clock > 60) { await wait(0); clock = performance.now(); } };
  // 1. every stored dance: legal, one ring, the ladies listed in dancing order, no dance twice
  for (const n of facts.stored) { const seen = lists[n] = new Set(), all = facts.dances(n); looked += all.length;
    for (const d of all) { const Q = d.flat(); if (d.length !== 1 || legal(n, Q) !== 1) continue; const h = hands(n, new Set(Q)); if (Q.every((q, i) => h.get(q).includes(Q[(i + 1) % Q.length]))) seen.add(turned(n, Q)); }
    wrong += all.length - seen.size; }
  await say(wrong ? `${wrong} of the ${looked} dances stored with this page ${wrong === 1 ? 'is' : 'are'} wrong.` : `All ${looked} dances stored with this page are right: every lady holds exactly two hands, every floor is full, and it is always one single ring.`, !wrong);
  // 2. every dance of the recipe: legal, one ring, no dance twice, as many as the formula and the table say, and in keeping with the stored dances
  wrong = 0; for (let n = 5; n <= TOP; n++) if (!SMALL.includes(n)) { const stored = [...lists[n] || []], seen = lists[n] = new Set(), all = recipe(n); made += all.length;
    for (const d of all) { const Q = place(n, d); if (legal(n, Q) === 1) seen.add(turned(n, Q)); await breathe(); }
    if (seen.size !== all.length || seen.size !== formula(n) || seen.size !== facts.count(n) || stored.some(x => !seen.has(x)) || facts.complete(n) && stored.length !== seen.size) wrong = n; }
  await say(wrong ? `The recipe and the numbers on this page do not agree for ${by(wrong)}.` : `The recipe wrote down ${fmt(made)} dances, for floors up to ${by(TOP)}: all right, all different, each one single ring, and as many as the formulas say.`, !wrong);
  // 3. did the recipe miss one? First every way at all on 4 by 4, then the search, floor after floor, as far as we get in about ten seconds
  const same = (all, n) => { const found = new Set(all.map(Q => turned(n, Q))); return found.size === facts.count(n) && found.size === lists[n].size && [...found].every(x => lists[n].has(x)); };
  const tiny = await everyWay(4, breathe); await say(`Tried all ${fmt(2 ** 16)} ways to put ladies on a floor of ${by(4)}: ${tiny[0].length} is the most that can dance, and there are ${facts.count(4)} full dances.`, tiny[0].length === 2 * 4 - 2 && same(tiny, 4));
  let n = 3, last = 0, some = [];
  for (; n <= TOP; n++) { const t = performance.now(); if (n > facts.known + 1 && t - began + 1.5 * last > 1e4) break;
    const good = same(await search(n, wait), n); last = performance.now() - t; if (!good) some = null; else some?.push(facts.count(n));
    if (!good) await say(`${by(n)}: the full dances that the search finds are not the ones on this page.`, false);
    else if (n > facts.known) await say(`${by(n)}: ${fmt(facts.count(n))} full dances, exactly those of the recipe. None is missing.`, true);
    else if (some && n === 12) await say(`Searched every floor from ${by(3)} to ${by(12)} from scratch: ${some.join(', ')} full dances. None is missing.`, true);
    else if (some && n === facts.known) await say(`${by(13)} to ${by(n)}: ${some.slice(10).join(', ')}. None is missing. On 25 December 2026 the encyclopedia stopped here.`, true); }
  await say(`Not checked here: that the recipe misses nothing from ${by(n)} on. On a larger computer complete searches showed it up to ${by(facts.top)}, ${facts.two < facts.top ? `up to ${by(facts.two)} with two different programs` : 'with two different programs'}. Proved by hand, not here: that no more ladies fit, and the counting rules that let the search skip hopeless tries.`);
};
}
