// Four calling birds: gossip on the telephone. Every bird starts with one piece of news; a call shares everything the two birds know.
{
// Fewest lines that let n birds pass on all news in the fewest rounds, as known before (G. Fertin 2000, OEIS A317185). Newer numbers come from data.json.
const LINES = { 4: 4, 5: 5, 6: 6, 7: 7, 8: 12, 9: 9, 10: 13, 11: 11, 12: 18 };
// The only place that knows how data.json is laid out. lines[n]: fewest lines for n birds; plans[n]: the calls, round by round, that need no more lines than that;
// kinds[n]: how many really different networks need no more lines; every[n]: all of them, as plans; ways[n]: number of best ways with 2n - 4 calls (not in the data; up
// to 7 birds we count them right here). fresh: the sizes whose number is new. A new number is believed only if the data also counts all best networks, because that count
// comes from the finished and repeated search, or if it is marked as settled; every other number goes to "open": so many lines are enough, but nobody has settled whether fewer could do.
// near: the best try with one line less than the new number, its birds renamed in the order in which they stand in the ring; "bird" never hears the news of "misses".
const nearMiss = m => { if (!m) return null; const angle = m.xy.map(([x, y]) => (Math.atan2(x - .5, .5 - y) + 2 * Math.PI) % (2 * Math.PI)), place = angle.map(a => angle.filter(x => x < a).length); return { ...m, plan: m.schedule.map(r => r.map(c => c.map(b => place[b]))), bird: place[m.bird], misses: place[m.misses] }; };
const read = d => { const rows = (d?.table || []).filter(r => r.n > 3), by = f => Object.fromEntries(rows.map(r => [r.n, f(r)])), sure = r => r.status === 'known' || r.status === 'new' && (r.networks > 0 || r.settled);
  return { lines: { ...LINES, ...by(r => r.lines) }, plans: by(r => r.schedule), fresh: rows.filter(r => r.status === 'new' && sure(r)).map(r => r.n), open: rows.filter(r => !sure(r)).map(r => r.n), kinds: by(r => r.networks), ways: { ...d?.ways }, near: nearMiss(d?.near_miss13),
    every: d?.all13 ? { 13: d.all13.map(s => s.split('|').map(round => round.match(/../g).map(call => [...call].map(b => parseInt(b, 16))))) } : {} }; };

// Play a list of calls. know[b]: the news bird b has (bit i = the news of bird i). round[k]: the earliest round in which call k fits, when birds
// that are not busy may telephone at the same time.
const play = (n, calls) => { const know = Array.from({ length: n }, (_, i) => 1 << i), busy = Array(n).fill(0), round = [];
  for (const [a, b] of calls) { know[a] = know[b] = know[a] | know[b]; round.push(busy[a] = busy[b] = Math.max(busy[a], busy[b]) + 1); } return { know, round }; };
const lines = calls => { const seen = new Set(); return calls.filter(([a, b]) => { const k = Math.min(a, b) * 32 + Math.max(a, b); return !seen.has(k) && seen.add(k); }); }, bits = x => { let c = 0; for (; x; x &= x - 1) c++; return c; };
const and = list => list.length < 2 ? list.join() : `${list.slice(0, -1).join(', ')} and ${list[list.length - 1]}`;

// Fewest calls: 2n - 4 (Tijdeman 1971; Baker and Shostak 1972; Hajnal, Milner and Szemeredi 1972). Everybody else first tells one of four birds,
// those four call each other round a square, then the others are called back.
const fewest = n => { const hub = [0, 1, 2, 3].map(i => Math.floor(i * n / 4 + .5)), [a, b, c, d] = hub, far = (p, q) => Math.min((p - q + n) % n, (q - p + n) % n);
  const rest = [...Array(n).keys()].filter(q => !hub.includes(q)).map(q => [q, hub.reduce((x, y) => far(q, y) < far(q, x) ? y : x)]); return [...rest, [a, b], [c, d], [b, c], [d, a], ...rest]; };
const rounds = n => Math.ceil(Math.log2(n)) + n % 2; // fewest rounds when everybody may telephone at the same time (W. Knodel 1975)
// Networks with the fewest lines: a core of birds calls round after round; every other bird hangs on one line, tells its news first and is called back last.
// (Those are the shy birds.) In a round of a regular core every second bird calls the bird so many places further on; the best core of ten is not regular.
const RING = { 4: [1, 3], 6: [1, 5, 1], 8: [1, 3, 7], 12: [1, 3, 11, 3], 14: [1, 3, 7, 1], 16: [1, 3, 7, 15] }, TEN = 'hi cj ef ab dg|gh ij be cd|fh de ai bc|hi cj ef ab dg', CORE = { 5: 4, 7: 4, 9: 6, 11: 6, 13: 8, 15: 8, 17: 10 };
// 8 and 13 birds stand on the corners of a cube and call along its three directions; with 13, five of the corners (+) have a shy friend. The places are listed clockwise.
const CUBE = '011 110 111 111+ 101+ 101 100+ 100 001 000 000+ 010+ 010'.split(' '), cubic = n => n === 13 ? CUBE : n === 8 ? CUBE.filter(p => !p[3]) : null;
const onCube = place => { const at = p => place.indexOf(p), ways = [0, 1, 2].map(k => place.flatMap((p, i) => !p[3] && p[k] === '0' ? [[i, at(p.slice(0, k) + 1 + p.slice(k + 1))]] : [])), shy = place.flatMap((p, i) => p[3] ? [[i, at(p.slice(0, 3))]] : []); return shy.length ? [shy, ...ways, shy] : ways; };
const net = n => { if (cubic(n)) return onCube(cubic(n)); const k = CORE[n] || n, at = i => Math.floor(i % k * n / k), core = Array.from({ length: k }, (_, i) => at(i)), hang = Array.from({ length: n }, (_, q) => [q, q - 1]).filter(([q]) => !core.includes(q));
  const mid = k === 10 ? TEN.split('|').map(r => r.split(' ').map(c => [...c].map(x => at(x.charCodeAt() - 97)))) : RING[k].map(d => Array.from({ length: k / 2 }, (_, i) => [at(2 * i), at(2 * i + d)])); return hang.length ? [hang, ...mid, hang] : mid; };

const BODY = ['.BBWWWBBBB', '.BBBWWWBB.', '..BBBBBB..', '...O..O...'], QUIET = ['..BBBB....', '.BBBBBB...', 'YBKBBBB..B', '.BBBBBBBBB', ...BODY], CALLING = ['..BBBB....', 'YBBBBBB...', '.BKBBBB..B', 'YBBBBBBBBB', ...BODY];
const WREATH = Array.from({ length: 17 }, (_, y) => Array.from({ length: 17 }, (_, x) => { const d = Math.hypot(x - 8, y - 8); return d < 6.9 || d > 8.5 ? '.' : (x * 5 + y * 3 + x * y % 3) % 7 < 3 ? 'L' : 'G'; }).join(''));

Toys['04'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, canvas, loop, sound, reduced, fmt } = kit, T = Stitch.THREAD, known = read(data), LAST = Math.min(17, Math.max(...Object.keys(known.lines)));
  // name, body and wing; the news of a bird is a stitch in its colour, for the last four with a second thread in the colour of the wing
  const FLOCK = [['Red', C.red], ['Blue', C.blue], ['White', C.white, T.I], ['Orange', C.orange], ['Green', T.L], ['Pink', T.P], ['Navy', T.B], ['Brown', T.N], ['Gold', C.gold], ['Ice', T.I], ['Berry', T.R], ['Black', T.K], ['Cherry', T.D], ['Candy', C.white, C.red], ['Bee', C.gold, T.K], ['Holly', T.L, T.R], ['Star', T.B, C.gold]], NAME = FLOCK.map(f => f[0]);
  const LEAF = { green: { L: T.L, G: C.light }, white: { L: C.white, G: T.I }, gold: { L: C.gold, G: C.orange } }, memo = {}, art = (key, px, rows, swap) => memo[key + '/' + px] ||= Stitch.sprite(rows, px, swap), thread = colour => art(colour, 24, ['B'], { B: colour });
  const news = k => memo['news' + k] ||= (() => { const [, body, wing] = FLOCK[k], c = Stitch.sprite(['B'], 24, { B: body }), g = c.getContext('2d'); if (k > 12) { g.strokeStyle = wing; g.lineWidth = 8; g.lineCap = 'round'; g.beginPath(); g.moveTo(19, 5); g.lineTo(5, 19); g.stroke(); } return c; })();
  // goal 1: fewest lines, when calls happen in as few rounds as possible; goal 0: fewest calls, one after the other
  let n = 4, goal = 1, log = [], know, round, dull = false, pick = -1, was = -1, finger = null, key = -1, showing = false, shown = false, touched = false, noisy = false;
  let clock = 0, stop = null, seen, fly = [], buzz = [], hop = {}, pop = {}, snow = -9, web = {}, lit = new Set(), gap = null, form = 0, fold = 0, gone = false; const won = new Set(), timers = new Set();
  const later = (s, f) => { const id = setTimeout(() => { timers.delete(id); f(); }, s * 1000); timers.add(id); }, hush = () => { timers.forEach(clearTimeout); timers.clear(); };
  const all = () => 2 ** n - 1, ended = () => know.every(k => k === all()), few = () => goal ? known.lines[n] : 2 * n - 4, ease = t => t < 0 ? 0 : t > 1 ? 1 : t * t * (3 - 2 * t);

  /* ---------- the picture ---------- */
  // Birds in a ring, and round each bird a wreath with a place for every bird's news, in the same order as the ring. A wire bends a little towards the middle; bez: the way along it.
  const lay = () => { const w = board.w, H = board.h - 36, S = Math.min(w, H), s = .8 * Math.sin(Math.PI / n), r = Math.min(S * .17, (S / 2 - 3) * s / (1 + s)), q = n === 4 ? Math.SQRT2 : 1, c = r / 8.5, place = goal && cubic(n), f = place ? ease(fold) : 0, bend = (n === 4 ? .12 : .3) * (1 - f);
    const turn = i => (i - (n === 4 ? .5 : 0)) * 2 * Math.PI / n - Math.PI / 2, high = (H - 2 * r - 6) / (n % 2 ? 1 + Math.cos(Math.PI / n) : 2), mid = [w / 2, r + 3 + high], far = place && place[3][3] ? 2.7 * r : 0, X = w / 2 - r - 3 - far, Y = Math.min(H / 2 - r - 3, X * 1.3);
    const P = Array.from({ length: n }, (_, i) => { const x = mid[0] + (w / 2 - r - 3) * q * Math.cos(turn(i)), y = mid[1] + high * q * Math.sin(turn(i)); if (!f) return [x, y];
      const [a, b, back, shy] = place[i]; return [x + f * (w / 2 + X * ((a * 4 - 2 + back * 2 - 1) / 3) + (shy ? a * 2 - 1 : 0) * far - x), y + f * (H / 2 - Y * ((b * 4 - 2 + back * 2 - 1) / 3) - y)]; }); // the ring folds into a cube, seen from the front right
    const knee = (i, j) => mid.map((o, m) => (1 - bend) * (P[i][m] + P[j][m]) / 2 + bend * o), bez = (i, j, t) => knee(i, j).map((z, m) => (1 - t) ** 2 * P[i][m] + t * t * P[j][m] + 2 * t * (1 - t) * z);
    return { w, H, r, c, f, P, knee, bez, b: Math.min(3 * c, 2 * Math.PI * r * .88 / n * .86), spot: i => [r * .9 * Math.cos(turn(i)), r * .9 * Math.sin(turn(i))] }; };
  const near = ([x, y]) => { const { r, P } = lay(); let b = -1, best = Math.max(30, r * 1.25); P.forEach(([X, Y], i) => { const d = Math.hypot(X - x, Y - y); if (d < best) { best = d; b = i; } }); return b; };
  const draw = g => {
    const { w, H, r, c, f, P, b, knee, bez, spot } = lay(), dpr = Math.min(3, devicePixelRatio || 1), px = Math.max(2, Math.round(c * dpr)), used = {}, id = [n, w, H, dpr].join(), over = finger ? near(finger) : -1, guide = f ? lines(net(n).flat()) : []; g.lineCap = 'round'; g.imageSmoothingQuality = 'medium';
    const put = (img, x, y, s) => g.drawImage(img, x - s / 2, y - s / 2, s, s), hole = (x, y, s) => { g.fillStyle = C.deep; g.fillRect(x - s / 2, y - s / 2, s, s); };
    const trace = (g, i, j, off = 0, amp = 0) => { const [x, y] = P[i], [X, Y] = P[j], d = Math.hypot(X - x, Y - y), p = (y - Y) / d, q = (X - x) / d; if (!amp) { const [u, v] = knee(i, j); g.moveTo(x + p * off, y + q * off); g.quadraticCurveTo(u + p * off, v + q * off, X + p * off, Y + q * off); return; }
      for (let k = 0; k <= 20; k++) { const a = amp * Math.sin(Math.PI * k / 20 * 3), [u, v] = bez(i, j, k / 20); g[k ? 'lineTo' : 'moveTo'](u + p * a, v + q * a); } };
    const wire = (i, j, colour, width, off, amp) => { g.strokeStyle = colour; g.lineWidth = width; g.beginPath(); trace(g, i, j, off, amp); g.stroke(); };
    if (web.id !== id && !f) { const layer = el('canvas', { width: Math.round(w * dpr), height: Math.round(H * dpr) }), k = layer.getContext('2d'); k.scale(dpr, dpr); k.strokeStyle = 'rgba(255,250,245,.1)'; k.lineWidth = 1.5; k.beginPath(); for (let i = 0; i < n; i++) for (let j = 0; j < i; j++) trace(k, j, i); k.stroke(); web = { id, layer }; }
    if (web.id === id) { g.globalAlpha = 1 - f; g.drawImage(web.layer, 0, 0, w, H); g.globalAlpha = 1; } for (const [i, j] of guide) wire(i, j, `rgba(255,250,245,${.24 * f})`, 2);
    if (pick >= 0) for (let i = 0; i < n; i++) if (i !== pick && (!f || guide.some(l => l.includes(i) && l.includes(pick)))) wire(pick, i, 'rgba(255,250,245,.34)', f ? 4 : 2);
    for (const [i, j] of log) { const k = Math.min(i, j) * 32 + Math.max(i, j); used[k] = (used[k] || 0) + 1; }
    for (const k of Object.keys(used).map(Number)) for (let m = 0; m < used[k]; m++) wire(k >> 5, k & 31, lit.has(k) ? C.gold : 'rgba(255,250,245,.86)', lit.has(k) ? 3 : 2.5, (m - (used[k] - 1) / 2) * 5);
    for (const z of buzz) { const t = (clock - z.t) / 1.2; if (t < 1) wire(z.a, z.b, C.gold, 5.5 - 3 * t, 0, Math.sin(clock * 55) * r * .16 * (1 - t) ** 2); }
    if (reduced) log.forEach(([i, j], k) => { if (goal ? round[k] === Math.max(...round) : k === log.length - 1) wire(i, j, C.gold, 4); });
    if (finger && pick >= 0) { g.strokeStyle = C.white; g.lineWidth = 3; g.beginPath(); g.moveTo(...P[pick]); g.lineTo(...finger); g.stroke(); }
    P.forEach(([x, y], i) => {
      const up = (clock - (hop[i] ?? -9)) / .42, jump = up > 0 && up < 1, open = i === pick || jump, leaf = i === pick || i === over ? 'white' : seen[i] === all() ? 'gold' : 'green'; g.fillStyle = C.felt; g.beginPath(); g.arc(x, y, r, 0, 7); g.fill();
      g.drawImage(art(leaf, px, WREATH, LEAF[leaf]), x - r, y - r, 2 * r, 2 * r); if (i === key && document.activeElement === cv) { g.strokeStyle = C.white; g.lineWidth = 2; g.beginPath(); g.arc(x, y, r + 3, 0, 7); g.stroke(); }
      for (let k = 0; k < n; k++) { const [dx, dy] = spot(k), p = (clock - (pop[i * 32 + k] ?? -9)) / .3; if (seen[i] >> k & 1) put(news(k), x + dx, y + dy, b * (p < 1 ? 1 + .5 * Math.sin(Math.PI * p) : 1)); else hole(x + dx, y + dy, b * .74); }
      if (gap?.bird === i && !(seen[i] >> gap.misses & 1)) { const [dx, dy] = spot(gap.misses), q = b * 1.7; g.strokeStyle = C.white; g.lineWidth = 3; g.strokeRect(x + dx - q / 2, y + dy - q / 2, q, q); }
      g.save(); g.translate(x, y - (jump ? Math.sin(Math.PI * up) * r * .24 : 0)); if (x < w / 2 + 1) g.scale(-1, 1); g.drawImage(art((open ? 'c' : 'q') + i, px, open ? CALLING : QUIET, { B: FLOCK[i][1], W: FLOCK[i][2] || C.white, K: i === 11 ? C.white : T.K }), -5 * c, -4 * c, 10 * c, 8 * c); g.restore();
    });
    for (const f of fly) if (clock >= f.t) { const [x, y] = bez(f.from, f.to, ease((clock - f.t) / .62)), [dx, dy] = spot(f.i); put(news(f.i), x + dx, y + dy, b); }
    // the bill: a pair of stitches for every call (or every line); the empty places are the best possible number
    const items = goal ? lines(log) : log, size = few() ?? items.length, wide = Math.max(size, items.length), u = Math.min(34, w / wide), q = u * .42, y = H + 22;
    for (let k = 0; k < wide; k++) { const x = (w - wide * u) / 2 + k * u + u * .08 + q / 2; if (k === size) { g.fillStyle = C.gold; g.fillRect(x - q / 2 - u * .08 - 1.5, y - 11, 3, 22); } [0, 1].forEach(m => items[k] ? put(news(items[k][m]), x + m * q, y, q) : hole(x + m * q, y, q * .7)); }
    if (clock - snow < 3) for (let i = 0; i < 40; i++) { const t = clock - snow - i % 8 * .12, s = 5 + i % 3 * 2; put(thread(i % 3 ? C.white : C.gold), i * 61.8 % 100 / 100 * w + Math.sin(t * 3 + i) * 7, t * (H * (.42 + i % 5 * .05)) - 8, s); }
  };
  const board = canvas(w => Math.round(Math.min(w * .9, 500)) + 36, draw, 'Birds in a ring, joined by telephone lines. Each bird sits in a wreath that fills with stitches as it hears more news.'), cv = board.el;

  /* ---------- movement and sound ---------- */
  const rest = () => { stop?.(); stop = null; };
  const wake = () => { if (reduced) { seen = [...know]; fly = []; buzz = []; fold = form; board.redraw(); return; } stop ||= loop((t, dt) => { clock += dt;
    fly = fly.filter(f => { if (clock < f.t + .62) return true; const old = seen[f.to]; seen[f.to] |= 1 << f.i; pop[f.to * 32 + f.i] = clock; if (old !== all() && seen[f.to] === all()) hop[f.to] = clock; return false; });
    buzz = buzz.filter(z => clock < z.t + 1.2); fold = form ? Math.min(1, fold + dt) : Math.max(0, fold - dt); board.redraw(); if (fold === form && !fly.length && !buzz.length && clock - snow > 3 && Object.values(hop).every(t => clock > t + .5)) rest(); }); };
  // one note for each bird, a scale downwards: the first four sing "four calling birds"
  const chirp = (who, late = 0) => { const s = noisy && sound(); if (s) who.forEach((b, k) => s.pluck(698.5 * 2 ** (-[0, 2, 3, 5, 7, 8, 10, 12, 14, 15, 17, 19, 20, 22, 24, 26, 27][b] / 12), s.now + .02 + late * .025 + k * .08, .14 * .85 ** late, .5)); };
  const ring = (a, b, late) => { buzz.push({ a, b, t: clock }); hop[a] = hop[b] = clock; chirp([a, b], late); wake(); }, greet = b => { hop[b] = clock; chirp([b]); wake(); };
  const party = () => { const last = goal ? Math.max(...round) : log.length, beat = Math.min(.34, 2.6 / last); if (perfect() && !shown) later(.7, () => { snow = clock; wake(); }); log.forEach(([a, b], k) => later(1 + beat * (goal ? round[k] - 1 : k), () => { if (perfect()) lit.add(Math.min(a, b) * 32 + Math.max(a, b)); ring(a, b, goal ? round.slice(0, k).filter(r => r === round[k]).length : 0); })); };

  /* ---------- the game ---------- */
  // How many best ways are there? Counted in short slices while somebody plays, one size at a time.
  let counting = false; const count = async () => { const m = n; if (counting || goal || m > 7 || known.ways[m]) return; counting = true; const [w] = await ways(m, 2 * m - 4, () => gone ? new Promise(() => {}) : kit.wait(8), 6); known.ways[m] = w; counting = false; if (m === n && !showing && ended()) tell(); else count(); };
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), hint = el('p', { class: 'dim' }), B = t => el('b', {}, t), put = (...x) => say.replaceChildren(...x), some = (k, w) => `${k} ${w}${k === 1 ? '' : 's'}`;
  const perfect = () => ended() && (goal ? lines(log).length <= few() && Math.max(...round) === rounds(n) : log.length === few());
  const call = (a, b, late) => { const told = [[a, b, know[a] & ~know[b]], [b, a, know[b] & ~know[a]]]; dull = !told[0][2] && !told[1][2]; log.push([a, b]); ({ know, round } = play(n, log)); pick = -1;
    for (const [from, to, what] of told) { let k = 0; for (let i = 0; i < n; i++) if (what >> i & 1) fly.push({ i, from, to, t: clock + .04 * k++ }); } ring(a, b, late); };
  const tell = story => {       // buttons and status line; story: words of our own, or true to leave the words as they are
    const m = log.length, [a, b] = log[m - 1] || [], L = lines(log).length, R = Math.max(0, ...round), over = ended(), best = perfect(), next = best && !showing && !shown && n < LAST, isNew = known.fresh.includes(n);
    main.textContent = showing ? 'Stop' : next ? `Try ${n + 1} birds` : 'Show me'; main.className = next ? 'gold' : ''; undo.disabled = again.disabled = showing || !m; again.className = over && (shown || !best) && !showing ? 'gold' : 'alt'; if (best && !shown) won.add(goal + ':' + n); size.set(n - 4); film.hidden = !goal || !known.fresh.length || novel() === n && !close(); jump.textContent = novel() === n ? `${few() - 1} lines?` : `${novel()} birds`;
    hint.textContent = goal ? `Each place in a wreath is for one bird’s news. In a round, a bird can be in one call. A line can be used again.${known.fresh.length ? ` New: ${and(known.fresh)} birds.` : ''}` : 'Each place in a wreath is for one bird’s news. In a call, both tell each other all they know.' + (known.fresh.length ? ' For the new number, press “lines”.' : '');
    if (story) return story === true || put(...story); if (pick >= 0) return put(B(NAME[pick] + ' is calling.'), ' Tap the bird that should answer.');
    if (!m) return put(goal ? `${isNew ? 'This one is new.' : 'Tap two birds: they share all their news.'} Fill every wreath in ${rounds(n)} rounds${few() ? `, on ${isNew ? 'only ' : ''}${few()} lines` : ''}!` : `Tap two birds: a call shares all their news. Can you fill every wreath in ${few()} calls?`);
    const who = `${NAME[a]} and ${NAME[b]}`, result = dull ? ` ${who} had nothing new to tell.` : ` ${who} now know ${know[a] === all() ? 'everything' : `${bits(know[a])} of ${n}`}.`, w = known.ways[n];
    if (goal) return best ? put(B(shown ? `${L} lines, ${R} rounds, ${m} calls.` : `Perfect: ${L} lines, ${R} rounds!`), known.kinds[n] > 1 && !shown ? isNew ? ` One of ${fmt(known.kinds[n])} best networks, new this Christmas.` : ` You found one of ${fmt(known.kinds[n])} best networks.` : isNew ? ` ${few() - 1} lines are never enough: that is new.` : known.open.includes(n) ? ' Nobody knows a way with fewer lines.' : ' Nobody can do it on fewer lines.')
      : over ? put(B(`${L} lines, ${R} rounds, ${m} calls.`), R > rounds(n) ? ` It can be done in ${rounds(n)} rounds${few() ? `, on ${few()} lines` : ''}.` : few() ? ` Done! But ${few()} lines are enough.` : ' Everyone knows everything!')
      : put(B(`${some(m, 'call')} on ${some(L, 'line')}, round ${R}.`), R > rounds(n) ? ` ${rounds(n)} rounds are enough. Undo, or go on.` : result);
    if (best) return put(B(shown ? `${m} calls, on ${L} lines.` : `Perfect: ${m} calls!`), ' Nobody can do it in fewer.', shown ? ' Now you!' : w ? ` One of ${fmt(w)} best ways.` : '');
    put(...(over ? [B(`${m} calls.`), ` Done! But ${few()} are enough. Can you see how?`] : [B(some(m, 'call') + '.'), m < few() ? `${result} Best possible: ${few()} calls.` : ` ${few()} are enough. Undo, or go on.`]));
  };
  const clean = () => { hush(); showing = shown = dull = false; ({ know, round } = play(n, log)); seen = [...know]; fly = []; buzz = []; snow = -9; lit = new Set(); gap = null; pick = -1; finger = null; };
  const fresh = stay => { log = []; clean(); if (!stay) form = 0; for (let i = 0; i < n; i++) hop[i] = clock + i * .05; tell(); wake(); count(); };
  const show = miss => { form = goal && cubic(n) && !miss ? 1 : 0; fresh(true); showing = shown = touched = true;
    const mine = net(n), steps = miss ? known.near.plan : !goal ? fewest(n).map(c => [c]) : known.plans[n] && lines(mine.flat()).length > few() ? known.plans[n] : mine, S = steps.length, shy = goal && steps === mine && CORE[n] ? n - CORE[n] : 0, one = shy === 1; let k = 0;
    const story = calls => { const L = ` ${lines(log).length} lines so far.`; // what happens in round k or in call k
      if (goal && shy && k === 1) return ` ${one ? '1 shy bird tells' : `${shy} shy birds each tell`} a friend.`; if (goal && shy && k === S) return ` Now the shy ${one ? 'bird hears' : 'birds hear'} everything.`;
      if (goal) return form ? ` The cube calls ${['left and right', 'up and down', 'front to back'][k - (shy ? 2 : 1)]}.${L}` : shy ? ` The other ${n - shy} call each other.${L}` : ` ${calls} calls at the same time.${L}`;
      if (n === 4) return k < 3 ? ' First two pairs swap their news.' : ' Then across: each hears the other two.';
      return k <= n - 4 ? ' First the others tell their news to four birds.' : k < n ? ' The four call each other round a square.' : k === n ? ' Now these four know everything!' : ' Then the others are called back.'; };
    const end = () => { showing = false; if (!miss) { tell(); party(); return; } gap = known.near; const full = know.reduce((sum, k) => sum + bits(k), 0); tell([B(`${full} of ${n * n} places.`), ` ${NAME[gap.bird]} never hears ${NAME[gap.misses]}’s news. No plan does better.`]); wake(); }, step = () => { const now = steps[k++]; now.forEach((c, i) => call(...c, i)); if (k === S && !shy) return end();
      tell([B(`${goal ? 'Round' : 'Call'} ${k} of ${S}.`), story(now.length)]); later(goal ? 1.9 : n > 6 && (k < n - 4 || k > n) ? .7 : 1.3, k < S ? step : end); };
    tell([B('Watch.'), miss ? ` The best try with only ${few() - 1} lines.` : form ? ` ${n - shy} birds stand on a cube${shy ? `, and ${shy} of them have a shy friend` : ''}.` : ` ${n} birds, ${some(S, goal ? 'round' : 'call')}.`]); later(form ? 2 : .8, step); };
  const press = b => { if (pick < 0) { pick = b; greet(b); } else if (pick === b) pick = -1; else { call(pick, b); if (ended()) party(); } tell(); board.redraw(); };

  /* ---------- hands and buttons ---------- */
  // Tap one bird and then another, or drag from one to the other. An upward or downward swipe still scrolls the page.
  const on = (type, f) => cv.addEventListener(type, f), drop = to => { finger = null; pick = to; tell(); board.redraw(); }; cv.style.touchAction = 'pan-y pinch-zoom'; cv.tabIndex = 0;
  on('pointerdown', e => { const b = e.isPrimary && !e.button ? near(board.at(e)) : -1; if (b < 0) return; if (showing || ended()) { greet(b); return; } touched = true; hush(); was = pick; if (pick < 0) pick = b; finger = board.at(e); cv.setPointerCapture(e.pointerId); tell(); board.redraw(); });
  on('pointermove', e => { if (finger && e.isPrimary) { finger = board.at(e); board.redraw(); } });
  on('pointerup', e => { if (!finger || !e.isPrimary) return; const b = near(board.at(e)); finger = null; if (b >= 0 && b !== pick) press(b); else if (b < 0) drop(was); else if (was === b) drop(-1); else { greet(b); board.redraw(); } });
  on('pointercancel', () => finger && drop(was)); on('blur', () => board.redraw());
  on('keydown', e => { const d = { ArrowRight: 1, ArrowDown: 1, ArrowLeft: -1, ArrowUp: -1 }[e.key]; if (d) key = (key + d + n) % n; else if ((e.key === 'Enter' || e.key === ' ') && key >= 0 && key < n && !showing && !ended()) { touched = true; hush(); press(key); } else return; e.preventDefault(); board.redraw(); });

  const main = button('Show me', () => { if (showing) fresh(true); else if (main.className === 'gold') { n++; fresh(); } else show(); });
  const undo = button('Undo', () => { touched = true; log.pop(); clean(); tell(); board.redraw(); }, 'alt'), again = button('Start again', () => { touched = true; fresh(true); }, 'alt');
  const tune = button('Sound', () => { noisy = !noisy; tune.setAttribute('aria-pressed', noisy); if (noisy) sound(); if (noisy && !showing) { touched = true; hush(); greet(0); [1, 2, 3].forEach(b => later(b * .3, () => greet(b))); } }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  const size = stepper('Birds', Array.from({ length: LAST - 3 }, (_, i) => i + 4), 0, v => { n = v; touched = true; fold = 0; fresh(); }, v => v + (won.has(goal + ':' + v) ? ' ★' : '')); size.append(tune);
  const aim = choice(['lines', 'calls'], 0, i => { goal = 1 - i; touched = true; fold = 0; fresh(); }); aim.prepend(el('span', {}, 'Fewest'));
  const novel = () => known.fresh[(known.fresh.indexOf(n) + 1) % known.fresh.length], close = () => known.near?.plan.flat(2).every(b => b < n) && known.near.lines === few() - 1, jump = button('', () => { if (novel() === n) return show(true); n = novel(); fold = form = 0; show(); }), film = btns(el('span', {}, 'Watch'), jump); // straight to the new number, and there: would one line less do?
  root.append(say, cv, btns(main, undo, again), size, aim, film, hint); fresh();
  // once the picture is in view, Red calls Blue to show how it works; after that a bird hops now and then until somebody plays
  const idle = () => later(2.6, () => { greet(Math.random() * n | 0); idle(); }), eye = new IntersectionObserver(([e]) => { if (e.intersectionRatio > .55 && !touched && !log.length) { eye.disconnect(); later(1.4, () => { call(0, 1); tell(true); idle(); }); } }, { threshold: .6 }); eye.observe(cv);
  return () => { gone = true; hush(); rest(); eye.disconnect(); board.stop(); };
};

