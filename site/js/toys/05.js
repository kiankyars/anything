// Five gold rings: change ringing on five bells. A row is an order of the bells. From one row to the next a bell moves
// one place at most, no row may come twice, and a piece ends where it began: 12345, which ringers call rounds.
{
const WAYS = [[0], [1], [2], [3], [0, 2], [0, 3], [1, 3]];                  // the 7 changes: the bells in places k and k + 1 cross
const ROWS = [];                                                            // the 120 orders of the bells 0..4; ROWS[0] is rounds
(function fill(r) { if (r.length === 5) ROWS.push(r); else for (let b = 0; b < 5; b++) if (!r.includes(b)) fill([...r, b]); })([]);
const ID = new Map(ROWS.map((r, i) => [r.join(''), i])), PLACE = ROWS.map(r => r.map((_, b) => r.indexOf(b)));
const NEXT = ROWS.map(r => WAYS.map(w => { const q = [...r]; for (const k of w) [q[k], q[k + 1]] = [q[k + 1], q[k]]; return ID.get(q.join('')); }));
const NAME = ROWS.map(r => r.map(b => b + 1).join(''));

// The only place that knows the layout of data.json: loops[n] = how many pieces have n rows, paths[n] = the same without coming home.
const read = d => ({ loops: [0, ...d.loops], paths: [0, ...(d.paths || [])], pieces: d.pieces || [] });

// Old favourites, written as changes (numbers into WAYS). They stand in the first two books about ringing, of 1668 and 1677.
const bob = '4646464642', called = '4646464641', OLD = {
  10: ['46'.repeat(5), '**Plain Hunt**: 10 rows, no row twice, and home again at the end. Press **Ring**.'],
  30: ['5646464646'.repeat(3), '**Grandsire**, 30 rows. Ringers have loved it for more than 300 years.'],
  40: [bob.repeat(4), '**Plain Bob**, 40 rows. Tap bell 2: now and then its line takes a step back.'],
  60: ['564565654656'.repeat(5), '**Stedman**, 60 rows: exactly half of all the orders five bells can have.'],
  120: [(bob.repeat(3) + called).repeat(3), '**All 120 rows**, every order once. Ringers call this an extent. No piece is longer.'] };
const play = ways => { const p = [0]; for (const c of ways) p.push(NEXT[p[p.length - 1]][c]); return p; };
// how many changes every row is away from rounds when the rows in `used` are closed (Infinity: no way home)
const home = used => { const d = Array(120).fill(Infinity), queue = [0]; d[0] = 0;
  for (const v of queue) for (const w of NEXT[v]) if (d[w] === Infinity && !used.has(w)) { d[w] = d[v] + 1; queue.push(w); } return d; };
// a new piece of n rows: wander about, but never so far that home is out of reach
const wander = (n, rand) => { const far = home(new Set()); for (;;) { const p = [0], used = new Set(p); let tries = 0;
  const go = v => { if (p.length === n) return NEXT[v].includes(0); if (++tries > 3000) return false;
    for (const w of [...NEXT[v]].sort(() => rand() - .5)) if (!used.has(w) && far[w] <= n - p.length) { p.push(w); used.add(w); if (go(w)) return true; p.pop(); used.delete(w); } return false; };
  if (go(0)) return [...p, 0]; } };

// the bells, stitched, each with its number
const DIGIT = ['.K.KK..K..K.KKK', 'KKK..KKKKK..KKK', 'KKK..KKKK..KKKK', 'K.KK.KKKK..K..K', 'KKKK..KKK..KKKK'];
const BELL = ['......N......', '.....NNN.....', '....WYYYO....', '...WYYYYYO...', '...WYYYYYO...', '...WYYYYYO...', '...WYYYYYO...', '...WYYYYYO...', '..WYYYYYYYO..', '..WYYYYYYYO..', '.WYYYYYYYYYO.', 'OOOOOOOOOOOOO', 'WYYYYYYYYYYYO'];
const bell = n => Stitch.sprite(BELL.map((r, y) => [...r].map((c, x) => x > 4 && x < 8 && y > 3 && y < 9 && DIGIT[n][(y - 4) * 3 + x - 5] === 'K' ? 'D' : c).join('')), 14);

Toys['05'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, slider, canvas, loop, sound, fmt, reduced } = kit, { loops } = read(data), last = loops.length - 1, rand = kit.rng(Date.now());
  const TUNE = [3 / 2, 4 / 3, 5 / 4, 9 / 8, 1].map(r => r * 392), GAP = .9;  // a pure scale, so fa mi re do; GAP = the breath ringers leave before every second row
  const bells = [0, 1, 2, 3, 4].map(bell), clapper = Stitch.sprite(['KKK', 'KKK', '.K.'], 14), dot = c => Stitch.sprite(['x'], 40, { x: c }), gold = dot(C.gold), white = dot(C.white), bare = dot('#175b48');
  const lengths = [0, ...new Set([10, 14, last, 30, 40, 60, 120])].sort((a, b) => a - b);
  let piece = [0], end = 0, own = false, yours = [0], best = 0, mine = 0, speed = 48;  // piece[end] is the row in which the bells stand, mine = the bell with the blue line
  let show = null, stop = null, struck = 5, paper = 0, party = -1, greet = -1, warn = null, heard = false;  // show = the ringing that is going on
  const from = [0, 1, 2, 3, 4], to = [0, 1, 2, 3, 4], since = [0, 0, 0, 0, 0], angle = [0, 0, 0, 0, 0], push = [0, 0, 0, 0, 0], hoops = [];
  const closed = () => end > 0 && piece[end] === 0, settle = () => ROWS[piece[end]].forEach((b, p) => { from[b] = to[b] = p; });
  const glide = b => { if (!show || reduced) return [to[b], 0]; const t = Math.max(0, Math.min(1, (show.seen - since[b]) / (since[b] ? 2 : show.lead))), e = t * t * (3 - 2 * t); return [from[b] + (to[b] - from[b]) * e, Math.sin(Math.PI * t) * Math.sign(to[b] - from[b])]; };

  /* ---------- the picture: five threads, plaited by the changes, and the bells on their ends ---------- */
  let box = {};
  const pic = canvas(w => Math.min(384, Math.max(336, w * .975)), (g, w, h) => {
    const cell = w > 520 ? 14 : 11, left = w - 5 * cell, cw = Math.min(96, (left - 12) / 5), x0 = Math.max(0, (left - 40 - 5 * cw) / 2), X = p => x0 + (p + .5) * cw;
    const size = Math.min(66, cw), crown = h - size - 9, base = crown - 22, step = (base - 14) / 10, Y = i => base - (paper - i) * step, first = Math.max(0, Math.floor(paper) - 11);
    box = { left, cell, x0, cw, crown, base, step };
    for (const b of [0, 1, 2, 3, 4].sort((p, q) => (p === mine) - (q === mine))) { const upto = struck > PLACE[piece[end]][b] ? end : end - 1, [x, lift] = glide(b);
      g.strokeStyle = b === mine ? C.blue : C.line; g.lineWidth = b === mine ? 5 : 2; g.lineJoin = g.lineCap = 'round'; g.beginPath();
      for (let i = first; i <= upto; i++) g.lineTo(X(PLACE[piece[i]][b]), Y(i)); g.lineTo(X(x), crown + 2 + lift * 5); g.stroke(); }
    g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = '700 17px Schibsted Grotesk, sans-serif';
    for (let i = first; i <= end; i++) { const y = Y(i); if (y < -12) continue; ROWS[piece[i]].forEach((b, p) => { if (i === end && p >= struck) return; const x = X(p);
      g.fillStyle = b === mine ? C.blue : C.felt; g.beginPath(); g.arc(x, y, 11, 0, 7); g.fill(); g.fillStyle = b === mine ? C.ink : i === end ? C.white : C.dim; g.fillText(b + 1, x, y + 1); }); }
    if (warn && warn.i >= first) { g.strokeStyle = C.gold; g.lineWidth = 3; g.strokeRect(X(0) - 17, Y(warn.i) - 13, 4 * cw + 34, 26); }
    for (const o of hoops) { g.strokeStyle = C.gold; g.lineWidth = reduced ? 3 : 5 - o.age * 9; g.beginPath(); g.arc(X(glide(o.b)[0]), crown + size * .52, size * (reduced ? .58 : .34 + o.age * .5), 0, 7); g.stroke(); }  // five gold rings in every row
    for (let b = 0; b < 5; b++) { const s = size * (.82 + b * .045), [x, lift] = glide(b); g.save(); g.translate(X(x), crown + lift * 5); g.save(); g.rotate(angle[b] * 1.35); g.drawImage(clapper, -s * .1, s * .93, s * .2, s * .2); g.restore(); g.rotate(angle[b]); g.drawImage(bells[b], -s / 2, 0, s, s); g.restore(); }
    // one stitch for each of the 120 orders, in 5 columns by the bell that comes first; it turns gold when the order has been rung
    const when = new Map(piece.slice(0, end + 1).map((r, i) => [r, i])); when.set(0, 0);
    for (let r = 0; r < 120; r++) { const i = when.get(r), wave = party >= 0 && Math.abs(i / end - party) < .07, blink = warn && warn.i === i && warn.age % .5 < .25;
      g.drawImage(i === undefined ? bare : r === piece[end] || wave || blink ? white : gold, left + (r / 24 | 0) * cell, 3 + r % 24 * cell, cell, cell); }
    const mid = left + 2.5 * cell, foot = 3 + 24 * cell; g.fillStyle = C.gold; g.font = '700 24px Schibsted Grotesk, sans-serif'; g.fillText(when.size, mid, foot + 22); g.fillStyle = C.dim; g.font = '600 14px Schibsted Grotesk, sans-serif'; g.fillText('of 120', mid, foot + 43);
  }, 'Five gold bells on threads. Above them the rows rung so far, with the path of one bell as a blue line. On the right one stitch for each of the 120 orders of five bells.');

  /* ---------- ringing ---------- */
  const beat = k => show.lead + k + Math.ceil((k / 5 | 0) / 2) * GAP, strikes = () => (show.to - show.from + 1) * 5;  // strike k = row k / 5, place k % 5; time is counted in beats
  const kick = (b, hoop = true) => { if (!reduced) push[b] = (push[b] < 0 ? -1 : 1) * 2.8; if (hoop) { if (reduced) hoops.length = 0; hoops.push({ b, age: 0 }); } };
  const ringing = dt => {
    const s = show.s, live = s && s.ctx.state === 'running', now = live ? s.now : 0, long = 60 / (speed * (5 + GAP / 2)); // long = seconds from bell to bell
    if (s && !live && (show.wait += dt) < .5) return;                       // give the sound half a second to wake up, then go on without it
    show.t += (live && show.clock && now - show.clock < .3 ? now - show.clock : dt) / long; show.clock = now;
    while (show.next < strikes() && beat(show.next) * long < show.t * long + .16) { const k = show.next++; if (live) s.bell(TUNE[ROWS[piece[show.from + (k / 5 | 0)]][k % 5]], now + Math.max(0, beat(k) - show.t) * long, .15); }
    show.seen = show.t - Math.min(.25, s?.ctx.outputLatency || 0) / long;   // draw what is heard now, also with slow headphones
    while (show.shown < strikes() && beat(show.shown) <= show.seen) { const k = show.shown++, i = show.from + (k / 5 | 0), b = ROWS[piece[i]][k % 5];
      if (k % 5 === 0) { end = i; lamps(); } struck = k % 5 + 1; kick(b); from[b] = to[b]; if (i < show.to) { to[b] = PLACE[piece[i + 1]][b]; since[b] = beat(k) + .6; } }
    if (show.shown === strikes() && show.seen > beat(show.shown - 1) + 1.3) finish();
  };
  const frame = (t, dt) => {
    if (show) ringing(dt);
    if (greet >= 0) { const a = greet | 0; greet += dt * 7; if (a < 5 && (greet | 0) > a) kick(a, false); if (greet > 6) greet = -1; }
    paper = reduced || Math.abs(end - paper) < .002 ? end : paper + (end - paper) * (1 - Math.exp(-dt * 13));
    let calm = !show && greet < 0 && paper === end;
    for (let b = 0; b < 5; b++) { push[b] -= (angle[b] * 42 + push[b] * 1.6) * dt; angle[b] += push[b] * dt; if (Math.abs(angle[b]) + Math.abs(push[b]) > .02) calm = false; else if (!show) angle[b] = push[b] = 0; }
    for (const o of hoops) o.age += dt; while (hoops[0]?.age > .5) hoops.shift();
    if (warn && (warn.age += dt) > 2.5) warn = null; if (party >= 0 && (party += dt / 1.4) > 1.1) party = -1;
    pic.redraw(); if (calm && !hoops.length && !warn && party < 0) { stop(); stop = null; }
  };
  const run = () => { stop ||= loop(frame); };
  const ring = (a, z, lead) => { ROWS[piece[a]].forEach((b, p) => { from[b] = glide(b)[0]; to[b] = p; since[b] = 0; });
    show = { from: a, to: z, all: a === 0, s: sound(), wait: 0, clock: 0, t: 0, seen: 0, next: 0, shown: 0, lead: lead * speed * (5 + GAP / 2) / 60 }; end = a; struck = 0; warn = null; party = -1; paint(); run(); };
  const halt = () => { if (show) { show = null; struck = 5; settle(); } };
  const finish = () => { const all = show.all; halt(); heard = true; if (closed()) { const s = sound(); for (const b of [4, 2, 0]) { s?.bell(TUNE[b], s.now + .03, .13); kick(b); } kick(1, false); kick(3, false); if (!reduced) party = 0; }
    paint(all); if (own && closed()) best = Math.max(best, end); };

  /* ---------- the words and the buttons ---------- */
  const line = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), say = text => line.replaceChildren(...text.split('**').map((t, i) => i % 2 ? el('b', {}, t) : t));
  const rare = n => n === 120 ? '**120 rows**, every order once. No piece can be longer.' : n > last ? `**${n} rows**, off the chart: our count of all pieces ends at ${last} rows.` : `**${n} rows**, one of ${n < 4 ? 'only ' : ''}**${fmt(loops[n])}** that long.`;
  const words = () => { const n = piece.length - 1;
    if (show?.all) return '“Look to! Treble’s going. She’s gone!” The treble is bell 1, the smallest.';
    if (show && closed()) return 'Here comes **12345** again …';
    if (end < n) return `Stopped at row **${end}** of ${n}. Ring it again, or find your own way home from here.`;
    if (closed() && heard) return own ? `${best && n > best ? 'Your longest yet!' : 'That’s all!'} ${rare(n)}${n <= last ? ` Can you stay out for ${n < 10 ? 10 : n < 20 ? 20 : 30}?` : ''}`
      : n > last ? `That’s all! ${rare(n)}` : `That’s all! One of **${fmt(loops[n])}** pieces with ${n} rows. Now make your own below.`;
    if (!own) return OLD[n] ? OLD[n][1] : `**${n} rows**, made up a moment ago: one of **${fmt(loops[n])}** pieces that long.`;
    if (!end) return 'Your turn! Tap a tile: bells whose lines cross swap places. Come home to **12345**.';
    const far = home(new Set(piece.slice(1))), d = 1 + Math.min(...NEXT[piece[end]].map(v => far[v]));
    return d === Infinity ? '**No way home from here:** every road is used up. Take back a few rows.' : end === 1 ? 'Row **1**. The gold tile goes straight home. Or take a longer way round!'
      : d === 1 ? `Row **${end}**. The gold tile takes you home.` : `Row **${end}**. Home is **${d}** steps away.`; };
  const lamps = () => { const at = piece[end], used = new Set(piece.slice(0, end + 1)), all = show?.all;
    ways.forEach((b, c) => { const v = NEXT[at][c], off = !all && !closed() && v !== 0 && used.has(v); b.setAttribute('aria-disabled', off); b.style.opacity = off ? .38 : 1;
      b.className = (all ? end < piece.length - 1 && v === piece[end + 1] : v === 0 && end > 0) ? 'gold' : '';
      b.innerHTML = '<svg viewBox="0 0 40 34" width="40" height="34" fill="none" stroke-width="3" stroke-linecap="round" aria-hidden="true" style="pointer-events:none">' + [0, 1, 2, 3, 4].map(p => { const q = WAYS[c].includes(p) ? p + 1 : WAYS[c].includes(p - 1) ? p - 1 : p, x = 4 + p * 8, y = 4 + q * 8, me = ROWS[at][p] === mine;
        return [me, `<path d="M${x} 3C${x} 17 ${y} 17 ${y} 31" stroke="${me ? '#2c6c9e' : 'currentColor'}"${me ? ' stroke-width="5"' : p === q ? ' opacity=".38"' : ''}/>`]; }).sort((a, b) => a[0] - b[0]).map(a => a[1]).join('') + '</svg>'; }); };
  const paint = () => { go.textContent = show?.all ? 'Stop' : 'Ring'; undo.disabled = !end || !!show?.all; lamps(); say(words()); pic.redraw(); };
  const make = p => { piece = p; own = true; yours = p; heard = false; warn = null; party = -1; size.set(0); };  // from now on this is your own piece
  const add = c => { const over = closed() && !show; halt(); if (over) { make([0]); end = paper = 0; } const v = NEXT[piece[end]][c], i = piece.slice(0, end + 1).indexOf(v);
    if (v && i >= 0) { paint(); warn = { i, age: 0 }; say(`No row twice! That tile gives **${NAME[v]}** again, and that was ${i ? 'row ' + i : 'the start'}.`); run(); return; }
    make([...piece.slice(0, end + 1), v]); end++; ring(end, end, .2); };
  const load = n => { halt(); own = !n; heard = false; warn = null; party = -1; piece = !n ? yours : OLD[n] ? play(OLD[n][0]) : wander(n, rand); end = piece.length - 1; paper = Math.max(0, end - 12); settle(); paint(); run(); };
  const ways = WAYS.map((w, c) => el('button', { type: 'button', style: 'padding:7px 0;display:grid;place-items:center', 'aria-label': 'Swap places ' + w.map(k => `${k + 1} and ${k + 2}`).join(', and '), onclick: () => add(c) }));
  const go = button('Ring', () => { if (show?.all) { halt(); paint(); return; } halt(); paper = 0; ring(0, piece.length - 1, .55); }, 'gold');
  const undo = button('Undo', () => { halt(); make(piece.slice(0, end)); end--; settle(); paint(); run(); });
  const size = stepper('rows', lengths, 1, load, n => n ? n + ' rows' : 'Yours');
  const pace = slider('Speed', 20, 90, speed, v => { speed = v; }, v => v + ' rows a minute'); pace.style.cssText = 'display:flex;align-items:center;gap:14px'; pace.firstChild.style.flex = 'none';
  pic.el.addEventListener('click', e => { const [x, y] = pic.at(e), { left, cell, x0, cw, crown, base, step } = box, p = Math.floor((x - x0) / cw), onBell = y > crown - 10;
    if (x >= left - 4) { const c = Math.max(0, Math.min(4, Math.floor((x - left) / cell))), q = Math.floor((y - 3) / cell), r = c * 24 + q, i = piece.slice(0, end + 1).indexOf(r); if (q >= 0 && q < 24 && !show) say(`That stitch is the order **${NAME[r]}**. ${i < 0 ? 'It has not been rung yet.' : i ? `It was row ${i}.` : 'Every piece starts there.'}`); return; }
    if (p < 0 || p > 4) return; mine = ROWS[piece[onBell ? end : Math.max(0, Math.min(end, Math.round(paper - (base - y) / step)))]][p]; if (onBell && !show) { const s = sound(); s?.bell(TUNE[mine], s.now, .18); kick(mine); run(); } lamps(); pic.redraw(); });
  root.append(line, pic.el, el('div', { style: 'display:grid;grid-template-columns:repeat(7,1fr);gap:3px' }, ...ways), btns(go, undo, size.lastChild), pace,
    el('p', { class: 'dim' }, 'Tap a bell to follow its line. Every stitch on the right is one order of the five bells: gold ones have been rung. No sound? Check the silent switch.'));
  load(10);
  const eye = new IntersectionObserver(e => { if (e[0].isIntersecting) { eye.disconnect(); if (!show && !reduced) { greet = 0; run(); } } }, { threshold: .7 }); eye.observe(pic.el);
  return () => { halt(); stop?.(); stop = null; eye.disconnect(); pic.stop(); };
};

