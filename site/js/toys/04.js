// Four calling birds: gossip on the telephone. Every bird starts with one piece of news; a call shares everything the two birds know.
{
// The only place that knows how data.json is laid out.
const read = d => ({ ways: d?.ways || {}, lines: d?.lines || {}, nets: d?.nets || {} });
// Play a list of calls. know[b]: the news bird b has (bit i = the news of bird i). round[k]: the earliest round in which call k fits, when birds
// that are not busy may telephone at the same time.
const play = (n, calls) => { const know = Array.from({ length: n }, (_, i) => 1 << i), busy = Array(n).fill(0), round = [];
  for (const [a, b] of calls) { know[a] = know[b] = know[a] | know[b]; round.push(busy[a] = busy[b] = Math.max(busy[a], busy[b]) + 1); } return { know, round }; };
const lines = calls => { const seen = new Set(); return calls.filter(([a, b]) => { const k = Math.min(a, b) * 32 + Math.max(a, b); return !seen.has(k) && seen.add(k); }); }, bits = x => { let c = 0; for (; x; x &= x - 1) c++; return c; };

// Fewest calls: 2n - 4 (Tijdeman 1971; Baker and Shostak 1972; Hajnal, Milner and Szemeredi 1972). Everybody else first tells one of four birds,
// those four call each other round a square, then the others are called back.
const fewest = n => { const hub = [0, 1, 2, 3].map(i => Math.floor(i * n / 4 + .5)), [a, b, c, d] = hub, far = (p, q) => Math.min((p - q + n) % n, (q - p + n) % n);
  const rest = [...Array(n).keys()].filter(q => !hub.includes(q)).map(q => [q, hub.reduce((x, y) => far(q, y) < far(q, x) ? y : x)]); return [...rest, [a, b], [c, d], [b, c], [d, a], ...rest.map(([p, q]) => [q, p])]; };
// Fewest rounds, when everybody may telephone at the same time (Knodel 1975), and the fewest lines that allow it (Fertin 2000, OEIS A317185).
const rounds = n => Math.ceil(Math.log2(n)) + n % 2, LINES = { 4: 4, 5: 5, 6: 6, 7: 7, 8: 12, 9: 9, 10: 13, 11: 11, 12: 18 };
// Networks that reach it: a core of birds calls round after round, every other bird hangs on one line, tells its news first and is called back last.
// In a round of a regular core every second bird calls the bird so many places further on; the best core of ten is not regular.
const RING = { 4: [1, 3], 6: [1, 5, 1], 8: [1, 3, 7], 12: [1, 3, 11, 3], 14: [1, 3, 7, 1], 16: [1, 3, 7, 15] }, TEN = 'hi cj ef ab dg|gh ij be cd|fh de ai bc|hi cj ef ab dg', CORE = { 5: 4, 7: 4, 9: 6, 11: 6, 13: 8, 15: 8, 17: 10 };
const net = n => { const k = CORE[n] || n, at = i => Math.floor(i % k * n / k), core = Array.from({ length: k }, (_, i) => at(i)), hang = Array.from({ length: n }, (_, q) => [q, q - 1]).filter(([q]) => !core.includes(q));
  const mid = k === 10 ? TEN.split('|').map(r => r.split(' ').map(c => [...c].map(x => at(x.charCodeAt() - 97)))) : RING[k].map(d => Array.from({ length: k / 2 }, (_, i) => [at(2 * i), at(2 * i + d)])); return hang.length ? [hang, ...mid, hang] : mid; };

const BODY = ['.BBWWWBBBB', '.BBBWWWBB.', '..BBBBBB..', '...O..O...'], QUIET = ['..BBBB....', '.BBBBBB...', 'YBKBBBB..B', '.BBBBBBBBB', ...BODY], CALLING = ['..BBBB....', 'YBBBBBB...', '.BKBBBB..B', 'YBBBBBBBBB', ...BODY];
const WREATH = Array.from({ length: 17 }, (_, y) => Array.from({ length: 17 }, (_, x) => { const d = Math.hypot(x - 8, y - 8); return d < 6.9 || d > 8.5 ? '.' : (x * 5 + y * 3 + (x * y) % 3) % 7 < 3 ? 'L' : 'G'; }).join(''));

Toys['04'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, canvas, loop, sound, reduced } = kit, T = Stitch.THREAD, known = read(data), LAST = 13;
  const COLOUR = [C.red, C.blue, C.white, C.orange, T.L, T.P, T.B, T.N, C.gold, T.I, T.R, T.K, T.D], NAME = ['Red', 'Blue', 'White', 'Orange', 'Green', 'Pink', 'Navy', 'Brown', 'Gold', 'Ice', 'Berry', 'Black', 'Cherry'];
  const LEAF = { green: { L: T.L, G: C.light }, white: { L: C.white, G: T.I }, gold: { L: C.gold, G: C.orange } }, memo = {}, art = (key, px, rows, swap) => memo[key + px] ||= Stitch.sprite(rows, px, swap);
  let n = 4, goal = 0, log = [], know, round, seen, dull = false, pick = -1, was = -1, finger = null, key = -1, showing = false, shown = false, touched = false, noisy = false;
  let clock = 0, stop = null, fly = [], buzz = [], hop = {}, pop = {}; const timers = new Set();
  const later = (s, f) => { const id = setTimeout(() => { timers.delete(id); f(); }, s * 1000); timers.add(id); }, hush = () => { timers.forEach(clearTimeout); timers.clear(); };
  const all = () => 2 ** n - 1, ended = () => know.every(k => k === all()), few = () => goal ? LINES[n] || known.lines[n] : 2 * n - 4;
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), hint = el('p', { class: 'dim' }), ease = t => t < 0 ? 0 : t > 1 ? 1 : t * t * (3 - 2 * t);

  // Where everything is: birds in a ring, and round each bird a wreath with a place for every bird's news, in the same order as the ring.
  const lay = () => { const w = board.w, H = board.h - 36, S = Math.min(w, H), s = .8 * Math.sin(Math.PI / n), r = Math.min(S * .17, (S / 2 - 3) * s / (1 + s)), q = n === 4 ? Math.SQRT2 : 1, c = r / 8.5;
    const turn = i => (i - (n === 4 ? .5 : 0)) * 2 * Math.PI / n - Math.PI / 2, ry = (H - 2 * r - 6) / (n % 2 ? 1 + Math.cos(Math.PI / n) : 2), o = [w / 2, r + 3 + ry], P = Array.from({ length: n }, (_, i) => [o[0] + (w / 2 - r - 3) * q * Math.cos(turn(i)), o[1] + ry * q * Math.sin(turn(i))]);
    const bend = n === 4 ? .12 : .3, bez = (i, j, t) => o.map((z, m) => (1 - t) ** 2 * P[i][m] + t * t * P[j][m] + 2 * t * (1 - t) * ((1 - bend) * (P[i][m] + P[j][m]) / 2 + bend * z));
    return { w, H, r, c, P, bez, b: Math.min(3 * c, 2 * Math.PI * r * .88 / n * .86), spot: i => [r * .9 * Math.cos(turn(i)), r * .9 * Math.sin(turn(i))] }; };
  const near = ([x, y]) => { const { r, P } = lay(); let b = -1, best = Math.max(30, r * 1.25); P.forEach(([X, Y], i) => { const d = Math.hypot(X - x, Y - y); if (d < best) { best = d; b = i; } }); return b; };

  const draw = g => {
    const { w, H, r, c, P, b, bez, spot } = lay(), px = Math.max(2, Math.round(c * Math.min(3, devicePixelRatio || 1))), used = {}, over = finger ? near(finger) : -1; g.lineCap = 'round'; g.imageSmoothingQuality = 'high';
    const berry = (k, x, y, s) => g.drawImage(art('n' + k, 24, ['B'], { B: COLOUR[k] }), x - s / 2, y - s / 2, s, s), hole = (x, y, s) => { g.fillStyle = C.deep; g.fillRect(x - s / 2, y - s / 2, s, s); };
    const trace = (i, j, off = 0, amp = 0) => { const [x, y] = P[i], [X, Y] = P[j], d = Math.hypot(X - x, Y - y); for (let k = 0; k <= 20; k++) { const t = k / 20, a = (off + amp * Math.sin(Math.PI * t * 3)) / d, [u, v] = bez(i, j, t); g[k ? 'lineTo' : 'moveTo'](u + (y - Y) * a, v + (X - x) * a); } };
    const wire = (i, j, colour, width, off, amp) => { g.strokeStyle = colour; g.lineWidth = width; g.beginPath(); trace(i, j, off, amp); g.stroke(); };
    g.strokeStyle = 'rgba(255,250,245,.1)'; g.lineWidth = 1.5; g.beginPath(); for (let i = 0; i < n; i++) for (let j = 0; j < i; j++) trace(j, i); g.stroke();
    if (pick >= 0) for (let i = 0; i < n; i++) if (i !== pick) wire(pick, i, 'rgba(255,250,245,.34)', 2);
    for (const [i, j] of log) { const k = Math.min(i, j) * 32 + Math.max(i, j); used[k] = (used[k] || 0) + 1; }
    for (const k in used) for (let m = 0; m < used[k]; m++) wire(k >> 5, k & 31, 'rgba(255,250,245,.86)', 2.5, (m - (used[k] - 1) / 2) * 5);
    for (const z of buzz) { const t = (clock - z.t) / 1.2; if (t < 1) wire(z.a, z.b, C.gold, 5.5 - 3 * t, 0, Math.sin(clock * 55) * r * .16 * (1 - t) ** 2); }
    if (reduced && log.length) wire(...log[log.length - 1], C.gold, 4);
    if (finger && pick >= 0) { g.strokeStyle = C.white; g.lineWidth = 3; g.beginPath(); g.moveTo(...P[pick]); g.lineTo(...finger); g.stroke(); }
    P.forEach(([x, y], i) => {
      const up = (clock - (hop[i] ?? -9)) / .42, jump = up > 0 && up < 1, lift = jump ? Math.sin(Math.PI * up) * r * .24 : 0, leaf = i === pick || i === over ? 'white' : seen[i] === all() ? 'gold' : 'green'; g.fillStyle = C.felt; g.beginPath(); g.arc(x, y, r, 0, 7); g.fill();
      g.drawImage(art(leaf, px, WREATH, LEAF[leaf]), x - r, y - r, 2 * r, 2 * r); if (i === key && document.activeElement === board.el) { g.strokeStyle = C.white; g.lineWidth = 2; g.beginPath(); g.arc(x, y, r + 3, 0, 7); g.stroke(); }
      for (let k = 0; k < n; k++) { const [dx, dy] = spot(k), p = (clock - (pop[i * 32 + k] ?? -9)) / .3; if (seen[i] >> k & 1) berry(k, x + dx, y + dy, b * (p < 1 ? 1 + .5 * Math.sin(Math.PI * p) : 1)); else hole(x + dx, y + dy, b * .74); }
      const open = i === pick || jump; g.save(); g.translate(x, y - lift); if (x < w / 2 + 1) g.scale(-1, 1); g.drawImage(art((open ? 'c' : 'q') + i, px, open ? CALLING : QUIET, { B: COLOUR[i], W: i === 2 ? T.I : C.white }), -5 * c, -4 * c, 10 * c, 8 * c); g.restore();
    });
    for (const f of fly) if (clock >= f.t) { const [x, y] = bez(f.from, f.to, ease((clock - f.t) / .62)), [dx, dy] = spot(f.i); berry(f.i, x + dx, y + dy, b); }
    // the bill: a pair of stitches for every call (or every line); the empty places are the best possible number
    const items = goal ? lines(log) : log, size = few() ?? items.length, wide = Math.max(size, items.length), u = Math.min(34, w / wide), q = u * .42, y = H + 22;
    for (let k = 0; k < wide; k++) { const x = (w - wide * u) / 2 + k * u + u * .08 + q / 2; if (k === size) { g.fillStyle = C.gold; g.fillRect(x - q / 2 - u * .08 - 1.5, y - 11, 3, 22); } [0, 1].forEach(m => items[k] ? berry(items[k][m], x + m * q, y, q) : hole(x + m * q, y, q * .7)); }
  };
  const board = canvas(w => Math.round(Math.min(w * .9, 500)) + 36, draw, 'Birds in a ring, joined by telephone lines. Each bird sits in a wreath that fills with stitches as it hears more news.');

  const rest = () => { stop?.(); stop = null; };
  const wake = () => { if (reduced) { seen = [...know]; fly = []; board.redraw(); return; } stop ||= loop((t, dt) => { clock += dt;
    fly = fly.filter(f => { if (clock < f.t + .62) return true; const old = seen[f.to]; seen[f.to] |= 1 << f.i; pop[f.to * 32 + f.i] = clock; if (old !== all() && seen[f.to] === all()) hop[f.to] = clock; return false; });
    buzz = buzz.filter(z => clock < z.t + 1.2); board.redraw(); if (!fly.length && !buzz.length && Object.values(hop).every(t => clock > t + .5)) rest(); }); };
  // one note for each bird, a scale downwards: the first four sing "four calling birds"
  const chirp = (...who) => { const s = noisy && sound(); if (s) who.forEach((b, k) => s.pluck(698.5 * 2 ** (-[0, 2, 3, 5, 7, 8, 10, 12, 14, 15, 17, 19, 20][b] / 12), s.now + .02 + k * .11, .14, .5)); };
  const ring = (a, b) => { buzz.push({ a, b, t: clock }); hop[a] = hop[b] = clock; chirp(a, b); wake(); }, greet = b => { hop[b] = clock; chirp(b); wake(); };

  const call = (a, b) => { const news = [[a, b, know[a] & ~know[b]], [b, a, know[b] & ~know[a]]]; dull = !news[0][2] && !news[1][2]; log.push([a, b]); ({ know, round } = play(n, log)); pick = -1;
    for (const [from, to, what] of news) { let k = 0; for (let i = 0; i < n; i++) if (what >> i & 1) fly.push({ i, from, to, t: clock + .04 * k++ }); } ring(a, b); };
  const B = t => el('b', {}, t), put = (...x) => say.replaceChildren(...x), plural = (k, w) => `${k} ${w}${k === 1 ? '' : 's'}`;
  const tell = story => {
    const m = log.length, [a, b] = log[m - 1] || [], L = lines(log).length, R = Math.max(0, ...round), over = ended(), best = over && (goal ? L === few() && R === rounds(n) : m === few()), next = best && !showing && !shown && n < LAST;
    main.textContent = showing ? 'Stop' : next ? `Try ${n + 1} birds` : 'Show me'; main.className = next ? 'gold' : ''; undo.disabled = again.disabled = showing || !m;
    hint.textContent = goal ? 'In each round every bird can make one call. A line can be used again in a later round.' : 'Every place in a wreath is for one bird’s news. In a call, both birds tell each other all they know.';
    if (story) return story === true || put(...story); if (pick >= 0) return put(B(NAME[pick] + ' is calling.'), ' Tap the bird that should answer.');
    const news = dull ? `${NAME[a]} and ${NAME[b]} had nothing new to tell.` : `${NAME[a]} and ${NAME[b]} now know ${bits(know[a] ?? 0)} of ${n}.`;
    if (!m) return put(goal ? `Now all birds can telephone at once. Can everyone know everything after ${rounds(n)} rounds${few() ? `, on only ${few()} lines` : ''}?` : `Tap two birds: in a call they share all their news. Can you fill every wreath in ${few()} calls?`);
    if (goal) return over ? put(B(`${L} lines, ${R} rounds: everyone knows everything!`), best ? ' Nobody can do it on fewer lines.' : few() ? ` It can be done on ${few()} lines in ${rounds(n)} rounds.` : '') : put(B(`${plural(L, 'line')}, round ${R}.`), R > rounds(n) ? ` ${rounds(n)} rounds are enough. Undo, or go on.` : ' ' + news);
    if (best) return put(B(`${m} calls, and everyone knows everything!`), ' Nobody can do it in fewer.', known.ways[n] && !shown ? ` You found one of ${kit.fmt(known.ways[n])} best ways.` : '');
    put(...(over ? [B(`${m} calls, and everyone knows everything.`), ` It can be done in ${few()}. Can you see how?`] : [B(plural(m, 'call') + '.'), ` ${news} ` + (m < few() ? `Best possible: ${few()} calls.` : `${few()} calls would do. Undo, or go on.`)]));
  };
  const party = () => { const last = goal ? Math.max(...round) : log.length, beat = Math.min(.34, 2.6 / last); log.forEach(([a, b], k) => later(1 + beat * (goal ? round[k] - 1 : k), () => ring(a, b))); };
  const fresh = () => { hush(); showing = shown = false; log = []; ({ know, round } = play(n, log)); seen = [...know]; fly = []; buzz = []; pick = -1; finger = null; for (let i = 0; i < n; i++) hop[i] = clock + i * .05; tell(); wake(); };
  const show = () => { fresh(); showing = shown = touched = true; const steps = goal ? net(n) : fewest(n).map(c => [c]), out = n - 4; let k = 0;
    const step = () => { const now = steps[k++]; now.forEach(c => call(...c)); showing = k < steps.length;
      if (!showing) { tell(); party(); return; }
      tell(goal ? [B(`Round ${k} of ${steps.length}.`), ` ${plural(now.length, 'call')} at the same time. ${lines(log).length} lines so far.`] : [B(`Call ${k} of ${steps.length}.`), n === 4 ? k < 3 ? ' First two pairs swap their news.' : ' Then across: each hears the other two.'
        : k <= out ? ' First the others tell their news to four birds.' : k < out + 4 ? ' The four call each other round a square.' : k === out + 4 ? ' Now these four know everything!' : ' Then the others are called back.']);
      later(goal ? 1.9 : n > 6 && (k < out || k > out + 4) ? .7 : 1.3, step); }; tell([B('Watch.'), goal ? ` ${n} birds, ${steps.length} rounds.` : ` ${n} birds, ${steps.length} calls.`]); later(.8, step); };
  const press = b => { if (pick < 0) { pick = b; greet(b); } else if (pick === b) pick = -1; else { call(pick, b); if (ended()) party(); } tell(); board.redraw(); };

  // Tap one bird and then another, or drag from one to the other. An upward or downward swipe still scrolls the page.
  const cv = board.el, on = (type, f) => cv.addEventListener(type, f), drop = to => { finger = null; pick = to; tell(); board.redraw(); }; cv.style.touchAction = 'pan-y pinch-zoom'; cv.tabIndex = 0;
  on('pointerdown', e => { const b = e.isPrimary && !e.button ? near(board.at(e)) : -1; if (b < 0 || showing) return; touched = true; hush(); if (ended()) { greet(b); return; } was = pick; if (pick < 0) pick = b; finger = board.at(e); cv.setPointerCapture(e.pointerId); tell(); board.redraw(); });
  on('pointermove', e => { if (finger && e.isPrimary) { finger = board.at(e); board.redraw(); } });
  on('pointerup', e => { if (!finger) return; const b = near(board.at(e)); finger = null; if (b >= 0 && b !== pick) press(b); else if (b < 0) drop(was); else if (was === b) drop(-1); else { greet(b); board.redraw(); } });
  on('pointercancel', () => finger && drop(was));
  on('keydown', e => { const d = { ArrowRight: 1, ArrowDown: 1, ArrowLeft: -1, ArrowUp: -1 }[e.key]; if (d) key = (key + d + n) % n; else if ((e.key === 'Enter' || e.key === ' ') && key >= 0 && key < n && !showing && !ended()) { touched = true; hush(); press(key); } else return; e.preventDefault(); board.redraw(); });

  const main = button('Show me', () => { if (showing) fresh(); else if (main.className === 'gold') { size.set(++n - 4); fresh(); } else show(); });
  const undo = button('Undo', () => { hush(); touched = true; shown = dull = false; log.pop(); ({ know, round } = play(n, log)); seen = [...know]; fly = []; buzz = []; pick = -1; tell(); board.redraw(); }, 'alt');
  const again = button('Start again', () => { touched = true; fresh(); }, 'alt');
  const tune = button('Sound', () => { noisy = !noisy; tune.setAttribute('aria-pressed', noisy); chirp(0, 1, 2, 3); }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  const size = stepper('Birds', Array.from({ length: LAST - 3 }, (_, i) => i + 4), 0, v => { n = v; touched = true; fresh(); }); size.append(tune);
  const aim = choice(['calls', 'lines'], 0, i => { goal = i; touched = true; fresh(); }); aim.prepend(el('span', {}, 'Fewest'));
  root.append(say, cv, btns(main, undo, again), size, aim, hint); fresh();
  // once the picture is in view, Red calls Blue to show how it works; after that a bird hops now and then until somebody plays
  const idle = () => later(2.6, () => { greet(Math.random() * n | 0); idle(); }), eye = new IntersectionObserver(([e]) => { if (e.isIntersecting && !touched && !log.length) { eye.disconnect(); later(1.4, () => { call(0, 1); tell(true); idle(); }); } }, { threshold: .6 }); eye.observe(cv);
  return () => { hush(); rest(); eye.disconnect(); board.stop(); };
};

Checks['04'] = async (data, say) => { await say('to do', true); };
}