// In how many ways can k calls (or fewer), one after the other, make everybody know everything, if no call is wasted on two birds who know the same? Walks through
// all situations after 1, 2, 3 ... calls and counts the ways into each. Birds that have not called yet are all alike, so the first of them stands for all. Two safe
// short cuts: one call completes at most two birds, and brings one piece of news to at most one bird who did not have it. Rests after every slice of so many milliseconds.
const ways = async (n, k, wait, slice = 40) => { const full = 2 ** n - 1, hopeless = (know, left) => { let open = 0; for (let i = 0; i < n; i++) { let miss = 0; for (let b = 0; b < n; b++) miss += 1 - (know[b] >> i & 1); if (miss > left) return true; if (know[i] !== full) open++; } return open > 2 * left; };
  let now = new Map([[String.fromCharCode(...play(n, []).know), 1]]), finished = 0, tried = 0, t = performance.now();
  for (let left = k - 1; left >= 0; left--) { const next = new Map();
    for (const [key, count] of now) { const know = [...key].map(c => c.charCodeAt()); let used = n; while (used && know[used - 1] === 1 << used - 1) used--; // birds 0 to used - 1 have called before
      for (let b = 1; b < Math.min(n, used + 2); b++) for (let a = b > used ? used : 0; a < b; a++) { const x = know[a], y = know[b]; if (x === y) continue; tried++; know[a] = know[b] = x | y;
        const more = count * (b < used ? 1 : b === used ? n - used : (n - used) * (n - used - 1) / 2);
        if (know.every(x => x === full)) finished += more; else if (!hopeless(know, left)) { const s = String.fromCharCode(...know); next.set(s, (next.get(s) || 0) + more); } know[a] = x; know[b] = y; }
      if (performance.now() - t > slice) { await wait(0); t = performance.now(); } }
    now = next; }
  return [finished, tried]; };
