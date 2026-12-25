// Seven swans a-swimming: every swan wants a lake of its own. What is the smallest island with n lakes, and how many are there?
{
// The only two functions that know the layout of data.json.
// read(data)[7] = { n: squares, different: islands, fixed: islands if turned and mirrored copies count too, boxes: counts for every size of box, as in the data, pictures: [rows, ...], all: is that every one? }
const read = data => Object.fromEntries(data.table.map(r => [r.lakes, { n: r.squares, different: r.islands, fixed: r.fixed, boxes: r.boxes, all: !!data.islands[r.lakes], pictures: (data.islands[r.lakes] || data.samples[r.lakes] || []).map(p => p.split('/')) }]));
// The endless families of islands that are the only ones of their size, each the double of the one before: [[lakes, rows], ...]
const families = data => [data.family, data.family.older_family, data.family.third_family].map(f => f.pictures.map((p, i) => [f.lakes[i], p.split('/')]));
// No island with k lakes can have fewer squares than this (why: see the check). It is often reached.
const bound = k => { let least = Infinity; for (let w = 3; w < k + 6; w++) least = Math.min(least, w + Math.max(w, Math.ceil(3 * k / (w - 1)) + 1)); return least - 1 + 2 * k; };

/* ---------- islands ---------- */
const SIDES = [[0, -1, 0, 0], [1, 0, 1, 0], [0, 1, 1, 1], [-1, 0, 0, 1]];   // top, right, bottom, left of a square: the way out, and the corner where the side starts
// Flood the picture: pieces of land and lakes, as lists of squares. Land and water both spread along edges, never through a corner.
const flood = (N, land) => {
  const mark = new Int16Array(N * N).fill(-1), pieces = [], lakes = [];
  for (let s = 0; s < N * N; s++) if (mark[s] < 0) { const all = [s]; let open = false; mark[s] = s;
    for (const q of all) for (const [dx, dy] of SIDES) { const x = q % N + dx, y = (q / N | 0) + dy, p = y * N + x;
      if (x < 0 || y < 0 || x >= N || y >= N) open = true; else if (mark[p] < 0 && !land[p] === !land[s]) { mark[p] = s; all.push(p); } }
    if (land[s]) pieces.push(all); else if (!open) lakes.push(all); }
  pieces.sort((a, b) => b.length - a.length); return { pieces, lakes, mark, squares: pieces.reduce((a, p) => a + p.length, 0) };
};
const turn = r => [...r[0]].map((_, x) => r.map(row => row[x]).reverse().join('')), eight = r => { const out = []; for (let k = 0; k < 4; k++) { out.push(r, r.map(s => [...s].reverse().join(''))); r = turn(r); } return out.map(v => v.join('/').replaceAll('o', '.')); };
const name = r => eight(r).sort()[0];                                       // the same for all turned and flipped copies
const test = r => { const N = Math.max(r.length, r[0].length), land = new Uint8Array(N * N); r.forEach((row, y) => [...row].forEach((c, x) => { land[y * N + x] = +(c === '#'); })); return flood(N, land); };
const crop = (N, land) => { const q = [...land.keys()].filter(q => land[q]), xs = q.map(q => q % N), x = Math.min(...xs), y = q[0] / N | 0, rows = []; for (let r = y; r <= (q.at(-1) / N | 0); r++) rows.push([...land.slice(r * N + x, r * N + Math.max(...xs) + 1)].map(v => v ? '#' : '.').join('')); return { rows, x, y }; };
// Doubling: every square moves twice as far, land fills the gaps next to land, and a lake opens between every four squares.
const twice = r => Array.from({ length: 2 * r.length - 1 }, (_, y) => Array.from({ length: 2 * r[0].length - 1 }, (_, x) => !(x % 2 && y % 2) && (r[y >> 1][x >> 1] === '#' || r[y + 1 >> 1][x + 1 >> 1] === '#') ? '#' : '.').join(''));
// Cut off the two squares beside a missing corner: one lake less, two squares less. All the ways to do it, for each corner of the box.
const trim = r => { const out = []; for (let k = 0; k < 4; k++, r = turn(r)) if (r[0][0] !== '#' && r[0][1] === '#' && r[1][0] === '#' && r[1][1] !== '#') out.push(['..' + r[0].slice(2), '.' + r[1].slice(1), ...r.slice(2)]); return out; };
const won = {}, displayed = new Set(); let feast = false;                   // golden swans: won[lakes] = names of the islands you built; the names of those you were shown; was there a feast for all seven?

/* ---------- needlework ---------- */
// The shores as closed loops of corners [x, y, side before, side after, kind], land on the right hand. Kind: 1 outer corner, -1 inner corner, 0 two squares that touch only here
const shores = (N, land) => {
  const at = (x, y) => x >= 0 && y >= 0 && x < N && y < N && land[y * N + x], done = new Set(), loops = [];
  for (let q = 0; q < N * N; q++) if (land[q]) for (let s = 0; s < 4; s++) {
    let x = q % N, y = q / N | 0, d = s; const loop = [];
    while (!at(x + SIDES[d][0], y + SIDES[d][1]) && !done.has((y * N + x) * 4 + d)) { done.add((y * N + x) * 4 + d);
      const e = (d + 1) % 4, [ox, oy] = SIDES[d], [ax, ay, cx, cy] = SIDES[e], beyond = at(x + ax + ox, y + ay + oy), X = x + cx, Y = y + cy;
      if (!at(x + ax, y + ay)) { loop.push([X, Y, d, e, beyond ? 0 : 1]); d = e; } else { x += ax; y += ay; if (beyond) { x += ox; y += oy; loop.push([X, Y, d, (d + 3) % 4, -1]); d = (d + 3) % 4; } } }
    if (loop.length) loops.push([q, loop]); }
  return loops;
};
const line = (loop, inset, outer, inner) => {                               // -> [Path2D, length], rounded, moved `inset` into the land
  const p = new Path2D(), c = loop.map(([X, Y, d, e, k]) => [X - inset * (SIDES[d][0] + SIDES[e][0]), Y - inset * (SIDES[d][1] + SIDES[e][1]), k > 0 ? outer : k < 0 ? inner : 0]);
  const mid = i => { const a = c[i % c.length], b = c[(i + 1) % c.length]; return [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2]; }; let long = 0;
  p.moveTo(...mid(c.length - 1)); c.forEach(([x, y, r], i) => { const b = c[(i + 1) % c.length]; p.arcTo(x, y, ...mid(i), r); long += Math.abs(x - b[0]) + Math.abs(y - b[1]) - r * .43; }); p.closePath(); return [p, long];
};
const SWAN = ['..WW.....', '.OWWW....', '....W....', '...WW....', '..WW..WW.', '.WWWWWWWW', '.WWWWWWW.', '..WWWWW..'],
  UP = ['......W...', '.....WW...', '....WWW...', '....WWW...', 'OWWWWWWWW.', '....WWWWWW', '..........', '..........'], DOWN = ['..........', '..........', '..........', '..........', 'OWWWWWWWW.', '....WWWWWW', '.....WWW..', '......WW..'],
  WAVE = ['I..II..I', '.II..II.'], BACK = ['.II..II.', 'I..II..I'];

Toys['07'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, reduced, fmt } = kit, { THREAD, sprite, shade } = Stitch, best = read(data), last = Math.max(...Object.keys(best)), hem = w => Math.max(54, w * .12);
  const art = [{}, { W: THREAD.Y }].map(swap => [SWAN, UP, DOWN].map(m => sprite(m, 12, swap))), waves = [WAVE, BACK].map(m => sprite(m, 8));
  for (const [k, r] of families(data).flat()) best[k] ||= { n: r.join('').split('#').length - 1, different: 1, all: true, pictures: [r] };   // the families go on where the table ends
  const small = f => f.lakes.length > 0 && f.pieces.length === 1 && f.squares === (best[f.lakes.length]?.n ?? bound(f.lakes.length));   // is this one of the smallest islands? Beyond the table: as small as the bound allows
  let N = 9, land = new Uint8Array(81), shown = land.slice(), seen = flood(N, land), h = 7, nr = 0, by = 'us', own = false, fresh = true, big = false, gap = '';
  let swans = [], rings = [], flips = [], pace = 0, grow = null, wet = [], stale = true, clock = 0, idle = 0; const ground = document.createElement('canvas');
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:clamp(1.45em,(560px - 100vw)*999,2.9em)' });
  const mid = q => [q % N + .5, (q / N | 0) + .5], many = (n, w) => `${n} ${w}${n === 1 ? '' : 's'}`, unit = w => w / (N + .5), sharp = () => Math.min(3, devicePixelRatio || 1);

  const paintGround = w => {                                                // sea, lakes, land and stitches, one unit = one square; repainted only when the land changes. Loose pieces are pale, but not while squares are still arriving
    const s = unit(w) * sharp(), g = ground.getContext('2d'), now = flood(N, shown), main = new Set(flips.length ? now.pieces.flat() : now.pieces[0]), loops = shores(N, shown), thread = small(now) ? THREAD.Y : C.white;
    ground.width = ground.height = Math.round(w * sharp()); stale = false; g.fillStyle = C.blue; g.fillRect(0, 0, ground.width, ground.height); g.setTransform(s, 0, 0, s, s * .25, s * .25);
    g.fillStyle = C.white; g.globalAlpha = .55; for (let y = 0; y <= N; y++) for (let x = 0; x <= N; x++) { g.fillRect(x - .07, y - .015, .14, .03); g.fillRect(x - .015, y - .07, .03, .14); } g.globalAlpha = 1;
    g.fillStyle = THREAD.B; for (const q of [...now.lakes.flat(), ...wet]) g.fillRect(q % N - .01, (q / N | 0) - .01, 1.02, 1.02);
    const felt = new Path2D(), loose = new Path2D(); for (const [q, c] of loops) (main.has(q) ? felt : loose).addPath(line(c, 0, .2, .2)[0]);
    g.save(); g.translate(0, .09); g.fillStyle = C.deep; g.fill(felt); g.fill(loose); g.restore(); g.fillStyle = C.light; g.fill(felt); g.fillStyle = shade(THREAD.L, .8); g.fill(loose);
    g.strokeStyle = C.deep; g.globalAlpha = .55; g.lineWidth = .035; g.beginPath();
    for (let q = 0; q < N * N; q++) if (shown[q]) { const x = q % N, y = q / N | 0; if (x < N - 1 && shown[q + 1]) { g.moveTo(x + 1, y + .2); g.lineTo(x + 1, y + .8); } if (y < N - 1 && shown[q + N]) { g.moveTo(x + .2, y + 1); g.lineTo(x + .8, y + 1); } } g.stroke(); g.globalAlpha = 1;
    g.lineCap = 'round'; g.strokeStyle = thread; g.lineWidth = .065; for (const [q, c] of loops) if (main.has(q)) { const [p, long] = line(c, .13, .12, .3), k = long / Math.max(4, Math.round(long / .29)); g.setLineDash([k * .5, k * .5]); g.stroke(p); }
    g.setLineDash([]); g.lineWidth = .07; const cross = new Path2D(), ring = new Path2D();                       // corners: a stitch holds the water, a ring marks two pieces that only touch
    for (const [q, c] of loops) for (const [x, y, d, e, kind] of c) if (!kind) { const other = (d === 0 || d === 3 ? y - 1 : y) * N + (d < 2 ? x : x - 1); if (now.mark[other] === now.mark[q]) { cross.moveTo(x - .1, y - .1); cross.lineTo(x + .1, y + .1); cross.moveTo(x + .1, y - .1); cross.lineTo(x - .1, y + .1); } else if (!flips.length) { ring.moveTo(x + .15, y); ring.arc(x, y, .15, 0, 7); } }
    g.stroke(cross); g.strokeStyle = THREAD.O; g.stroke(ring);
  };
  const sea = canvas(w => w + hem(w), (g, w) => {
    const u = unit(w), put = (a, x, y, k, right) => { g.save(); g.translate(x, y); if (right) g.scale(-1, 1); g.drawImage(a, -a.width / 24 * k, -a.height / 24 * k, a.width / 12 * k, a.height / 12 * k); g.restore(); };
    if (stale || ground.width !== Math.round(w * sharp())) paintGround(w); g.drawImage(ground, 0, 0, w, w);
    const z = hem(w) / 54; g.font = `500 ${12 * z}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center';       // the hem: seven golden swans to win
    for (let k = 1; k < 8; k++) { const x = (k - .5) * w / 7, f = won[k] && !swans.some(s => s.prize === k); g.globalAlpha = f ? 1 : .3; put(art[f ? 1 : 0][0], x, w + 22 * z + (f && !reduced ? Math.sin(clock * 2 + k) * z : 0), 3.2 * z); g.globalAlpha = 1; g.fillStyle = f ? C.white : C.dim; g.fillText(many(k, 'lake'), x, w + 51 * z); }
    g.translate(u * .25, u * .25);
    for (let q = 0; q < N * N; q++) if (q * 7919 % 13 < 2 && q % N && q % N < N - 1 && !shown[q - 1] && !shown[q] && !shown[q + 1]) { const [x, y] = mid(q); g.drawImage(waves[(clock * 1.3 + q) & 1], (x - .36) * u, (y - .09) * u, u * .72, u * .18); }
    if (grow) { const t = grow.t * grow.t * (3 - 2 * grow.t), k = 1 + (grow.from - 1) * (1 - t); for (const pass of [C.deep, null]) for (const [x, y, X, Y, wet] of grow.squares) { g.fillStyle = pass || (wet ? THREAD.B : C.light); g.fillRect((x + (X - x) * t) * u, (y + (Y - y) * t + (pass ? .09 : 0)) * u, k * u, k * u); } }
    for (const r of rings) { g.strokeStyle = C.white; g.globalAlpha = 1 - r.t; g.lineWidth = u * .06; g.setLineDash([u * .12, u * .1]); g.beginPath(); g.arc(r.x * u, r.y * u, u * (.1 + .36 * r.t), 0, 7); g.stroke(); } g.globalAlpha = 1; g.setLineDash([]);
    for (const s of [...swans].sort((a, b) => a.y - b.y)) { const air = s.air && s.t < 1, high = air ? Math.sin(Math.PI * Math.max(0, s.t)) : 0;
      put(art[s.gold ? 1 : 0][air ? 1 + (Math.floor(clock * 8 + s.seed * 9) & 1) : 0], s.x * u, (s.y - .04 - high * .5 + (air || reduced ? 0 : Math.sin(clock * 2.2 + s.seed * 6) * .025)) * u, u * (air ? .1 + .02 * high : .093), s.right); }
  }, 'Open water with an island. Tap a square to raise or sink land.');

  /* ---------- swans ---------- */
  const splash = (x, y) => { if (!reduced) rings.push({ x, y, t: 0 }); };
  const go = (s, x, y, air, time, wait = 0) => { Object.assign(s, { ax: s.x, ay: s.y, bx: x, by: y, t: reduced ? 1 : -wait / time, air, time }); if (Math.abs(x - s.x) > .1) s.right = x > s.x; if (reduced) { s.x = x; s.y = y; } };
  const fly = (s, x, y, wait) => go(s, x, y, true, Math.min(1.1, .45 + Math.hypot(x - s.x, y - s.y) * .05), wait);
  const settle = () => {                                                    // every lake gets a swan; a swan without a lake looks for another one or flies away
    const need = new Set(seen.lakes), free = []; let k = 0;
    for (const s of swans) if (!s.gold) { const l = !s.gone && [...need].find(l => l.includes(s.home)); if (l) { need.delete(l); s.lake = l; } else free.push(s); }
    for (const l of need) { const c = l.map(mid), avg = i => c.reduce((a, p) => a + p[i], 0) / l.length, X = avg(0), Y = avg(1), far = c.map(([x, y]) => Math.hypot(x - X, y - Y)), i = far.indexOf(Math.min(...far)), [x, y] = c[i];
      let s = free.sort((a, b) => Math.hypot(b.x - x, b.y - y) - Math.hypot(a.x - x, a.y - y)).pop(); if (!s) { s = { x: x + (x > N / 2 ? 1 : -1) * N * .7, y: y - N * .55, seed: Math.random() }; swans.push(s); }
      Object.assign(s, { gone: false, lake: l, home: l[i], next: 0 }); fly(s, x, y, (grow ? 1 : 0) + k++ * Math.min(.12, 1.5 / need.size)); }
    for (const s of free) if (!s.gone) { Object.assign(s, { gone: true, home: -1 }); fly(s, s.x + (s.x > N / 2 ? 1 : -1) * N * .7, s.y - N * .7); }
    if (reduced) swans = swans.filter(s => !s.gone);
  };

  /* ---------- the game ---------- */
  const tell = (...words) => say.replaceChildren(...words), bold = t => el('b', {}, t), touching = () => shores(N, land).some(([, c]) => c.some(v => !v[4]));
  const report = prize => {
    const k = seen.lakes.length, n = seen.squares, b = best[k] ?? (small(seen) ? { n } : null), p = seen.pieces.length, next = best[k + 1], lakes = many(k, 'lake');
    if (!n) tell('Open water. Drag a finger to raise land. Close a ring and a swan will come.');
    else if (by === 'us') tell(...(big ? [bold(`Doubled! ${lakes} with ${n} squares. `), b.different === 1 ? 'Again the least, and the only one there is.' : 'Once more nobody can do it with fewer.'] : fresh ? [bold(`${many(k, 'swan')} on ${lakes}, and only ${n} squares of land. `), 'Tap a square of land!'] : [bold(`${lakes} with ${n} squares. `), gap ? '' : 'Nobody can do it with fewer. ', b.different === 1 ? 'The only such island.' : b.all ? `Island ${nr % b.different + 1} of ${fmt(b.different)}.` : b.different ? `One of ${fmt(b.different)} ways.` : '', gap]));
    else if (p > 1) tell(`${k ? lakes + ', but ' : ''}${p} pieces of land. `, touching() ? 'A corner is not enough to join them.' : 'Join them edge to edge to make one island.');
    else if (!k) tell(`${many(n, 'square')} of land, no lake yet. Close a ring and a swan will come.`);
    else if (n !== b?.n) tell(`${lakes} with ${n} squares. `, !b ? `The list ends at ${last} lakes. At least ${bound(k)} are needed here.` : n === b.n + 1 ? `Only one too many: the best is ${b.n}.` : `The best is ${b.n}.`);
    else if (prize === 'first') tell(bold('A golden swan! '), `${n} squares is the least for ${lakes}. `, next ? `Now ${k + 1} lakes with ${next.n}?` : '');
    else tell(bold(`${lakes} with ${n} squares: as small as can be! `), prize && b.different ? won[k].size < b.different ? `You built ${won[k].size} of the ${fmt(b.different)} islands.` : b.different === 1 ? 'The only such island.' : `You built all ${b.different} islands!` : own || brush >= 0 ? '' : 'Can you build one from open water?');
  };
  const update = () => { seen = flood(N, land); settle(); stale = true; if (!seen.squares) own = true; report(); if (reduced) sea.redraw(); };
  const reward = () => {                                                    // when the finger lifts: is this one of the smallest islands, and did you build it yourself?
    const k = seen.lakes.length; if (by !== 'you' || seen.pieces.length !== 1 || best[k]?.n !== seen.squares) return;
    const id = name(crop(N, land).rows), first = !won[k]; if (!own && displayed.has(id)) return; (won[k] ||= new Set()).add(id); report(first && k < 8 ? 'first' : 'more');
    if (first && k < 8) { h = k + 1; nr = 0; pick.set(numbers.indexOf(h)); }  // the buttons follow to the next puzzle
    if (reduced) { if (first && k < 8 && all()) parade(); sea.redraw(); return; } swans.forEach((s, i) => { if (!s.gone && s.t >= 1) go(s, ...mid(s.home), true, .6, i * .07); });
    if (first && k < 8) { const s = { ...swans.find(s => !s.gone && !s.gold), gold: true, gone: true, home: -1, prize: k, seed: 0 }, u = unit(sea.w); go(s, (k - .5) * sea.w / 7 / u - .25, (sea.w + 22 * hem(sea.w) / 54) / u - .25, true, 1.5, .3); swans.push(s); }
  };
  const all = () => [1, 2, 3, 4, 5, 6, 7].every(k => won[k]), parade = () => { feast = true; for (let i = 0; i < 7 && !reduced; i++) { const s = { x: -1.5 - Math.abs(i - 3) * .9, y: N / 2 + (i - 3) * N / 8, gold: true, gone: true, seed: i / 5 }; go(s, N * 1.7, s.y - 1, true, 4); swans.push(s); } tell(bold('Seven golden swans! '), 'You solved 1 to 7 lakes. Merry Christmas!'); };
  const finish = () => { shown.set(land); flips = []; wet = []; grow = null; };
  const side = r => Math.max(r.length, r[0].length), room = k => Math.max(9, ...(best[k]?.pictures || []).map(r => side(r) + 2 | 1));   // squares along the picture for k lakes, with some sea around
  const place = (r, M) => {                                                 // put a picture in the middle of M x M squares; the swans stay where they are on the screen
    const f = (M + .5) / (N + .5); for (const s of swans) { for (const k of ['x', 'y', 'ax', 'ay', 'bx', 'by']) s[k] = (s[k] + .25) * f - .25; if (M !== N) s.home = -1; } if (M !== N) { N = M; shown = new Uint8Array(N * N); }
    const X = N - r[0].length >> 1, Y = N - r.length >> 1; land = new Uint8Array(N * N); r.forEach((row, y) => [...row].forEach((c, x) => { land[(Y + y) * N + X + x] = +(c === '#'); })); return [X, Y, f];
  };
  const sweep = slow => { flips = [...land.keys()].filter(q => land[q] !== shown[q]).sort((a, b) => a % N + (a / N | 0) - b % N - (b / N | 0)); pace = slow ? flips.length / .45 : N * N / .5; if (reduced) finish(); };
  const WIDE = 13, stays = r => side(r) <= WIDE && small(test(twice(r)));   // still one of the smallest when doubled?
  const album = {}, pages = k => album[k] ||= best[k].pictures.map(r => [stays(r) ? 0 : new Set(eight(r)).size, r]).sort((a, b) => a[0] - b[0]).map(v => v[1]);       // first those, then the most symmetric
  const show = i => { const list = pages(h); let r = list[i % list.length]; for (let k = i / list.length | 0; k-- > 0;) r = turn(r); nr = i; by = 'us'; own = big = false; displayed.add(name(r)); finish(); place(r, room(h)); sweep(); update(); label(); };   // after the last one they come back turned
  const double = () => {
    finish(); fresh = false; const { rows, x, y } = crop(N, land), old = land, M = N, r = twice(rows), f = test(r), k = f.lakes.length, id = name(r), top = small(f), homes = swans.map(s => s.home);
    if (side(rows) > WIDE) { const only = small(seen) && best[seen.lakes.length]?.different === 1; tell(bold(`Next: ${many(k, 'lake')}, ${fmt(f.squares)} squares. `), only ? 'Too fine to draw. The only one, and so on without end.' : 'Too fine to draw on this screen.'); return; }
    const [X, Y, from] = place(r, Math.max(room(k), side(r) + 2 | 1)), to = q => [X + 2 * (q % M - x), Y + 2 * ((q / M | 0) - y)], wet = new Set(seen.lakes.flat());
    grow = reduced ? null : { t: 0, from, squares: [...old.keys()].filter(q => old[q] || wet.has(q)).map(q => [(q % M + .25) * from - .25, ((q / M | 0) + .25) * from - .25, ...to(q), !old[q]]) }; shown.fill(0);
    swans.forEach((s, i) => { if (homes[i] >= 0) { const [a, b] = to(homes[i]); s.home = b * N + a; go(s, a + .5, b + .5, false, .7); } });
    if (top && !best[k]?.pictures.length) { (best[k] ||= { n: f.squares, pictures: [] }).pictures.push(r); numbers.push(k); numbers.sort((a, b) => a - b); }   // the data has no picture for this number, but now we have one
    if (best[k]?.pictures.length) { h = k; pick.set(numbers.indexOf(k)); nr = pages(k).findIndex(p => name(p) === id); } big = top && (by === 'us' || !own); by = big ? 'us' : 'you'; if (big) displayed.add(id); if (reduced) finish(); update(); if (!big) reward(); label();
  };

  /* ---------- painting with a finger: from water you raise land, along land you sink it, and from land out to the water the island grows ---------- */
  const high = 'min(100svh - 150px,max(420px,100svh - 330px))';             // the picture and its buttons fit on the screen together
  let brush = -1, from = null, down = null, X = 0, Y = 0;                   // X, Y: the square under the finger; it changes only when the finger is clearly in the next one. down: where the finger touched, until it leaves that square
  const spot = e => sea.at(e).map(v => Math.max(0, Math.min(N - .01, v / unit(sea.w) - .25)));
  const dab = (x, y) => { const q = y * N + x; if (land[q] === brush) return false; land[q] = shown[q] = brush; by = 'you'; splash(x + .5, y + .5); return true; };
  Object.assign(sea.el.style, { touchAction: 'none', cursor: 'pointer', maxWidth: `max(300px,${high})` });
  sea.el.addEventListener('pointerdown', e => { if (!e.isPrimary || e.button) return; const [x, y] = sea.at(e); fresh = false;
    if (y > sea.w) { const k = Math.min(7, 1 + (x / sea.w * 7 | 0)), b = best[k]; tell(bold(`${many(k, 'lake')}: `), `the best is ${b.n} squares. `, won[k] ? b.different === 1 ? 'You built the only one there is.' : `You built ${won[k].size} of ${fmt(b.different)}.` : 'Build it and win the golden swan.'); return; }
    finish(); from = down = spot(e); [X, Y] = from.map(Math.floor); brush = land[Y * N + X] ? 0 : 1; big = false; dab(X, Y); update(); label(); sea.el.setPointerCapture(e.pointerId); });
  sea.el.addEventListener('pointermove', e => { if (brush < 0 || !e.isPrimary) return; const to = spot(e), n = Math.ceil(Math.hypot(to[0] - from[0], to[1] - from[1]) / .1); let any = false;
    for (let i = 1; i <= n; i++) { const [x, y] = [0, 1].map(k => from[k] + (to[k] - from[k]) * i / n), next = (v, c) => v > c + 1.14 ? c + 1 : v < c - .14 ? c - 1 : c, x2 = next(x, X), y2 = next(y, Y);
      if (down && (x2 !== X || y2 !== Y)) { if (!brush && !land[y2 * N + x2]) { if (Math.hypot(x - down[0], y - down[1]) < .5) continue; brush = 1; any = dab(X, Y); } down = null; }   // a tap that slips over the edge still sinks land
      if (brush && x2 !== X && y2 !== Y && !land[Y * N + x2] && !land[y2 * N + X]) any = (Math.abs(x - X - .5) > Math.abs(y - Y - .5) ? dab(x2, Y) : dab(X, y2)) || any;   // a stroke of land never breaks at a corner
      if (x2 !== X || y2 !== Y) { X = x2; Y = y2; any = dab(X, Y) || any; } } from = to; if (any) update(); });
  for (const t of ['pointerup', 'pointercancel']) sea.el.addEventListener(t, e => { if (brush >= 0 && e.isPrimary) { brush = -1; reward(); label(); } });

  const more = button('', () => { fresh = false; show(by === 'us' ? nr + 1 : Math.max(0, nr)); }, 'gold'), larger = button('Double it', double, 'alt'); more.style.cssText = 'flex:1;padding-inline:8px'; larger.style.cssText = 'padding-inline:14px';
  const clear = button('Clear', () => { fresh = big = false; finish(); place(['.'], 9); by = 'you'; sweep(); update(); label(); }, 'alt'); clear.style.cssText = 'margin-left:auto';
  const label = () => { more.textContent = by !== 'us' ? `Smallest with ${many(h, 'lake')}` : best[h].pictures.length > 1 ? `Another with ${many(h, 'lake')}` : 'Turn it around'; const r = seen.squares && crop(N, land).rows; larger.disabled = !r || side(r) < 2; };
  // Not every number of lakes has a picture in the data. Doubling and trimming gives some more, tested like everything else: one of the 46,890,392 with 60 lakes, for example.
  for (const k of [10, 11, 12, 13, 14, 15]) for (const p of pages(k)) if (!stays(p)) break; else for (const r of [twice(p), ...trim(twice(p))]) { const f = test(r), b = best[f.lakes.length]; if (b && !b.pictures.length && small(f)) b.pictures.push(r); }
  const numbers = Object.keys(best).map(Number).filter(k => best[k].pictures.length), pick = stepper('Lakes', numbers, h - 1, v => { const a = Math.min(h, v) + 1, b = Math.max(h, v) - 1; gap = a > b ? '' : ` No picture for ${a < b ? `${a} to ${b}` : a}.`; h = v; fresh = false; show(0); gap = ''; }), acts = btns(more, larger); pick.append(clear); acts.style.maxWidth = pick.style.maxWidth = `max(27rem,${high})`;
  root.append(say, el('div', { class: 'beside' }, sea.el, el('div', {}, acts, pick, el('p', { class: 'dim' }, 'Tap or drag to raise or sink land. Corners do not join land, but they do stop water. Build a smallest island yourself to win its golden swan.'))));
  show(0); if (all() && !feast) parade();
  let near = false, begun = false; const eye = new IntersectionObserver(e => { const v = e.at(-1); begun ||= v.intersectionRatio > .45; near = begun && v.isIntersecting; }, { threshold: [0, .5] }); eye.observe(sea.el);   // the swans wait until you look
  const stop = reduced ? () => {} : loop((t, dt) => {
    if (!near) return; clock += dt; let busy = rings.length || flips.length || grow;
    if (grow) { grow.t += dt / .7; if (grow.t >= 1) { for (const [, , X, Y, lake] of grow.squares) if (lake) wet.push(Y * N + X); else shown[Y * N + X] = 1; grow = null; stale = true; sweep(true); } } else
    if (flips.length) { for (const q of flips.splice(0, Math.max(1, Math.ceil(pace * dt)))) shown[q] = land[q]; if (!flips.length) wet = []; stale = true; }
    for (const r of rings) r.t += dt / .55; rings = rings.filter(r => r.t < 1);
    for (const s of [...swans]) if (s.t < 1) { busy = true; s.t = s.t < 0 ? Math.min(0, s.t + dt / s.time) : s.t + dt / s.time; const k = Math.max(0, Math.min(1, s.t)), e = s.gold || !s.air ? k * k * (3 - 2 * k) : s.gone ? k * k : 1 - (1 - k) ** 2; s.x = s.ax + (s.bx - s.ax) * e; s.y = s.ay + (s.by - s.ay) * e;
        if (s.t >= 1 && s.air && (!s.gone || s.prize)) { splash(s.x, s.y); if (s.prize && all()) parade(); } }
      else if (!s.gone && clock > s.next) { const from = mid(s.home), close = s.lake.filter(q => { const [x, y] = mid(q); return Math.abs(x - from[0]) + Math.abs(y - from[1]) === 1; }); if (s.next && close.length) { s.home = close[Math.random() * close.length | 0]; go(s, ...mid(s.home), false, 1.7); } else if (s.next) s.right = !s.right; s.next = clock + 2 + Math.random() * 5; }
    swans = swans.filter(s => !(s.gone && s.t >= 1)); idle += dt; if (busy || idle > .08) { idle = 0; sea.redraw(); }
  });
  return () => { stop(); eye.disconnect(); sea.stop(); };
};

// Every island in a box of w x l squares that leaves `sea` squares of the box to the sea and wastes nothing, or exactly `waste` (the check explains this), as strings of w x l signs.
// The box is filled square by square. A situation is c, the last square of each column (0 sea, no land yet; 1 sea under land; 2 lake; 3, 4, ... land, equal numbers are joined),
// whether this row has met land, and the sea and the waste that are left. Equal situations are kept only once. pause() lets the page breathe; if it returns true, the time is over.
const build = async (w, l, sea, waste, pause) => {
  if (w > 13) throw new Error('this box is too wide for the short search');  // the keys below would no longer fit into 53 bits
  const size = w * l, layers = [[{ c: Array(w).fill(0), met: 0, sea, waste, to: [], ok: false }]]; let steps = 0;
  for (let q = 0; q < size; q++) {
    const x = q % w, end = x === w - 1, known = new Map(), next = []; layers.push(next);
    for (const v of layers[q]) {
      if (++steps % 256 === 0 && await pause()) return null;
      const c = v.c, met = v.met, up = c[x], left = x ? c[x - 1] : 0;
      const put = (sign, now, old, join, met, sea, waste) => {               // square x becomes `now`, and the land that was called `old` is called `join`; then the pieces get the names 3, 4, ... from left to right
        const row = Array(w), names = [0, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0]; let k = 3, key = 0;
        for (let i = 0; i < w; i++) { let a = i === x ? now : c[i]; if (a === old) a = join; if (a > 2) a = names[a] ||= k++; row[i] = a; key = key * 11 + a; }
        if (end) met = 0; key = ((key * 2 + met) * 64 + sea) * 2 + waste; let n = known.get(key); if (!n) { n = { c: row, met, sea, waste, to: [], ok: false }; known.set(key, n); next.push(n); } v.to.push([sign, n]); };
      const land = (up === 1) + (left < 2 && met > 0) + (up > 2 && up === left), pond = (up === 2) + (left === 2);   // waste: land again after the sea, a ring of land, two lake squares side by side
      if (land <= v.waste) put('#', up > 2 ? up : left > 2 ? left : 10, up > 2 && left > 2 ? left : -1, up, 1, v.sea, v.waste - land);
      if (up > 2 && c.indexOf(up) === c.lastIndexOf(up)) continue;            // water here would cut a piece of land off
      if (up > 1 && left > 1 && !end && q < size - w && pond <= v.waste) put('o', 2, -1, 0, met, v.sea, v.waste - pond);
      if (v.sea && up !== 2 && left !== 2 && (met || !end)) put('.', up ? 1 : 0, -1, 0, met, v.sea - 1, v.waste);
    }
    for (const v of layers[q]) v.c = null;
  }
  for (const v of layers[size]) v.ok = !v.sea && !v.waste && v.c.includes(3) && v.c.every(a => a === 1 || a === 3);   // one piece of land, and no open lake at the lower edge
  for (let q = size; q--;) { for (const v of layers[q]) v.ok = v.to.some(m => m[1].ok); if (await pause()) return null; }
  const found = [], walk = (v, box) => { if (box.length === size) found.push(box); else for (const [sign, n] of v.to) if (n.ok) walk(n, box + sign); }; if (layers[0][0].ok) walk(layers[0][0], ''); return found;
};
Checks['07'] = async (data, say, kit) => {
  const best = read(data), last = Math.max(...Object.keys(best).map(Number)), { fmt, wait } = kit, begin = performance.now(); let t = begin;
  const rest = async () => { if (performance.now() > t + 40) { await wait(0); t = performance.now(); } }, list = a => a.length > 1 ? `${a.slice(0, -1).join(', ')} and ${a.at(-1)}` : `${a[0]}`;

  // 1. No theory: grow every island square by square. An island of n squares with j joined sides and p grid points has 1 + 3n - j - p lakes (Euler). So one more square changes the number of lakes by gain().
  const M = 14, W = 2 * M + 3, PARTS = 60, taken = new Uint8Array(W * (M + 2)), land = taken.slice(), used = new Uint8Array((W + 1) * (M + 3)), count = Array.from({ length: M + 1 }, () => new Int32Array(9)), first = W + M + 1, open = [first];
  let part = 0, turnOf = 0; for (let q = 0; q <= first; q++) taken[q] = 1; for (let y = 0; y < M + 2; y++) taken[y * W] = taken[y * W + W - 1] = 1;   // the first square is the leftmost one of the top row
  const gain = q => { const a = q + (q / W | 0), b = a + W + 1; return 3 - land[q - 1] - land[q + 1] - land[q - W] - land[q + W] - (used[a] ? 0 : 1) - (used[a + 1] ? 0 : 1) - (used[b] ? 0 : 1) - (used[b + 1] ? 0 : 1); };
  const reach = p => { if (!taken[p]) { taken[p] = 1; open.push(p); } }, touch = (q, by) => { const a = q + (q / W | 0), b = a + W + 1; used[a] += by; used[a + 1] += by; used[b] += by; used[b + 1] += by; };
  const grow = (i, n, lakes) => {                                           // open[i] becomes square number n
    if (n === 7 && turnOf++ % PARTS !== part) return;                       // the work is cut into parts so that the page stays awake
    const q = open[i], size = open.length; lakes += gain(q); if (n > 6 || !part) count[n][lakes]++;
    land[q] = 1; touch(q, 1); reach(q - 1); reach(q + 1); reach(q - W); reach(q + W);
    if (n < M - 1) for (let k = i + 1; k < open.length; k++) grow(k, n + 1, lakes); else for (let k = i + 1; k < open.length; k++) count[M][lakes + gain(open[k])]++;
    while (open.length > size) taken[open.pop()] = 0; land[q] = 0; touch(q, -1); };
  for (; part < PARTS; part++) { turnOf = 0; grow(0, 1, 1); await wait(0); } const drawn = count.reduce((a, c) => a + c.reduce((x, y) => x + y), 0);
  const few = [1, 2, 3].map(h => { const n = count.findIndex(c => c[h]); return [h, n, count[n]?.[h]]; });
  await say(`No theory, only patience: this device drew every island of up to ${M} squares, ${fmt(drawn)} of them, turned and mirrored copies included. One lake takes ${few[0][1]} squares (${few[0][2]} islands), two take ${few[1][1]} (${few[1][2]}), three take ${few[2][1]} (${few[2][2]}). The table says the same.`, few.every(([h, n, c]) => best[h].n === n && best[h].fixed === c));

  // 2. A little theory. n squares have 4n sides. At least n - 1 pairs of squares are joined, the coast of an island that fills a box of w x l is at least 2(w + l) long, and each of h lakes has at least 4 sides.
  //    So 4n >= 2(n - 1) + 2(w + l) + 4h, that is n >= w + l - 1 + 2h. Whatever is above that is waste: a ring of joined squares, a dent in the coast, or a lake of two squares.
  const m = best[7].n - 1, S = m + 1 - 14, a = S >> 1, b = S - a;
  await say(`Why 7 lakes need ${m + 1} squares. Counting sides shows: an island with 7 lakes that fits exactly into a box of a by b squares has at least a + b + 13 squares of land. With ${m} squares of land, a + b is at most ${S}, so the box has at most ${a} × ${b} = ${a * b} squares. But ${m} squares of land and 7 lakes need ${m + 7}.`, a * b < m + 7);
  let end = Infinity; const pause = async () => { await rest(); return performance.now() > end; };
  const every = async (h, n) => {                                           // all islands of n squares with h lakes: every box that is possible, with or without one waste; null when the time is over
    const all = []; let fixed = 0, bad = 0; for (let waste = 0, T = n + 1 - 2 * h; waste < T; waste++) for (let w = 3; 2 * w <= T - waste; w++) { const l = T - waste - w, room = w * l - n - h; if (room < 0) continue; if (waste > 1) throw new Error('this box is too roomy for the short search');
      for (const sea of waste ? [room, room - 1] : [room]) if (sea >= 0) { const found = await build(w, l, sea, waste, pause); if (!found) return null; for (const box of found) { if (await pause()) return null; const r = box.match(new RegExp(`.{${w}}`, 'g')), f = test(r);
        if (f.lakes.length === h && f.squares === n && f.pieces.length === 1) { all.push(name(r)); fixed += w === l ? 1 : 2; } else if (!waste) bad++; } } } return { names: new Set(all), fixed, count: all.length, bad }; };
  const probe = [[1, 8], [2, 12]], again = []; for (const [h, n] of probe) again.push((await every(h, n)).fixed);
  await say(`A faster search builds on this. Tested on islands with one square too many, it finds as many as the patient one: ${probe.map(([h, n], i) => `${again[i]} with ${n} squares and ${h} ${h > 1 ? 'lakes' : 'lake'}`).join(', ')}.`, probe.every(([h, n], i) => again[i] === count[n][h]));
  // 3. The table itself: sizes, numbers and pictures. First 1 to 12 lakes, then the numbers on the way of the endless families, then the rest until the time is over.
  const all = Object.keys(best).map(Number), alone = all.filter(k => best[k].different === 1), kin = families(data), goal = Object.fromEntries(kin.flat().map(([k, r]) => [name(r), k])), way = new Set(), done = new Set(); let wrong = '';
  for (const k of all) { for (const r of best[k].pictures) if (goal[name(twice(r))]) way.add(k); await rest(); }
  const compare = async h => { const { n, different, fixed, pictures, all } = best[h], less = await every(h, n - 1), now = less && await every(h, n), known = new Set(pictures.map(name)); if (!now) return false;
    done.add(h); wrong = less.fixed ? `${h} lakes: there is a smaller island than the table says.` : now.bad ? `${h} lakes: the search drew an island that fails the flood test.` : now.names.size !== different || now.fixed !== fixed ? `${h} lakes: the table says ${different} different islands of ${n} squares, ${fixed} with turned copies. The search finds ${now.names.size}, and ${now.fixed}.`
      : [...known].some(p => !now.names.has(p)) || all && known.size !== different ? `${h} lakes: the pictures do not match the search.` : ''; return !wrong; };
  const search = async (ks, until) => { const found = []; end = until; for (const k of ks) if (!done.has(k)) { if (wrong || !await compare(k)) break; found.push(k); } return found; }, counts = ks => list(ks.map(k => fmt(best[k].different)));
  const early = await search(all.filter(k => k < 13), Infinity);
  await say(wrong || `Complete search for 1 to ${early.length} lakes: nothing is smaller than the table says, and the numbers of smallest islands are ${counts(early)}. The table says the same.`, !wrong && early.length > 7);
  if (!wrong) { const more = await search(way, begin + 25000), ones = alone.filter(k => done.has(k));
    await say(wrong || `${more.length ? `The same search for ${list(more)} lakes finds ${counts(more)}. ` : ''}In the whole table, only ${list(alone)} lakes have a single smallest island. ${ones.length === alone.length ? 'All of these are searched now.' : `Searched here: ${list(ones)}.`}`, !wrong && ones.length > 0); }
  if (!wrong) { const more = await search(all.filter(k => best[k].n + 1 - 2 * k < 28), begin + 8000); if (wrong || more.length) await say(wrong || `In the rest of 8 seconds: for ${list(more)} lakes there ${more.length > 1 ? 'are' : 'is'} ${counts(more)}. The table says the same.`, !wrong); }
  // 4. The endless families: double the first island again and again. bound() is the count of sides from step 2, for any number of lakes.
  const least = k => best[k]?.n ?? bound(k), fine = (r, k, n) => { const f = test(r); return f.pieces.length === 1 && f.lakes.length === k && f.squares === n; }, chain = [kin[0][0][1]]; while (chain.length < 5) chain.push(twice(chain.at(-1)));
  const sizes = chain.map(r => { const f = test(r); return [f.lakes.length, f.squares]; }), [seed, ...doubles] = sizes;
  const kept = kin.every(f => f.every(([k, r], i) => fine(r, k, least(k)) && (!i || name(r) === name(twice(f[i - 1][1]))))) && kin[0].every(([k], i) => k === sizes[i][0]);
  const works = kept && chain.every((r, i) => fine(r, sizes[i][0], least(sizes[i][0])));
  await say(works ? `Doubled again and again, the island with ${seed[0]} lakes gives ${list(doubles.map(v => v[0]))} lakes, with ${list(doubles.map(v => v[1]))} squares. Each is one piece of land, and by the count of sides none can be smaller.` : 'The endless families in the data are not right: a picture or a size does not fit the doubling.', works);
  // 5. Every picture in the data, and the sums of the whole table, also for the numbers that take too long to search here.
  const tested = []; for (const k of all) { const { n, different, all, pictures } = best[k], good = pictures.filter(r => fine(r, k, n)); tested.push([k, pictures.length, new Set(good.map(name)).size, all && different !== pictures.length]); await rest(); }
  const sum = i => tested.reduce((a, t) => a + t[i], 0), odd = tested.filter(t => t[1] !== t[2] || t[3]).map(t => t[0]);
  await say(odd.length ? `The pictures for ${list(odd)} lakes are not right.` : `All ${fmt(sum(1))} pictures for the table, up to ${Math.max(...tested.filter(t => t[1]).map(t => t[0]))} lakes, are tested: one piece of land, the right numbers of squares and lakes, and no island twice.`, !odd.length && sum(2) > 0);
  // Land, lakes and sea add up to the box. An island in a box that is not square has 4 copies in it, in a square box 8, and fewer if it is its own mirror image or looks the same when turned (Burnside's rule).
  const off = all.filter(k => { const b = best[k].boxes, copies = b.reduce((a, [w, l, , c]) => a + (w === l ? c : 2 * c), 0), islands = b.reduce((a, [w, l, , c, lr, tb, half, slant, quarter]) => a + (w === l ? (c + lr + tb + half + 2 * slant + 2 * quarter) / 8 : (c + lr + tb + half) / 4), 0); return best[k].n < bound(k) || b.some(([w, l, sea]) => w * l !== best[k].n + k + sea) || copies !== best[k].fixed || islands !== best[k].different; });
  await say(off.length ? `The sums for ${list(off)} lakes are not right.` : `The table goes on to ${last} lakes. The bigger searches take too long for this page. Here only their sums are checked: land, lakes and sea add up to the box, and the counts with and without turned and mirrored copies fit each other.`, !off.length);
  await say('Not checked here: that the doubled island is the only smallest one every time, without end. That is a proof on paper.');
};
}