Checks['05'] = async (data, say, kit) => {
  const { fmt, wait } = kit, { loops, paths, pieces } = read(data), last = loops.length - 1, begun = performance.now(); let t = begun;
  const same = (text, ok, yes, no) => say(text + ' ' + (ok ? yes : no), ok), rest = async () => { if (performance.now() - t > 40) { await wait(0); t = performance.now(); } };   // let the page breathe

  // 1. the rule itself, without using the list of changes: compare all orders with each other
  const near = (p, q) => p !== q && ROWS[p].every((b, i) => Math.abs(i - PLACE[q][b]) < 2), all = ROWS.map((_, i) => i);
  await say('Five bells have 120 orders. If no bell may move more than one place, exactly 7 orders can follow each of them.', all.length === 120 && all.every(p => all.filter(q => near(p, q)).length === 7 && NEXT[p].every(q => near(p, q))));

  // 2. real pieces: every step allowed, no row twice, home at the end
  const fair = p => p[0] === 0 && p[p.length - 1] === 0 && new Set(p).size === p.length - 1 && p.every((r, i) => !i || near(p[i - 1], r));
  const given = pieces.map(p => p.map(r => ID.get([...String(r)].map(x => x - 1).join('')))), old = Object.entries(OLD);
  await say(`The famous pieces with ${old.map(o => o[0]).join(', ')} rows: every step is allowed, no row comes twice, each ends at 12345.`, old.every(([n, o]) => play(o[0]).length === +n + 1 && fair(play(o[0]))));
  if (given.length) await say(`The ${given.length} pieces that came with the numbers, with ${given.map(p => p.length - 1).join(', ')} rows: all true as well.`, given.every(fair));

  // 3. walk through every piece of up to 10 rows, one by one
  const one = Array(11).fill(0), open = Array(11).fill(0), used = new Uint8Array(120); used[0] = 1;
  const walk = async (v, n) => { open[n]++; for (const w of NEXT[v]) if (w === 0) { if (n > 1) one[n]++; } else if (n < 10 && !used[w]) { used[w] = 1; if (n < 3) { await walk(w, n + 1); await rest(); } else dash(w, n + 1); used[w] = 0; } };
  const dash = (v, n) => { open[n]++; for (const w of NEXT[v]) if (w === 0) one[n]++; else if (n < 10 && !used[w]) { used[w] = 1; dash(w, n + 1); used[w] = 0; } };
  await walk(0, 1); one[1] = 1;
  await same(`Every piece of up to 10 rows, walked one by one: ${one.slice(2).map(fmt).join(', ')}.`, one.every((x, n) => x === loops[n]) && (paths.length < 2 || open.every((x, n) => x === paths[n])), 'The same as in our list.', 'Our list says something else!');

  // 4. longer pieces are cut in the middle: two half pieces from rounds to the same far row, with no other row in common.
  //    halves(s)[x] = the rows in between, for every way from rounds to x in s changes. By symmetry 45 of the far rows x are enough.
  const mirror = r => ID.get([...ROWS[r]].reverse().map(b => 4 - b).join('')), undo = r => ID.get(PLACE[r].join('')), twins = r => [r, mirror(r), undo(r), mirror(undo(r))];
  const far = all.filter(r => r && Math.min(...twins(r)) === r), share = r => new Set(twins(r)).size, kept = {};
  const halves = async s => { if (kept[s]) return kept[s]; const out = all.map(r => far.includes(r) ? [] : null), way = [];
    const go = (v, k) => { if (k === s) { if (out[v]) for (let i = 0; i < s - 1; i++) out[v].push(way[i]); return; } for (const w of NEXT[v]) if (!used[w]) { used[w] = 1; way[k] = w; go(w, k + 1); used[w] = 0; } };
    for (const a of NEXT[0]) { used[a] = 1; way[0] = a; for (const b of NEXT[a]) if (!used[b]) { used[b] = 1; way[1] = b; go(b, 2); used[b] = 0; await rest(); } used[a] = 0; } return kept[s] = out; };
  // For every row keep a line of bits: which halves in B pass through it? The bits of all rows of one half from A, laid over each other, are the clashes.
  const apart = async (A, la, B, lb) => { const na = A.length / la, nb = B.length / lb, W = nb + 31 >> 5, seen = new Int32Array(120 * W), over = new Int32Array(W); let clash = 0;
    for (let j = 0; j < nb; j++) for (let i = 0; i < lb; i++) seen[B[j * lb + i] * W + (j >> 5)] |= 1 << (j & 31);
    for (let a = 0; a < na; a++) { over.fill(0); for (let i = 0; i < la; i++) { const at = A[a * la + i] * W; for (let w = 0; w < W; w++) over[w] |= seen[at + w]; }
      for (let w = 0; w < W; w++) { let x = over[w]; x -= x >>> 1 & 0x55555555; x = (x & 0x33333333) + (x >>> 2 & 0x33333333); clash += Math.imul(x + (x >>> 4) & 0x0f0f0f0f, 0x01010101) >>> 24; } if (!(a & 255)) await rest(); }
    return na * nb - clash; };
  let sure = 10;
  for (let n = 11; n <= Math.min(16, last) && (n < 15 || performance.now() - begun < (n - 13) * 2000); n++) { const a = n >> 1, b = n - a, A = await halves(a), B = await halves(b); let sum = 0;
    for (const x of far) if (A[x].length && B[x].length) sum += share(x) * await apart(A[x], a - 1, B[x], b - 1);
    sure = n; await same(`${n} rows, cut in the middle and counted again: ${fmt(sum)} pieces.`, sum === loops[n], '', `Our list says ${fmt(loops[n])}!`); }

  // 5. beyond that: glue random halves together, see how often a true piece comes out, and estimate the count from that
  const rand = kit.rng(Date.now()), short = {}, mark = new Int32Array(120); let round = 0;
  const strolls = s => { if (short[s]) return short[s]; const o = { any: [], to: all.map(() => []) }, way = [];
    const go = v => { if (way.length === s) { o.any.push([...way]); o.to[v].push([...way]); return; } NEXT[v].forEach((w, c) => { if (!used[w]) { used[w] = 1; way.push(c); go(w); way.pop(); used[w] = 0; } }); }; go(0); return short[s] = o; };
  const guess = async (n, tries) => { const k = Math.ceil(n / 5), parts = Array.from({ length: k }, (_, i) => strolls(Math.floor((n + i) / k))); let sum = 0, squares = 0;
    for (let i = 0; i < tries; i++) { let v = 0, worth = 1; mark[0] = ++round;
      for (let j = 0; j < k && worth; j++) { const list = j < k - 1 ? parts[j].any : parts[j].to[undo(v)]; worth *= list.length; if (!worth) break;
        const s = list[rand() * list.length | 0]; for (let c = 0; c < s.length; c++) { v = NEXT[v][s[c]]; if (mark[v] === round && !(j === k - 1 && c === s.length - 1)) { worth = 0; break; } mark[v] = round; } }
      sum += worth; squares += worth * worth; if (!(i & 4095)) await rest(); }
    const mean = sum / tries; return [mean, Math.sqrt((squares / tries - mean * mean) / tries)]; };
  const gcd = (a, b) => b ? gcd(b, a % b) : a, big = x => x < 1e12 ? `${(x / 1e9).toFixed(1)} billion` : `${(x / 1e12).toFixed(2)} million million`;
  for (let n = sure + 1; n <= last; n++) { const [m, e] = await guess(n, 300000), near = Math.abs(m - loops[n]) < 5 * e, odd = n / gcd(n, 60), d = odd % 2 ? 2 * odd : odd, divides = BigInt(loops[n]) % BigInt(d) === 0n;
    // turning a round trip backwards or starting it at another row gives another one, so 60 * count / n must be whole and the count even
    await say(`${n} rows: our count is ${fmt(loops[n])}. 300,000 random tries point to ${big(m)}, give or take ${(500 * e / m).toFixed(0)}%${near ? '' : ': that does not fit'}.${d > 2 ? ` By symmetry the count must divide by ${d}: it does${divides ? '' : ' not'}.` : ''}`, near && divides); }
  await say(`Not proved here: the exact counts for more than ${sure} rows. They are too big for a phone; the programs that found them are in the folder of this present.`);
};
}