// Every network with one line less than birds in which nobody is cut off. It has no ring, so it grows bird by bird; of each shape one is kept.
const shape = (n, list) => { const near = Array.from({ length: n }, () => []); for (const [a, b] of list) { near[a].push(b); near[b].push(a); } const name = (v, from) => `(${near[v].filter(x => x !== from).map(x => name(x, v)).sort().join('')})`; return near.map((_, v) => name(v)).sort()[0]; };
const trees = async (n, breathe) => { let now = [[]]; for (let k = 1; k < n; k++) { const next = new Map(); for (const t of now) { for (let v = 0; v < k; v++) { const list = [...t, [v, k]]; next.set(shape(k + 1, list), list); } await breathe(); } now = [...next.values()]; } return now; };
// A portrait of a network: mark one bird, then again and again describe every bird by its friends; do this for every bird. Different portraits prove different shapes.
const portrait = (n, list, words) => { const near = Array.from({ length: n }, () => []), word = x => { if (!words.has(x)) words.set(x, words.size); return words.get(x); }; for (const [a, b] of list) { near[a].push(b); near[b].push(a); }
  return near.map((_, mark) => { let c = near.map((_, v) => v === mark ? 1 : 0); for (let r = 0; r < 3; r++) c = near.map((x, v) => word(c[v] + ':' + x.map(u => c[u]).sort((a, b) => a - b))); return c.sort((a, b) => a - b).join(); }).sort().join('|'); };
