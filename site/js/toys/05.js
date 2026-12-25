// Five gold rings: change ringing on five bells. A row is an order of the bells. From one row to the next a bell moves
// one place at most, no row may come twice, and a piece ends where it began: at 12345, which ringers call rounds.
{
const WAYS = [[0], [1], [2], [3], [0, 2], [0, 3], [1, 3]];                  // the 7 changes: the bells in places k and k + 1 cross
const ROWS = [];                                                            // the 120 orders of the bells 0..4; ROWS[0] is rounds
(function fill(r) { if (r.length === 5) ROWS.push(r); else for (let b = 0; b < 5; b++) if (!r.includes(b)) fill([...r, b]); })([]);
const ID = new Map(ROWS.map((r, i) => [r.join(''), i])), NAME = ROWS.map(r => r.map(b => b + 1).join(''));
const PLACE = ROWS.map(r => r.map((_, b) => r.indexOf(b)));                 // PLACE[row][bell] = where the bell stands
const NEXT = ROWS.map(r => WAYS.map(w => { const q = [...r]; for (const k of w) [q[k], q[k + 1]] = [q[k + 1], q[k]]; return ID.get(q.join('')); }));

// The only place that knows the layout of data.json. loops[n] = how many pieces have n rows (big numbers are strings),
// paths[n] = the same without coming home; up to n = known this was known before; parts = loops[n] split by the row in the middle.
const read = d => ({ loops: ['0', ...d.counts.closed], paths: ['0', ...d.counts.open], known: d.counts.known_terms,
  pieces: d.touches.map(t => t.list.split(' ')), parts: d.closed_by_halfway_row,
  five: d.five_parts, six: d.six_parts,                                     // all 120 rows from one ring of 24 (or 20) changes, rung 5 (or 6) times
  changes: digits => [...digits].map(x => WAYS.findIndex(w => w.join() === d.changes[x].swaps.map(s => s[0]).join())) });

// Old favourites, written as changes (numbers into WAYS). Stedman printed his in 1677, in one of the first two books on ringing.
const OLD = {
  10: ['46'.repeat(5), '**Plain Hunt**: 10 rows, no row twice, and home again at the end. Press **Ring**.'],
  40: ['4646464642'.repeat(4), '**Plain Bob**, 40 rows. Tap bell 2: now and then its line takes a step back.'],
  60: ['564565654656'.repeat(5), '**Stedman**, 60 rows: exactly half of all the orders five bells can have.'] };
const rowsOf = ways => { const p = [0]; for (const c of ways) p.push(NEXT[p[p.length - 1]][c]); return p; };

// how many changes every row is away from the goal when the rows in `used` are closed (Infinity: no way)
const home = (used, goal = 0) => { const d = Array(120).fill(Infinity), queue = [goal]; d[goal] = 0;
  for (const v of queue) for (const w of NEXT[v]) if (d[w] === Infinity && !used.has(w)) { d[w] = d[v] + 1; queue.push(w); }
  return d; };
// a new piece of n rows: wander about, but never so far that home is out of reach
const wander = (n, rand) => { const far = home(new Set());
  for (;;) { const p = [0], used = new Set(p); let tries = 0;
    const go = v => { if (p.length === n) return NEXT[v].includes(0); if (++tries > 3000) return false;
      for (const w of [...NEXT[v]].sort(() => rand() - .5)) if (!used.has(w) && far[w] <= n - p.length) { p.push(w); used.add(w); if (go(w)) return true; p.pop(); used.delete(w); }
      return false; };
    if (go(0)) return [...p, 0]; } };

// the bells, stitched, each with its number
const DIGIT = ['.K.KK..K..K.KKK', 'KKK..KKKKK..KKK', 'KKK..KKKK..KKKK', 'K.KK.KKKK..K..K', 'KKKK..KKK..KKKK'];
const BELL = ['......N......', '.....NNN.....', '....YYYYO....', '...YWYYYYO...', '...YYYYYYO...', '...YYYYYYO...', '...YYYYYYO...', '...YYYYYYO...',
  '..YWYYYYYYO..', '..YWYYYYYYO..', '.YWYYYYYYYYO.', 'OOOOOOOOOOOOO', 'YWYYYYYYYYYYO'];
const bell = n => Stitch.sprite(BELL.map((r, y) => [...r].map((c, x) => x > 4 && x < 8 && y > 3 && y < 9 && DIGIT[n][(y - 4) * 3 + x - 5] === 'K' ? 'D' : c).join('')), 14);

Toys['05'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, slider, canvas, loop, sound, fmt, reduced } = kit, { loops, known, five, changes } = read(data), last = loops.length - 1;
  const TUNE = [3 / 2, 4 / 3, 5 / 4, 9 / 8, 1].map(r => r * 392), GAP = .9;  // so fa mi re do, in pure tuning; GAP = the breath ringers leave before every second row
  const ALL = [0, 1, 2, 3, 4], bells = ALL.map(bell), clapper = Stitch.sprite(['KKK', 'KKK', '.K.'], 14), stitch = hex => Stitch.sprite(['x'], 40, { x: hex });
  const gold = stitch(C.gold), white = stitch(C.white), bare = stitch(C.light), rand = kit.rng(Date.now());
  // equal = five equal parts: one ring of 24 changes, rung five times
  // piece = the rows, piece[end] = the row in which the bells stand now, mine = the bell with the blue line
  let piece = [0], end = 0, own = false, yours = [0], best = 0, mine = 0, speed = 48, heard = false, equal = false;
  // peal = the ringing that is going on; struck = how many bells of the last row have sounded; paper = the row at the foot of the list, while it scrolls
  let peal = null, stop = null, struck = 5, paper = 0, party = -1, greet = -1, warn = null;
  const from = [...ALL], to = [...ALL], since = [0, 0, 0, 0, 0], angle = [0, 0, 0, 0, 0], push = [0, 0, 0, 0, 0], hoops = [];
  const closed = () => end > 0 && piece[end] === 0;
  // where bell b hangs right now: [place 0..4 with fractions, a little up or down while it passes its neighbour]
  const glide = b => { if (!peal || reduced) return [PLACE[piece[end]][b], 0];
    const t = Math.max(0, Math.min(1, (peal.seen - since[b]) / (since[b] ? 2 : peal.lead))), way = to[b] - from[b]; return [from[b] + way * t * t * (3 - 2 * t), Math.sin(Math.PI * t) * Math.sign(way)]; };

  /* ---------- the picture: five threads, plaited by the changes, and the bells on their ends ---------- */
  // it is 16 pixels wider on both sides than the rest, so that the outer bells have room to swing
  let box = {};
  const pic = canvas(w => Math.min(384, Math.max(336, w * .975 - 31)), (g, w, h) => {
    const cell = w > 550 ? 13 : 11, left = w - 16 - 5 * cell, cw = Math.min(96, (left - 28) / 5), x0 = Math.max(16, (left - 40 - 5 * cw) / 2), X = p => x0 + (p + .5) * cw;
    const size = Math.min(66, cw), crown = h - size - 9, base = crown - 22, step = (base - 14) / 10, Y = i => base - (paper - i) * step, first = Math.max(0, Math.floor(paper) - 11);
    const text = (s, x, y, hex, font) => { g.fillStyle = hex; g.font = font + 'px Schibsted Grotesk, sans-serif'; g.fillText(s, x, y); };
    const order = [...ALL].sort((p, q) => (p === mine) - (q === mine));      // the bell we follow comes last, on top
    box = { left, cell, x0, cw, crown, base, step }; g.lineJoin = g.lineCap = 'round'; g.textAlign = 'center'; g.textBaseline = 'middle';
    g.save(); g.beginPath(); g.rect(0, 0, w, crown + 8); g.clip();           // the rows come out from behind the bells
    for (const b of order) { const upto = struck > PLACE[piece[end]][b] ? end : end - 1, [x, lift] = glide(b);
      g.strokeStyle = b === mine ? C.blue : C.line; g.lineWidth = b === mine ? 5 : 2; g.beginPath();
      for (let i = first; i <= upto; i++) g.lineTo(X(PLACE[piece[i]][b]), Y(i));
      g.lineTo(X(x), crown + 2 + lift * 5); g.stroke(); }
    for (let i = first; i <= end; i++) for (let p = 0; p < (i < end ? 5 : struck); p++) { const b = ROWS[piece[i]][p], x = X(p), y = Y(i); if (y < -12) break;
      g.fillStyle = b === mine ? C.blue : C.felt; g.beginPath(); g.arc(x, y, 11, 0, 7); g.fill(); text(b + 1, x, y + 1, b === mine ? C.ink : i === end ? C.white : C.dim, '700 17'); }
    g.strokeStyle = C.gold; g.lineWidth = 2; if (equal) for (let i = 24; i <= end; i += 24) { g.beginPath(); g.moveTo(X(0) - 14, Y(i - .5)); g.lineTo(X(4) + 14, Y(i - .5)); g.stroke(); }  // here a new part begins
    g.restore(); g.strokeStyle = C.gold;
    if (warn && warn.i >= first) { g.lineWidth = 3; g.strokeRect(X(0) - 17, Y(warn.i) - 13, 4 * cw + 34, 26); }
    for (const o of hoops) { g.lineWidth = reduced ? 3 : 5 - o.age * 9; g.beginPath(); g.arc(X(glide(o.b)[0]), crown + size * .52, size * (reduced ? .58 : .34 + o.age * .5), 0, 7); g.stroke(); }  // five gold rings in every row
    for (const b of order) { const s = size * (.82 + b * .045), [x, lift] = glide(b); g.save(); g.translate(X(x), crown + lift * 5);
      g.save(); g.rotate(angle[b] * 1.35); g.drawImage(clapper, -s * .1, s * .93, s * .2, s * .2); g.restore(); g.rotate(angle[b]); g.drawImage(bells[b], -s / 2, 0, s, s); g.restore(); }
    // one stitch for each of the 120 orders, in 5 columns by the bell that comes first; it turns gold when the order has been rung.
    // With five equal parts every column is one part
    const when = new Map(piece.slice(0, end + 1).map((r, i) => [r, i])); when.set(0, 0);
    for (let s = 0; s < 120; s++) { const r = equal ? piece[s] : s, i = when.get(r), flash = party >= 0 && Math.abs(i / end - party) < .07 || warn && warn.i === i && warn.age % .5 < .25;
      g.globalAlpha = i === undefined ? .62 : 1; g.drawImage(i === undefined ? bare : r === piece[end] || flash ? white : gold, left + (s / 24 | 0) * cell, 3 + s % 24 * cell, cell, cell); }
    g.globalAlpha = 1; text(when.size, left + 2.5 * cell, 24 * cell + 25, C.gold, '700 24'); text('of 120', left + 2.5 * cell, 24 * cell + 46, C.dim, '600 14');
  }, 'Five gold bells on threads. Above them the rows rung so far, with the path of one bell as a blue line. On the right one stitch for each of the 120 orders of five bells.');
  pic.el.style.cssText = 'width:calc(100% + 32px);margin-inline:-16px';

  /* ---------- ringing: strike k belongs to row k / 5 and place k % 5; time is counted in beats, from bell to bell ---------- */
  const beat = k => peal.lead + k + Math.ceil((k / 5 | 0) / 2) * GAP, strikes = () => (peal.z - peal.a + 1) * 5, bellOf = k => ROWS[piece[peal.a + (k / 5 | 0)]][k % 5];
  const second = () => speed * (5 + GAP / 2) / 60;                           // beats in a second
  const kick = (b, hoop) => { if (!reduced) push[b] = push[b] < 0 ? -2.8 : 2.8; if (hoop) { if (reduced) hoops.length = 0; hoops.push({ b, age: 0 }); } };
  const ringing = dt => { const s = peal.s, live = s && s.ctx.state === 'running', now = live ? s.now : 0;
    if (s && !live && (peal.wait += dt) < .5) return;                        // give the sound half a second to wake up, then go on without it
    peal.still = live && now === peal.clock ? peal.still + dt : 0;           // the clock of the sound leads, unless it jumps or stands still
    peal.t += (live && peal.clock && now - peal.clock < .3 && peal.still < .3 ? now - peal.clock : dt) * second(); peal.clock = now;
    for (; peal.next < strikes() && beat(peal.next) < peal.t + .2 * second(); peal.next++) if (live) s.bell(TUNE[bellOf(peal.next)], now + Math.max(0, beat(peal.next) - peal.t) / second(), .17);
    peal.seen = peal.t - Math.min(.25, s?.ctx.outputLatency || 0) * second();  // draw what is heard now, also with slow headphones
    for (; peal.shown < strikes() && beat(peal.shown) <= peal.seen; peal.shown++) { const k = peal.shown, i = peal.a + (k / 5 | 0), b = bellOf(k);
      if (k % 5 === 0) { end = i; lamps(); if (peal.all && (i === 3 || equal && i && i < 120 && i % 24 === 0)) say(words()); }
      struck = k % 5 + 1; kick(b, true); from[b] = to[b]; if (i < peal.z) { to[b] = PLACE[piece[i + 1]][b]; since[b] = beat(k) + .6; } }
    if (peal.shown === strikes() && peal.seen > beat(peal.shown - 1) + 1.3) finish(); };
  const frame = (t, dt) => {
    if (peal) ringing(dt);
    if (greet >= 0) { const b = greet | 0; greet += dt * 7; if (b < 5 && (greet | 0) > b) kick(b); if (greet > 6) greet = -1; }
    paper = reduced || Math.abs(end - paper) < .002 ? end : paper + (end - paper) * (1 - Math.exp(-dt * 13));
    let calm = !peal && greet < 0 && paper === end;
    for (const b of ALL) { push[b] -= (angle[b] * 42 + push[b] * 1.6) * dt; angle[b] += push[b] * dt; if (Math.abs(angle[b]) + Math.abs(push[b]) > .02) calm = false; else if (!peal) angle[b] = push[b] = 0; }
    for (const o of hoops) o.age += dt;
    while (hoops[0]?.age > .5) hoops.shift();
    if (warn && (warn.age += dt) > 2.5) warn = null;
    if (party >= 0 && (party += dt / 1.4) > 1.1) party = -1;
    pic.redraw(); if (calm && !hoops.length && !warn && party < 0) { stop(); stop = null; }
  };
  const run = () => { stop ||= loop(frame); };
  const ring = (a, z, lead) => { for (const b of ALL) { from[b] = glide(b)[0]; to[b] = PLACE[piece[a]][b]; since[b] = 0; }
    peal = { a, z, all: a === 0, s: sound(), lead: lead * second(), wait: 0, still: 0, clock: 0, t: 0, seen: 0, next: 0, shown: 0 }; end = a; struck = 0; warn = null; party = -1; paint(); run(); };
  const halt = () => { peal = null; struck = 5; };
  const finish = () => { const s = peal.s?.ctx.state === 'running' ? peal.s : null; halt(); heard = true; paint(); if (!closed()) return; if (own) best = Math.max(best, end); if (!reduced) party = 0;
    for (const b of ALL) { if (b % 2 === 0) s?.bell(TUNE[b], s.now + .03, .14); kick(b, b % 2 === 0); } };  // home: bells 1, 3 and 5 together make a chord

  /* ---------- the words ---------- */
  const line = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }); let said = '';
  const say = text => { if (text !== said) line.replaceChildren(...(said = text).split('**').map((t, i) => i % 2 ? el('b', {}, t) : t)); };
  const away = k => { const far = home(new Set(piece.slice(1, k + 1))); return 1 + Math.min(...NEXT[piece[k]].map(v => far[v])); };  // steps home from row k
  const words = () => { const n = piece.length - 1, count = `**${fmt(loops[n] || 0)}**`, off = `**${n} rows**, ${n === 120 ? 'every order once. No piece can be longer.' : `off the chart: our count ends at ${last} rows.`}`;
    if (peal?.all) return end < 3 ? '“Look to! Treble’s going. She’s gone!” The treble is bell 1, the smallest.' : equal && end >= 24 ? `Part **${Math.min(5, 1 + (end / 24 | 0))}** of 5: the same 24 changes, but the bells have swapped roles.` : 'Watch the gold tile below: it shows how the bells cross next.';
    if (end < n) return `Stopped at row **${end}** of ${n}. Ring again, or ${end ? 'find your own way home' : 'tap a tile to go your own way'}.`;
    if (closed() && peal) return 'Here comes **12345** again …';
    if (closed() && own) return `${best && n > best ? 'New record!' : 'That’s all!'} ${n > last ? off : `One of ${n < 4 ? 'only ' : ''}${count} pieces with ${n} rows.${n > 22 ? '' : ` Can you reach ${n < 10 ? 10 : n < 20 ? 20 : 30}?`}`}`;
    if (closed() && heard && equal) return `That’s all **120**! One of **${fmt(five.total)}** ways to do it in five equal parts.`;
    if (closed() && heard) return `That’s all! ${n > last ? off : n > known ? `One of ${count} that long, counted for this present.` : `One of ${count} pieces with ${n} rows. Make your own, or try **all 120**!`}`;
    if (equal) return '**All 120 rows** from one ring of 24 changes, rung five times. Press **Ring**.';
    if (!own) return OLD[n] ? OLD[n][1] : `**${n} rows**, invented this moment: one of ${count} that long.`;
    if (!end) return 'Your turn! Tap a tile to ring that row next. Find your way back to **12345**.';
    const d = away(end), was = away(end - 1);
    return d === Infinity ? '**No way home from here:** every road is used up. Take back a few rows.'
      : end === 1 ? 'Row **1**. The gold tile goes straight home. Or take a longer way round!'
      : d === 1 ? `Row **${end}**. The gold tile takes you home.`
      : `Row **${end}**${d < was ? ', warmer: home is' : d > was ? ', colder: home is' : ': home is still'} **${d}** steps away.`; };

  /* ---------- the buttons ---------- */
  // seven tiles: each shows how the threads can cross, and the row that comes out of it
  const lamps = () => { const at = piece[end], rung = piece.slice(0, end + 1), d = Math.min(3, devicePixelRatio || 1);
    tiles.forEach((tile, c) => { const v = NEXT[at][c], off = !peal?.all && !closed() && v !== 0 && rung.includes(v), art = tile.firstChild, g = art.getContext('2d'), X = k => 4.6 + k * 8.7;
      tile.setAttribute('aria-disabled', off); tile.style.opacity = off ? .38 : 1; tile.className = (peal?.all ? v === piece[end + 1] : v === 0) ? 'gold' : '';
      art.width = 44 * d; art.height = 40 * d; g.scale(d, d); g.lineCap = 'round'; g.textAlign = 'center'; g.font = '700 13px Schibsted Grotesk, sans-serif';
      for (const b of [...ALL].sort((p, q) => (p === mine) - (q === mine))) { const p = PLACE[at][b], q = PLACE[v][b]; g.strokeStyle = g.fillStyle = b === mine ? Stitch.THREAD.B : C.ink; g.lineWidth = b === mine ? 4.4 : 2.4;
        g.globalAlpha = b === mine || p !== q ? 1 : .35; g.beginPath(); g.moveTo(X(p), 3); g.lineTo(X(q), 21); g.stroke(); g.globalAlpha = 1; g.fillText(b + 1, X(q), 37); } }); };
  const paint = () => { go.textContent = peal?.all ? 'Stop' : 'Ring'; undo.disabled = !end || !!peal?.all; lamps(); say(words()); pic.redraw(); };
  const make = rows => { piece = yours = rows; own = true; equal = false; heard = false; warn = null; party = -1; size.set(0); };  // from now on it is your own piece
  const tap = c => { if (peal && !peal.all && closed() && peal.t < .6 * second()) return;  // a double tap must not throw away the piece that came home a moment ago
    halt(); if (closed()) { make([0]); end = paper = 0; }                    // the last piece is finished: begin a new one
    const v = NEXT[piece[end]][c], i = v ? piece.slice(0, end + 1).indexOf(v) : -1;
    if (i > 0) { paint(); warn = { i, age: 0 }; say(`No row twice! **${NAME[v]}** has been rung already, as row ${i}.`); run(); return; }
    make([...piece.slice(0, end + 1), v]); ring(end + 1, end + 1, .17); };
  const load = n => { halt(); own = !n; heard = false; warn = null; party = -1; equal = n === 120; const rings = five.rule_abiding_patterns, w = changes(rings[rand() * rings.length | 0]);
    piece = !n ? yours : equal ? rowsOf([...w, ...w, ...w, ...w, ...w]) : OLD[n] ? rowsOf(OLD[n][0]) : wander(n, rand); end = piece.length - 1; paper = Math.max(0, end - 12); paint(); run(); };
  const tiles = WAYS.map((w, c) => el('button', { type: 'button', style: 'padding:6px 0;display:grid;place-items:center', 'aria-label': 'Swap places ' + w.map(k => `${k + 1} and ${k + 2}`).join(', and '), onclick: () => tap(c) },
    el('canvas', { 'aria-hidden': 'true', style: 'width:44px;height:40px' })));
  const go = button('Ring', () => { const on = peal?.all; halt(); if (on) { paint(); return; } paper = 0; ring(0, piece.length - 1, .55); }, 'gold');
  const undo = button('Undo', () => { halt(); make(piece.slice(0, end)); end--; paint(); run(); });
  const size = stepper('rows', [0, ...new Set([10, last, 40, 60, 120])].sort((a, b) => a - b), 1, load, n => n === 120 ? 'all 120' : n ? n + ' rows' : 'Yours');
  const pace = slider('Speed', 20, 90, speed, v => { speed = v; }, v => v + ' rows a minute'); pace.style.cssText = 'display:flex;align-items:center;gap:14px'; pace.firstChild.style.flex = 'none';
  pic.el.addEventListener('click', e => { const [x, y] = pic.at(e), { left, cell, x0, cw, crown, base, step } = box, p = Math.floor((x - x0) / cw), low = y > crown - 10;
    if (x >= left - 4) { const q = Math.floor((y - 3) / cell), s = Math.max(0, Math.min(4, Math.floor((x - left) / cell))) * 24 + q, r = equal ? piece[s] : s, i = piece.slice(0, end + 1).indexOf(r);
      if (q >= 0 && q < 24 && !peal) say(`That stitch is the order **${NAME[r]}**. ${i < 0 ? 'It has not been rung yet.' : i ? `It was row ${i}.` : 'Every piece starts there.'}`); return; }
    if (p < 0 || p > 4) return; mine = ROWS[piece[low ? end : Math.max(0, Math.min(end, Math.round(paper - (base - y) / step)))]][p];  // follow this bell from now on
    if (low && !peal) { const s = sound(); s?.bell(TUNE[mine], s.now, .18); kick(mine, true); run(); } lamps(); pic.redraw(); });
  root.append(line, pic.el, el('div', { role: 'group', 'aria-label': 'Rows that can come next', style: 'display:grid;grid-template-columns:repeat(7,1fr);gap:3px' }, ...tiles), btns(go, undo, size.lastChild), pace,
    el('p', { class: 'dim' }, 'Tap a bell to follow its line. Every stitch on the right is one order of the five bells: gold ones have been rung. No sound? Check the silent switch.'));
  load(10); document.fonts?.ready.then(() => { lamps(); pic.redraw(); });
  const eye = new IntersectionObserver(e => { if (!e[0].isIntersecting) return; eye.disconnect(); if (!peal && !reduced) { greet = 0; run(); } }, { threshold: .7 }); eye.observe(pic.el);  // the bells nod when you find them
  return () => { halt(); stop?.(); stop = null; eye.disconnect(); pic.stop(); };
};