// Can this network bring all news to everybody in so many rounds? Tries every choice of calls in every round, except those with room for one more call,
// because an extra call never hurts. (A round can at most double the number of birds who know something.)
const passes = (n, list, left) => { const full = 2 ** n - 1, hope = (know, left) => know.every((_, i) => know.filter(x => x >> i & 1).length << left >= n), free = (busy, [a, b]) => !(busy >> a & 1 || busy >> b & 1);
  const go = (know, left, e, busy, next) => { if (e === list.length) return !list.some(c => free(busy, c)) && (left === 1 ? next.every(x => x === full) : hope(next, left - 1) && go(next, left - 1, 0, 0, next)); const [a, b] = list[e];
    if (free(busy, list[e])) { const m = [...next]; m[a] = m[b] = know[a] | know[b]; if (go(know, left, e + 1, busy | 1 << a | 1 << b, m)) return true; } return go(know, left, e + 1, busy, next); };
  const start = play(n, []).know; return go(start, left, 0, 0, start); };
/* ---------- the new fact, from scratch: 13 birds, 16 lines ---------- */
// plan: whom one bird calls in each round (0: nobody; 1, 2, 3 ...: friends; -1 and -2: birds whose only line leads here). How many birds can hear the news of this bird
// (who = 0) or of the one-line bird "who"? A first call reaches at most the birds that a doubling allows in the rounds left. Calling the same friend again
// loses as many as could be reached from that round, because the friend could have told somebody new. Read backwards, it limits how much a bird can hear.
const heard = (plan, who) => { const met = new Set(); let on = !who, sum = on ? 1 : 2; plan.forEach((x, r) => { if (x === who) on = true; else if (on && x) { const w = 2 ** (plan.length - 1 - r); sum += x < 0 ? +!met.has(x) : met.has(x) ? -w : w; met.add(x); } }); return on ? sum : 1; };
const fits = (plan, who, n) => heard(plan, who) >= n && heard([...plan].reverse(), who) >= n, plans = (whom, R) => R ? plans(whom, R - 1).flatMap(p => whom.map(x => [...p, x])) : [[]];
const need = n => { let d = 0; while (!plans([...Array(d + 1).keys()], rounds(n)).some(p => fits(p, 0, n))) d++; return d; }; // so many lines every bird needs at least
// All knots with so many rings: networks in which every bird has three lines or more (loops and double lines allowed). Start with one bird and its loops, then pull one bird after
// another apart into two. Each shape is kept once, with all renamings of its birds that change nothing.
const perms = k => k ? perms(k - 1).flatMap(p => [...Array(k)].map((_, i) => [...p.slice(0, i), k - 1, ...p.slice(i)])) : [[]];
const knots = rings => { const all = []; let now = [Array(rings).fill([0, 0])];
  for (let k = 1; now.length; k++) { const P = perms(k), base = k < 6 ? 6 : 4, value = (E, p) => { let v = 0; for (const [a, b] of E) v += base ** (p[a] < p[b] ? p[a] * k + p[b] - p[a] * (p[a] + 1) / 2 : p[b] * k + p[a] - p[b] * (p[b] + 1) / 2); return v; }, seen = new Set(), next = [];
    for (const E of now) { const v = P.map(p => value(E, p)), least = Math.min(...v); if (seen.has(least)) continue; seen.add(least); all.push([k, E.map(([a, b]) => a < b ? [a, b] : [b, a]).sort((x, y) => x[0] - y[0] || x[1] - y[1]), P.filter((_, i) => v[i] === v[P.findIndex(p => p.every((x, j) => x === j))])]);
      for (let bird = 0; bird < k; bird++) { const ends = E.flatMap((l, i) => [0, 1].filter(e => l[e] === bird).map(e => [i, e])); for (let part = 0; part < 1 << ends.length; part += 2) if (bits(part) > 1 && ends.length - bits(part) > 1) { const F = E.map(l => [...l]); ends.forEach(([i, e], j) => { if (part >> j & 1) F[i][e] = k; }); next.push([...F, [bird, k]]); } } }
    now = next; } return all; };
// All networks of n birds that may work: choose a knot, give some of its birds one shy friend each, and thread the other birds on the lines of the knot like beads. Mirror images are left out.
function* networks(n, rings) { for (const [k, E, same] of knots(rings)) { const len = Array(E.length).fill(0), first = (a, b) => E.findIndex(l => l[0] === Math.min(a, b) && l[1] === Math.max(a, b)), moves = same.map(p => [p, E.map(([a, b], i) => first(p[a], p[b]) + i - first(a, b))]);
  const fill = function* (e, left, shy) { if (e === E.length) { if (left || moves.some(([p, q]) => { let d = 0; for (let i = 0; i < k && !d; i++) d = (shy >> p[i] & 1) - (shy >> i & 1); for (let i = 0; i < E.length && !d; i++) d = len[q[i]] - len[i]; return d < 0; })) return;
      const list = []; let q = k; E.forEach(([a, b], i) => { for (let j = 0; j < len[i]; j++) { list.push([a, q]); a = q++; } list.push([a, b]); }); for (let v = 0; v < k; v++) if (shy >> v & 1) list.push([v, q++]); yield list; return; }
    const [a, b] = E[e], twin = e && E[e - 1][0] === a && E[e - 1][1] === b, most = twin ? Math.min(left, len[e - 1]) : left; for (let x = a === b ? 2 : twin && !len[e - 1] ? 1 : 0; x <= most; x++) { len[e] = x; yield* fill(e + 1, left - x, shy); } };
  for (let shy = 0; shy < 1 << k; shy++) if (n - k - bits(shy) >= 0) yield* fill(0, n - k - bits(shy), shy); } }