Checks['05'] = async (data, say, kit) => {
  const { fmt, wait } = kit, { loops, paths, known, pieces, parts, five, six, changes } = read(data), last = loops.length - 1, all = ROWS.map((_, r) => r), begun = performance.now(); let t = begun;
  const early = s => performance.now() - begun < s * 1000;                   // slow phones leave out a few of the longer recounts
  const rest = async () => { if (performance.now() - t > 40) { await wait(0); t = performance.now(); } };   // let the page breathe
  const same = (text, ok) => say(`${text} ${ok ? 'The same as in our list.' : 'Our list says something else!'}`, ok);

  // 1. the rule itself, without our list of 7 changes: compare every order with every other
  const near = (p, q) => p !== q && ROWS[p].every((b, i) => Math.abs(i - PLACE[q][b]) < 2);
  await say('Five bells have 120 orders. If no bell may move more than one place, exactly 7 orders can follow each of them.', all.length === 120 && all.every(p => all.filter(q => near(p, q)).length === 7 && NEXT[p].every(q => near(p, q))));

  const fair = (p, n) => p.length === n + 1 && p[0] === 0 && p[n] === 0 && new Set(p).size === n && p.every((r, i) => !i || near(p[i - 1], r));
  // 2. FIVE EQUAL PARTS. After one part the bells have changed names: bell b now does what another bell did before. Rows that differ only by
  //    such a change of names g become one town, so the map of 120 rows shrinks to 24 towns (20 for six parts), and a part visits every town once.
  //    glue(g)[town][change] = [the next town, how many times the names have turned]
  const glue = g => { const town = [], turn = [], first = []; for (const r of all) if (town[r] === undefined) { let q = r, k = 0; do { town[q] = first.length; turn[q] = k++; q = ID.get(ROWS[q].map(b => g[b]).join('')); } while (q !== r); first.push(r); }
    return first.map(r => NEXT[r].map(v => [town[v], turn[v]])); };
  const gcd = (a, b) => b ? gcd(b, a % b) : a, names = s => [...s].map(x => x - 1), maps = five.groups.map(g => glue(names(g)));
  // the old wish: no bell in one place for more than two rows running. So a place left alone by one change must not be left alone by the next
  const alone = WAYS.map(w => [0, 1, 2, 3, 4].filter(p => !w.some(k => p === k || p === k + 1))), after = alone.map(a => all.slice(0, 7).filter(d => !alone[d].some(p => a.includes(p))));
  const tidy = w => w.every((c, i) => after[c].includes(w[(i + 1) % w.length])), rings = five.rule_abiding_patterns.map(changes), starts = new Set(); let whole5 = true;
  for (const w of rings) { whole5 &&= w.length === 24 && fair(rowsOf([...w, ...w, ...w, ...w, ...w]), 120) && tidy(w); await rest();
    for (const x of [w, [...w].reverse()]) for (let i = 0; i < x.length; i++) starts.add([...x.slice(i), ...x.slice(0, i)].join('')); }
  await say(`${rings.length} rings of 24 changes are in our file. Rung five times, each gives all 120 rows, none twice, and ends at 12345. And no bell stays in one place for more than two rows.`, whole5);
  const search = async (map, p) => { const found = [], way = []; const go = (v, free, a) => { for (const c of way.length ? after[way[way.length - 1]] : after.keys()) { const [t, k] = map[v][c];
      if (t === 0) { if (!free && gcd((a + k) % p, p) === 1 && after[c].includes(way[0])) found.push([...way, c].join('')); } else if (free >> t & 1) { way.push(c); go(t, free ^ 1 << t, a + k); way.pop(); } } };
    for (const c of after.keys()) { const [t, k] = map[0][c]; way.push(c); go(t, (1 << map.length) - 2 ^ 1 << t, k); way.pop(); await rest(); } return found; };
  let hits = 0, listed = true; for (const map of maps) { const f = await search(map, 5); hits += f.length; listed &&= f.every(w => starts.has(w)); }
  listed &&= hits === starts.size && hits === +five.rule_abiding;
  await say(`We looked for all rings with this good manner on the small map of 24 towns: ${fmt(hits)}, counting every start and both directions.${listed ? ` They are the ${rings.length} rings of the file and no others.` : ' That is not what the file says!'}`, listed);

  //    tours(map, p, begin) = all rings that begin with these changes, with or without manners. Each is cut in the middle:
  //    ways[(set of towns seen, last town) and turn of the names], for the half after the beginning and for the half that comes home
  const tours = async (map, p, begin = []) => { let at = 0, turn = 0; const seen = new Set([0]); for (const c of begin) { const [t, k] = map[at][c]; if (seen.has(t)) return 0; seen.add(t); at = t; turn += k; }
    const free = map.map((_, t) => t).filter(t => !seen.has(t)), m = free.length, full = 1 << m, size = new Uint8Array(full), slot = new Int32Array(full), many = Array(m + 1).fill(0);
    for (let s = 0; s < full; s++) { size[s] = size[s >> 1] + (s & 1); slot[s] = many[size[s]]++; }
    const roads = t => map[t].flatMap(([u, k]) => free.includes(u) ? [free.indexOf(u), k] : []), out = free.map(roads);
    const half = async (from, steps) => { let ways = new Uint32Array(many[1] * m * p); const r = roads(from); for (let e = 0; e < r.length; e += 2) ways[(slot[1 << r[e]] * m + r[e]) * p + r[e + 1]]++;
      for (let n = 1; n < steps; n++) { const next = new Uint32Array(many[n + 1] * m * p);
        for (let s = 0; s < full; s++) { if (!(s & 4095)) await rest(); if (size[s] !== n) continue;
          for (let v = 0; v < m; v++) if (s >> v & 1) { const i = (slot[s] * m + v) * p, r = out[v];
            for (let e = 0; e < r.length; e += 2) { const t = r[e]; if (s >> t & 1) continue; const j = (slot[s | 1 << t] * m + t) * p; for (let a = 0, b = r[e + 1]; a < p; a++) { next[j + b] += ways[i + a]; if (++b === p) b = 0; } } } }
        ways = next; } return ways; };                                       // no overflow: 10 steps have at most 7^10 ways
    const h = m + 1 >> 1, A = await half(at, h), B = at ? await half(0, m - h + 1) : A; let sum = 0;
    for (let s = 0; s < full; s++) { if (!(s & 4095)) await rest(); if (size[s] === h) for (let v = 0; v < m; v++) if (s >> v & 1) { const i = (slot[s] * m + v) * p, j = (slot[full - 1 ^ s | 1 << v] * m + v) * p;
      for (let a = 0; a < p; a++) if (A[i + a]) for (let b = 0; b < p; b++) if (gcd((turn + a - b + p) % p, p) === 1) sum += A[i + a] * B[j + b]; } }
    return sum; };
  const begins = Object.entries(five.begin4), adds = begins.reduce((s, [, x]) => s + BigInt(x), 0n) === BigInt(five.total);
  await say(`With or without manners there are ${fmt(five.total)} ways. Our list sorts them by their first four changes into ${fmt(begins.length)} parts, and the parts ${adds ? 'add up' : 'do not add up'}.`, adds);
  const pieceOf = Object.entries(five.probe.by_group), [turned, listedAs] = pieceOf[0], again5 = await tours(glue(names(turned)), 5, changes(five.probe.begin));
  await same(`A piece of one of these parts, counted again from nothing: ${fmt(again5)} ways begin with the first four changes of Plain Hunt and have ${turned} or a further turn of it after one part.`,
    again5 === +listedAs && pieceOf.reduce((s, [, x]) => s + +x, 0) === +five.begin4[five.probe.begin] && changes(five.probe.begin).join('') === OLD[10][0].slice(0, 4));
  // the whole number by luck: walk at random to towns not yet seen. Every trip that comes home stands for as many as there were roads to choose from
  const rand = kit.rng(Date.now()), pick = new Int8Array(7), hope = async (map, p, tries) => { let sum = 0, squares = 0;
    for (let i = 0; i < tries; i++) { let v = 0, free = (1 << map.length) - 2, turn = 0, worth = 1;
      while (free && worth) { const road = map[v]; let k = 0; for (let c = 0; c < 7; c++) if (free >> road[c][0] & 1) pick[k++] = c; worth *= k; if (k) { const to = road[pick[rand() * k | 0]]; v = to[0]; turn += to[1]; free ^= 1 << v; } }
      if (worth) worth *= map[v].filter(([t, k]) => t === 0 && gcd((turn + k) % p, p) === 1).length;
      sum += worth; squares += worth * worth; if (!(i & 1023)) await rest(); }
    const mean = sum / tries; return [mean, Math.sqrt((squares / tries - mean * mean) / tries)]; };
  const big = x => x < 1e12 ? `${(x / 1e9).toFixed(x < 1e11 ? 1 : 0)} billion` : `${(x / 1e12).toFixed(x < 1e13 ? 2 : x < 1e14 ? 1 : 0)} trillion`, fits = (m, e, x) => Math.abs(m - x) < 5 * e;
  const [m5, e5] = (await hope(maps[0], 5, 200000)).map(x => x * maps.length), by24 = BigInt(five.total) % 24n === 0n;  // the 6 groups of names count the same: they differ only in the names
  await say(`The whole number ${fmt(five.total)}: 200,000 random tries point to ${big(m5)}, give or take ${Math.ceil(500 * e5 / m5)}%${fits(m5, e5, +five.total) ? '' : ': that does not fit'}. A ring can start at any of its 24 changes, so the number must divide by 24, and it does${by24 ? '' : ' not'}.`, fits(m5, e5, +five.total) && by24);
  if (early(5)) { const sixth = await tours(glue([1, 0, 3, 4, 2]), 6) * 10;  // there are 10 such groups of names
    await same(`Six equal parts of 20 changes, this time counted completely: ${fmt(sixth)} ways.`, sixth === +six.total); }

  // 3. pieces of any length: every step allowed, no row twice, home at the end
  const famous = Object.entries(OLD), ours = pieces.map(p => [...p.map(r => ID.get([...r].map(x => x - 1).join(''))), 0]);
  await say(`The ${famous.length} famous pieces of this toy and the ${ours.length} pieces in our file: every step is allowed, no row comes twice, and each ends at 12345.`, famous.every(([n, o]) => fair(rowsOf(o[0]), +n)) && ours.every((p, i) => fair(p, pieces[i].length)));

  // 3. walk through every piece of up to 10 rows, one by one
  const home10 = Array(11).fill(0), open10 = Array(11).fill(0), used = new Uint8Array(120); used[0] = home10[1] = 1;
  const dash = (v, n) => { open10[n]++; for (const w of NEXT[v]) if (w === 0) home10[n]++; else if (n < 10 && !used[w]) { used[w] = 1; dash(w, n + 1); used[w] = 0; } };
  open10[1] = 1; for (const a of NEXT[0]) { used[a] = 1; open10[2]++; home10[2]++; for (const b of NEXT[a]) if (!used[b]) { used[b] = 1; dash(b, 3); used[b] = 0; await rest(); } used[a] = 0; }
  await same(`Every piece of up to 10 rows, walked one by one: ${home10.slice(2).map(fmt).join(', ')}.`, home10.every((x, n) => x === +loops[n]) && open10.every((x, n) => x === +paths[n]));

  // 4. longer pieces are cut in the middle: two halves from rounds to the same far row x that have no other row in common.
  //    halves(x, s) = the rows in between, for every way from rounds to x in s changes, one after the other
  const halves = async (x, s) => { const far = home(new Set(), x), way = [], out = [], open = (w, k) => !used[w] && w !== x && far[w] < s - k;
    const go = (v, k) => { if (k === s - 1) { if (far[v] === 1) out.push(...way); return; } for (const w of NEXT[v]) if (open(w, k)) { used[w] = 1; way[k] = w; go(w, k + 1); used[w] = 0; } };
    for (const a of NEXT[0]) if (open(a, 0)) { used[a] = 1; way[0] = a; for (const b of NEXT[a]) if (open(b, 1)) { used[b] = 1; way[1] = b; go(b, 2); used[b] = 0; await rest(); } used[a] = 0; }
    return out; };
  // For every row keep a line of bits: which halves b pass through it? The lines of all rows of one half a, laid over each other, show the clashes.
  const apart = async (x, sa, sb) => { const A = await halves(x, sa), B = await halves(x, sb), la = sa - 1, lb = sb - 1, na = A.length / la, nb = B.length / lb, W = nb + 31 >> 5, line = new Int32Array(120 * W), over = new Int32Array(W); let clash = 0;
    for (let j = 0; j < nb; j++) for (let i = 0; i < lb; i++) line[B[j * lb + i] * W + (j >> 5)] |= 1 << (j & 31);
    for (let a = 0; a < na; a++) { over.fill(0);
      for (let i = 0; i < la; i += 2) { const p = A[a * la + i] * W, q = A[a * la + Math.min(i + 1, la - 1)] * W; for (let w = 0; w < W; w++) over[w] |= line[p + w] | line[q + w]; }
      for (let w = 0; w < W; w++) { let y = over[w]; y -= y >>> 1 & 0x55555555; y = (y & 0x33333333) + (y >>> 2 & 0x33333333); clash += Math.imul(y + (y >>> 4) & 0x0f0f0f0f, 0x01010101) >>> 24; } if (!(a & 63)) await rest(); }
    return na * nb - clash; };
  // by symmetry (read backwards, mirrored) 44 of the 119 far rows are enough; share(x) = how many rows x stands for
  const undo = r => ID.get(PLACE[r].join('')), mirror = r => ID.get([...ROWS[r]].reverse().map(b => 4 - b).join('')), twins = r => new Set([r, undo(r), mirror(r), mirror(undo(r))]), share = r => twins(r).size, far = all.filter(r => r && Math.min(...twins(r)) === r);
  let sure = 10, bag = [];
  for (let n = 11; n < 15 || n === 15 && early(6); n++) { let sum = 0; for (const x of far) { sum += share(x) * await apart(x, n >> 1, n - (n >> 1)); await rest(); }
    bag.push(sum); if (n >= 14) { await same(`${n > 14 ? n : '11 to 14'} rows, cut in the middle and counted again: ${bag.map(fmt).join(', ')}.`, bag.every((s, i) => s === +loops[n - bag.length + 1 + i])); bag = []; } sure = n; }

  // 5. the new counts of pieces come in parts, one for each kind of row in the middle: add the parts up, and count one part again
  const fresh = all.slice(known + 1, last + 1), at = parts.first_n, split = fresh.filter(n => parts.table[far[0]][n - at]), sum = n => far.reduce((s, x) => s + BigInt(share(x)) * BigInt(parts.table[x][n - at]), 0n);
  const whole = split.length > 0 && far.every(x => NAME[x] === parts.row[x]) && split.every(n => sum(n) === BigInt(loops[n]));
  await say(`The counts for ${split[0]} to ${split[split.length - 1]} rows are new. Each was put together from ${far.length} parts, one for every kind of row that can stand in the middle. The parts add up${whole ? '.' : ' to something else!'}`, whole);
  if (early(7)) { const small = far.reduce((a, b) => +parts.table[b][0] < +parts.table[a][0] ? b : a), again = await apart(small, at >> 1, at - (at >> 1));
    await same(`One of these parts, counted again from nothing: ${fmt(again)} pieces of ${at} rows have ${NAME[small]} in the middle.`, again === +parts.table[small][0]); }

  // 6. all the rest: glue short random walks together, see how often a true piece comes out, and estimate the count from that
  const short = {}, mark = new Int32Array(120); let round = 0;
  const strolls = s => { if (short[s]) return short[s]; const o = { any: [], to: all.map(() => []) }, way = [];
    const go = v => { if (way.length === s) { o.any.push([...way]); o.to[v].push([...way]); return; } NEXT[v].forEach((w, c) => { if (!used[w]) { used[w] = 1; way.push(c); go(w); way.pop(); used[w] = 0; } }); }; go(0); return short[s] = o; };
  const guess = async (steps, back, tries) => { const k = Math.ceil(steps / 5), walks = Array.from({ length: k }, (_, i) => strolls(Math.floor((steps + i) / k))); let sum = 0, squares = 0;
    for (let i = 0; i < tries; i++) { let v = 0, worth = 1; mark[0] = ++round;
      for (let j = 0; j < k && worth; j++) { const end = back && j === k - 1, list = end ? walks[j].to[undo(v)] : walks[j].any; worth *= list.length; if (!worth) break;
        const s = list[rand() * list.length | 0]; for (let c = 0; c < s.length; c++) { v = NEXT[v][s[c]]; if (mark[v] === round && !(end && c === s.length - 1)) { worth = 0; break; } mark[v] = round; } }
      sum += worth; squares += worth * worth; if (!(i & 4095)) await rest(); }
    const mean = sum / tries; return [mean, Math.sqrt((squares / tries - mean * mean) / tries)]; };
  for (const n of fresh) { const [m, e] = await guess(n, true, 200000), ok = fits(m, e, +loops[n]), q = n / gcd(n, 60), d = q % 2 ? 2 * q : q, divides = BigInt(loops[n]) % BigInt(d) === 0n;
    // a round trip can start at any of its rows and be rung backwards: so the count is even, and 60 times the count can be shared out among n rows
    await say(`${n} rows: our count is ${fmt(loops[n])}. 200,000 random tries point to ${big(m)}, give or take ${Math.ceil(500 * e / m)}%${ok ? '' : ': that does not fit'}.${d > 2 ? ` By symmetry the count must divide by ${d}, and it does${divides ? '' : ' not'}.` : ''}`, ok && divides); }
  const long = all.slice(known + 1, paths.length); let fine = true; for (const n of long) { const [m, e] = await guess(n - 1, false, 50000); fine &&= fits(m, e, +paths[n]); }
  await say(`Pieces that do not come home, ${long[0]} to ${long[long.length - 1]} rows: the random tries ${fine ? 'fit these counts as well' : 'do not fit these counts'}.`, fine);
  await say(`Not proved here: all of ${fmt(five.total)} and the full counts for more than ${sure} rows. That would take this device too long. How they were found is told in the folder of this present, days/05-rings.`);
};
}