// Can a network of n birds bring all news to everybody in R rounds (4 or 5)? Sets of birds are numbers, one bit for each bird. Three questions, from quick to thorough:
const able = (n, R = rounds(n)) => { const all = 2 ** n - 1, line = new Int32Array(n), size = Uint8Array.from({ length: all + 1 }, (_, x) => bits(x)), far = new Int8Array(256 * n), known = new Int32Array(R * 2 ** n), top = x => 31 - Math.clz32(x); let id = 0;
  // a) at most so many birds hear from w in k rounds, if w heard it from somebody (from) or is the first (then: spread to its friends in the best order)
  const side = (w, from, k) => far[w << 8 | from << 4 | k] ||= 1 + best(w, line[w] & ~(1 << from), k);
  const best = (w, to, k) => { if (!to || !k) return 0; const x = top(to), rest = to ^ 1 << x; if (!rest) return side(x, w, k - 1); if (k === 1) return 1; const y = top(rest); if (rest === 1 << y) return Math.max(side(x, w, k - 1) + side(y, w, k - 2), side(y, w, k - 1) + side(x, w, k - 2));
    let m = 0; for (let c = to; c; c &= c - 1) { const z = top(c & -c); m = Math.max(m, side(z, w, k - 1) + best(w, to ^ 1 << z, k - 1)); } return m; };
  // b) exactly: can news that the birds in S know reach everybody in k more rounds? Everybody in S tells somebody new, in every possible way
  const reach = (S, k) => { if (S === all) return true; if (size[S] << k < n) return false; const key = (k - 1) * 2 ** n + S; if (known[key] >> 1 !== id) known[key] = id << 1 | tell(S, S, 0, k); return (known[key] & 1) === 1; };
  const tell = (left, S, fresh, k) => { while (left) { const w = top(left); left ^= 1 << w; let to = line[w] & ~S & ~fresh; if (to) { for (; to; to &= to - 1) if (tell(left, S, fresh | to & -to, k)) return true; return false; } } return fresh !== 0 && reach(S | fresh, k - 1); };
  // is there a round in which every bird outside "quiet" has a call of the allowed kind?
  const round = (quiet, may) => { const go = busy => { const left = all & ~busy & ~quiet; if (!left) return true; const v = top(left); for (let c = line[v] & ~busy; c; c &= c - 1) { const w = top(c & -c); if (may(v, w) && go(busy | 1 << v | 1 << w)) return true; } return false; }; return go(0); };
  return list => { id++; far.fill(0); line.fill(0); for (const [a, b] of list) { line[a] |= 1 << b; line[b] |= 1 << a; }
    let quiet = 0, still = 0; for (let v = 0; v < n; v++) if (1 + best(v, line[v], R - 1) >= n) quiet |= 1 << v; const may = (v, w) => side(v, w, R - 1) + side(w, v, R - 1) >= n; if (!round(quiet, may)) return false;
    for (let v = 0; v < n; v++) if (quiet >> v & 1 && reach(1 << v, R - 1)) still |= 1 << v; const good = (v, w) => may(v, w) && reach(1 << v | 1 << w, R - 1); if (!round(still, good)) return false;
    // c) every timetable. M: all full rounds, to which no call can be added. ends: who knows the news of each pair (or silent bird) of round 1 after round 2, for all choices of these rounds.
    // Backwards in time the same lists say from whom each pair of the last round can hear in the last two rounds. So a plan works if every group of the one kind meets every group of the other, with 5 rounds after one more round in the middle.
    const M = [], mate = Array.from({ length: n }, (_, i) => i), full = (busy, idle) => { const left = all & ~busy & ~idle; if (!left) { M.push([...mate]); return; } const v = top(left);
      for (let c = line[v] & left; c; c &= c - 1) { const w = top(c & -c); mate[v] = w; mate[w] = v; full(busy | 1 << v | 1 << w, idle); mate[v] = v; mate[w] = w; } if (!(line[v] & idle)) full(busy, idle | 1 << v); }; full(0, 0);
    const after = (groups, m, k) => { const out = []; for (const g of groups) { let t = g; for (let S = g; S; S &= S - 1) t |= 1 << m[top(S & -S)]; if (!reach(t, k)) return null; out.push(t); } return out; };
    const ends = M.filter(m => m.every((w, v) => w === v ? still >> v & 1 : w < v || good(v, w))).flatMap(m => { const pairs = m.flatMap((w, v) => w < v ? [] : [1 << v | 1 << w]); return M.map(x => after(pairs, x, R - 2)).filter(x => x); });
    return ends.some(E => (R > 4 ? M.map(m => after(E, m, R - 3)) : [E]).some(G => G && ends.some(F => F.every(f => G.every(g => f & g))))); }; };

Checks['04'] = async (data, say, { fmt, wait }) => {
  const known = read(data), sizes = Object.keys(known.lines).map(Number), top = Math.max(...sizes), done = (n, calls) => play(n, calls).know.every(k => k === 2 ** n - 1);
  let last = performance.now(); const breathe = async () => { if (performance.now() - last > 30) { await wait(0); last = performance.now(); } }; // a short pause after every 30 ms of work
  // a plan is fine if nobody is in two calls at once, it needs no more rounds than necessary and everyone knows everything; test returns the number of lines, or 0 if it is not fine
  const test = (n, plan) => plan.every(c => new Set(c.flat()).size === 2 * c.length && c.flat().every(b => b >= 0 && b < n)) && plan.length === rounds(n) && done(n, plan.flat()) ? lines(plan.flat()).length : 0;
  const used = Object.fromEntries(sizes.map(n => [n, test(n, known.plans[n] || net(n))])), best13 = known.every[13] || [], N = 13, m = 16; let ok;

  const played = sizes.every(n => used[n] === known.lines[n] && test(n, net(n)) === used[n] && used[n] === (LINES[n] || used[n]));
  await say(`${used[N]} lines are enough for 13 birds. The cube with five shy birds was played call by call: nobody is in two calls at once, and after ${rounds(N)} rounds all 13 know everything.`, used[N] === m + 1 && played);
  await say(`Fewer rounds cannot work. In a round the number of birds who know a piece of news can at most double, and in an odd flock one bird has to sit out the first round.`, sizes.every(n => 2 ** (rounds(n) - 1 - n % 2) < n));

  await say('Now the new part: could 16 lines be enough for 13 birds? This takes a few seconds.');
  const all = plans([0, -1, -2, 1, 2, 3], rounds(N)), good = all.filter(p => fits(p, -1, N)); await breathe(); // -1 and -2: one-line birds with this friend; 1, 2, 3: other friends
  const own = !good.some(p => fits(p, -2, N)), more = Math.min(...good.filter(p => !p.includes(-2)).map(p => new Set(p.filter(x => x > 0)).size));
  await say(`First a shortcut. A bird with only one line needs a friend with at least ${more} other lines, and two such birds cannot share a friend. If not, some news comes too late. All ${fmt(all.length)} ways in which the friend can plan its calls were tried.`, own && more === 3);
  const works = able(N); let tried = 0, found = 0; for (const list of networks(N, m - N + 1)) { tried++; if (list.length !== m || works(list)) found++; await breathe(); }
  await say(`That leaves ${fmt(tried)} really different networks with 16 lines. Each was built here, and ${found ? `${fmt(found)} of them work!` : `no plan of calls works in any of them. So 13 birds need ${m + 1} lines${known.lines[N] === m + 1 ? '' : `, but the list says ${known.lines[N]}`}.`}`, own && more === 3 && tried > 0 && !found && known.lines[N] === m + 1);
  if (known.near) { const { plan, bird, misses } = known.near, { know } = play(N, plan.flat()), full = know.reduce((sum, k) => sum + bits(k), 0), used16 = lines(plan.flat()).length, once = plan.every(c => new Set(c.flat()).size === 2 * c.length);
    await say(`But it is close. In the best try with ${used16} lines, ${full} of the ${N * N} places in the wreaths are full after ${plan.length} rounds. One bird misses the news of one other bird.`, once && used16 === m && plan.length === rounds(N) && full === N * N - 1 && !(know[bird] >> misses & 1)); }
  const shapes = new Set(), words = new Map(); let yes = 0; ok = best13.length > 0 && best13.length === known.kinds[N]; for (const plan of best13) { const list = lines(plan.flat()); ok &&= test(N, plan) === m + 1; yes += works(list); shapes.add(portrait(N, list, words)); await breathe(); }
  await say(`Is this test too strict? ${yes === best13.length ? 'No: all' : `Only ${fmt(yes)} of the`} ${fmt(best13.length)} best networks with 17 lines pass it. Their calls were played as well, and ${shapes.size === best13.length ? 'no two have' : 'some have'} the same shape.`, ok && yes === best13.length && shapes.size === yes);

  let tested = 0; ok = true; const trees13 = [4, 5, 6, 7, 9, 11], sums = [8, 12, 14, 16]; for (const n of trees13) for (const list of await trees(n, breathe)) { tested++; ok &&= list.length === known.lines[n] - 1 && !passes(n, list, rounds(n)); await breathe(); }
  let ten = 0; const works10 = able(10); ok &&= !plans([0, -1, 1, 2, 3], rounds(10)).some(p => fits(p, -1, 10)); for (const list of networks(10, 3)) { ten++; ok &&= list.length === known.lines[10] - 1 && !works10(list); await breathe(); }
  await say(`The older numbers hold too. The plans shown above were played for all flocks from 4 to ${top} birds. For ${and([...trees13, 10].sort((a, b) => a - b))} birds, one line less is never enough: all ${fmt(tested + ten)} networks that have a chance were tried.`, ok && played);
  await say(`For ${and(sums)} birds a count is enough. In ${rounds(8)} rounds a bird with 2 lines reaches at most 6 others, so each of 8 birds needs 3 lines. A line serves two birds, so that makes 12 lines.`, sums.every(n => known.lines[n] === n * need(n) / 2));
  const few = [4, 5, 6, 7, 8, 9]; ok = sizes.every(n => fewest(n).length === 2 * n - 4 && done(n, fewest(n))); for (const n of few) { const [w, tried] = await ways(n, 2 * n - 5, wait); ok &&= w === 0 && tried > 0; }
  await say(`The other game, fewest calls: twice the number of birds, minus 4, is enough for 4 to ${top} birds. For 4 to 9 birds, one call less was tried in every order and never works.`, ok);
  const old = sizes.filter(n => ![...trees13, 10, ...sums, ...known.fresh, ...known.open].includes(n));
  await say(`Not checked here: that the list of ${fmt(best13.length)} is complete, and the older number for ${and(old)} birds.${known.open.map(n => ` For ${n} birds ${known.lines[n]} lines are enough. Whether fewer could do is not settled yet.`).join('')}${data.search17 ? ` For 17 birds a larger computer went through all ${fmt(data.search17.networks)} networks with 19 lines. None works.` : ''}`);
};
}
