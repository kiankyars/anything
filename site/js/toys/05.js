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
// paths[n] = the same without coming home; up to n = known they are in the encyclopedia; parts = loops[n] split by the row in the middle.
const read = d => ({ loops: ['0', ...d.counts.closed], paths: ['0', ...d.counts.open], known: d.counts.known_terms,
  pieces: d.touches.map(t => t.list.split(' ')), parts: d.closed_by_halfway_row,
  five: d.five_parts, named: d.five_parts.named_rings.rings,                // all 120 rows from one ring of 24 changes, rung 5 times; 112 of them have names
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
  const { C, el, button, choice, slider, canvas, loop, sound, fmt, reduced } = kit, { loops, known, five, named, changes } = read(data), last = loops.length - 1;
  const TUNE = [3 / 2, 4 / 3, 5 / 4, 9 / 8, 1].map(r => r * 392), GAP = .9;  // so fa mi re do, in pure tuning; GAP = the breath ringers leave before every second row
  const ALL = [0, 1, 2, 3, 4], bells = ALL.map(bell), clapper = Stitch.sprite(['KKK', 'KKK', '.K.'], 14), stitch = hex => Stitch.sprite(['x'], 40, { x: hex });
  const gold = stitch(C.gold), white = stitch(C.white), bare = stitch(C.light), rand = kit.rng(Date.now());
  // equal = five equal parts: one ring of 24 changes, rung five times
  // piece = the rows, piece[end] = the row in which the bells stand now, mine = the bell with the blue line
  // title = the name that ringers gave to this ring, if they have one
  let piece = [0], end = 0, title = '', own = false, yours = [0], best = 0, mine = 0, speed = 48, heard = false, equal = false;
  // peal = the ringing that is going on; struck = how many bells of the last row have sounded; paper = the row at the foot of the list, while it scrolls
  let peal = null, stop = null, struck = 5, paper = 0, party = -1, greet = -1, warn = null;
  const from = [...ALL], to = [...ALL], since = [0, 0, 0, 0, 0], angle = [0, 0, 0, 0, 0], push = [0, 0, 0, 0, 0], hoops = [];
  const closed = () => end > 0 && piece[end] === 0;
  // where bell b hangs right now: [place 0..4 with fractions, a little up or down while it passes another bell]
  const glide = b => { if (!peal || reduced) return [PLACE[piece[end]][b], 0];
    const t = Math.max(0, Math.min(1, (peal.seen - since[b]) / (since[b] ? 2 : peal.lead))), way = to[b] - from[b]; return [from[b] + way * t * t * (3 - 2 * t), Math.sin(Math.PI * t) * Math.sign(way)]; };

  /* ---------- the picture: five threads, plaited by the changes, and the bells on their ends ---------- */
  // it is 16 pixels wider on both sides than the rest, so that the outer bells have room to swing
  let box = {};
  const pic = canvas(w => Math.min(384, Math.max(336, w * .975 - 31)), (g, w, h) => {
    if (w < 150) return;                                                     // no room for five bells: the page is being turned or measured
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
  const words = () => { const n = piece.length - 1, count = `**${fmt(loops[n] || 0)}**`, off = `**${n} rows**, ${n === 120 ? 'every order once. No piece can be longer.' : `off the chart: my count ends at ${last} rows.`}`;
    if (peal?.all) return end < 3 ? '“Look to! Treble’s going. She’s gone!” The treble is bell 1, the smallest.' : equal && end >= 24 ? `Part **${Math.min(5, 1 + (end / 24 | 0))}** of 5: the same 24 changes, but the bells have swapped roles.`
      : equal ? `Part **1** of 5. ${title ? `Ringers call this pattern **${title}**.` : 'This pattern has no name in the ringers’ library.'}` : 'Watch the gold tile below: it shows how the bells cross next.';
    if (end < n) return `Stopped at row **${end}** of ${n}. Ring again, or ${end ? 'find your own way home' : 'tap a tile to go your own way'}.`;
    if (closed() && peal) return 'Here comes **12345** again …';
    if (closed() && own) return `${best && n > best ? 'New record!' : 'That’s all!'} ${n > last ? off : `One of ${n < 4 ? 'only ' : ''}${count} pieces with ${n} rows.${n > 22 ? '' : ` Can you reach ${n < 10 ? 10 : n < 20 ? 20 : 30}?`}`}`;
    if (closed() && heard && equal) return `That’s all **120**! One of **${fmt(five.total)}** ways to do it in five equal parts.`;
    if (closed() && heard) return `That’s all! ${n > last ? off : n > known ? `One of ${count} that long, counted for this present.` : `One of ${count} pieces with ${n} rows. Make your own, or try **all 120**!`}`;
    if (equal) return `**All 120 rows**: the same 24 changes, five times. One of **${fmt(five.total)}** ways.`;
    if (!own) return OLD[n] ? OLD[n][1] : `**${n} rows**, invented this moment: one of ${count} that long.`;
    if (!end) return 'Your turn! Tap a tile to ring that row next. Find your way back to **12345**.';
    const d = away(end), was = away(end - 1);
    return d === Infinity ? '**No way home from here:** all roads back are used up. Undo a few rows.'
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
  const make = rows => { piece = yours = rows; own = true; equal = false; heard = false; warn = null; party = -1; size.set(5); };  // from now on it is your own piece
  const tap = c => { if (peal && !peal.all && closed() && peal.t < .6 * second()) return;  // a double tap must not throw away the piece that came home a moment ago
    halt(); if (closed()) { make([0]); end = paper = 0; }                    // the last piece is finished: begin a new one
    const v = NEXT[piece[end]][c], i = v ? piece.slice(0, end + 1).indexOf(v) : -1;
    if (i > 0) { paint(); warn = { i, age: 0 }; say(`No row twice! **${NAME[v]}** has been rung already, as row ${i}.`); run(); return; }
    make([...piece.slice(0, end + 1), v]); ring(end + 1, end + 1, .17); };
  const load = n => { halt(); own = !n; heard = false; warn = null; party = -1; equal = n === 120; const any = list => list[rand() * list.length | 0], known5 = rand() < .6 && any(named.filter(r => r.name.length < 31)), w = changes(known5 ? known5.block : any(five.random_examples)); title = known5 ? known5.name : '';
    piece = !n ? yours : equal ? rowsOf([...w, ...w, ...w, ...w, ...w]) : OLD[n] ? rowsOf(OLD[n][0]) : wander(n, rand); end = piece.length - 1; paper = Math.max(0, end - 12); paint(); run(); };
  const tiles = WAYS.map((w, c) => el('button', { type: 'button', style: 'padding:6px 0;display:grid;place-items:center', 'aria-label': 'Swap places ' + w.map(k => `${k + 1} and ${k + 2}`).join(', and '), onclick: () => tap(c) },
    el('canvas', { 'aria-hidden': 'true', style: 'width:44px;height:40px' })));
  const go = button('Ring', () => { const on = peal?.all; halt(); if (on) { paint(); return; } paper = 0; ring(0, piece.length - 1, .55); }, 'gold');
  const undo = button('Undo', () => { halt(); make(piece.slice(0, end)); end--; paint(); run(); });
  const size = choice(['10 rows', last, '40', '60', 'all 120', 'yours'], 0, i => load([10, last, 40, 60, 120, 0][i])); size.style.cssText = 'flex-wrap:nowrap;gap:5px';
  for (const b of size.children) b.style.cssText = 'flex:1 1 auto;padding:9px 3px;min-width:clamp(28px,calc((100vw - 230px)/3),44px)';
  const pace = slider('Speed', 20, 120, speed, v => { speed = v; }, () => ''); pace.style.cssText = 'display:flex;align-items:center;gap:8px;flex:1 1 0;margin-left:4px'; pace.firstChild.style.flex = 'none';
  pic.el.addEventListener('click', e => { const [x, y] = pic.at(e), { left, cell, x0, cw, crown, base, step } = box, p = Math.floor((x - x0) / cw), low = y > crown - 10;
    if (x >= left - 4) { const q = Math.floor((y - 3) / cell), s = Math.max(0, Math.min(4, Math.floor((x - left) / cell))) * 24 + q, r = equal ? piece[s] : s, i = piece.slice(0, end + 1).indexOf(r);
      if (q >= 0 && q < 24 && !peal) say(`That stitch is the order **${NAME[r]}**. ${i < 0 ? 'It has not been rung yet.' : i ? `It was row ${i}.` : 'Every piece starts there.'}`); return; }
    if (p < 0 || p > 4) return; mine = ROWS[piece[low ? end : Math.max(0, Math.min(end, Math.round(paper - (base - y) / step)))]][p];  // follow this bell from now on
    if (low && !peal) { const s = sound(); s?.bell(TUNE[mine], s.now, .18); kick(mine, true); run(); } lamps(); pic.redraw(); });
  root.append(line, pic.el, el('div', { role: 'group', 'aria-label': 'Rows that can come next', style: 'display:grid;grid-template-columns:repeat(7,1fr);gap:3px' }, ...tiles), el('div', { class: 'btns', style: 'flex-wrap:nowrap' }, go, undo, pace), size,
    el('p', { class: 'dim' }, 'Tap a bell to follow it. Each stitch on the right is one order of the five bells, gold once it has been rung. Tap 24 or all 120 again for another.'));
  load(10); document.fonts?.ready.then(() => { lamps(); pic.redraw(); });
  const eye = new IntersectionObserver(e => { if (!e[0].isIntersecting) return; eye.disconnect(); if (!peal && !reduced) { greet = 0; run(); } }, { threshold: .7 }); eye.observe(pic.el);  // the bells nod when you find them
  return () => { halt(); stop?.(); stop = null; eye.disconnect(); pic.stop(); };
};

Checks['05'] = async (data, say, kit) => {
  const { fmt, wait } = kit, { loops, paths, known, pieces, parts, five, named, changes } = read(data), last = loops.length - 1, all = ROWS.map((_, r) => r), begun = performance.now(); let t = begun;
  const early = s => performance.now() - begun < s * 1000;                   // slow phones leave out one of the longer recounts
  const rest = async () => { if (performance.now() - t > 40) { await wait(0); t = performance.now(); } };   // let the page breathe
  const same = (text, ok) => say(`${text} ${ok ? 'The same as in the list.' : 'The list says something else!'}`, ok);

  // 1. the rule itself, without our list of 7 changes: compare every order with every other
  const near = (p, q) => p !== q && ROWS[p].every((b, i) => Math.abs(i - PLACE[q][b]) < 2);
  await say('Five bells have 120 orders. If no bell may move more than one place, exactly 7 orders can follow each of them.', all.length === 120 && all.every(p => all.filter(q => near(p, q)).length === 7 && NEXT[p].every(q => near(p, q))));

  const fair = (p, n) => p.length === n + 1 && p[0] === 0 && p[n] === 0 && new Set(p).size === n && p.every((r, i) => !i || near(p[i - 1], r));
  // 2. FIVE EQUAL PARTS. After one part the bells have changed names: bell b now does what another bell did before. Rows that differ only by
  //    such a change of names g become one town, so the map of 120 rows shrinks to 24 towns, and a part visits every town once.
  //    glue(g)[town][change] = [the next town, how many times the names have turned]
  const glue = g => { const town = [], turn = [], first = []; for (const r of all) if (town[r] === undefined) { let q = r, k = 0; do { town[q] = first.length; turn[q] = k++; q = ID.get(ROWS[q].map(b => g[b]).join('')); } while (q !== r); first.push(r); }
    return first.map(r => NEXT[r].map(v => [town[v], turn[v]])); };
  const rename = (g, r) => ID.get(ROWS[r].map(b => ROWS[g][b]).join('')), turns = g => { const p = [g]; while (p[p.length - 1]) p.push(rename(g, p[p.length - 1])); return p; };  // g once, twice, … until all is as before
  const groups = [...new Set(all.map(turns).filter(p => p.length === 5).map(p => Math.min(...p.slice(0, 4))))], maps = groups.map(g => glue(ROWS[g]));
  //    is map F, seen from its town 0, the first map seen from its town u? Follow equal changes side by side and compare
  const alike = (F, u) => { const twin = [u], seen = [0]; for (const x of seen) for (let c = 0; c < 7; c++) { const a = F[x][c][0], b = maps[0][twin[x]][c][0]; if (twin[a] === undefined) { twin[a] = b; seen.push(a); } else if (twin[a] !== b) return false; }
    return new Set(twin).size === 24; };
  await say(`After one part the bells have swapped roles. There are ${maps.length} kinds of swaps that take five parts to undo. Each shrinks the map of 120 rows to 24 towns, and it is always the same map, seen from another town. A round trip can start in any town, so it is enough to count for one kind.`,
    maps.length === 6 && maps.every(F => F.length === 24 && all.slice(0, 24).some(u => alike(F, u))));

  // 3. ALL rings on one small map. Cut a ring in the middle: two walks of 12 changes from town 0 that end in the same town and share no other. So count
  //    walks first. For every set of towns (one bit for each of the other 23) and every last town in it, keep how many walks there are, sorted by how far
  //    the names have turned. These five counts stay below 1024 on the map we use, so they are written as one number in base 1024.
  const everyRing = async map => {
    const M = 23, W = [0, 1, 2, 3, 4, 5].map(i => 1024 ** i), many = Array(13).fill(0), ones = new Uint8Array(4096), rank = new Uint16Array(4096);
    for (let i = 0; i < 4096; i++) rank[i] = many[ones[i] = ones[i >> 1] + (i & 1)]++;   // sets with k towns are numbered in order, by their upper 11 and lower 12 bits
    const size = s => ones[s >> 12] + ones[s & 4095], first = k => { let n = 0; return Int32Array.from({ length: 2049 }, (_, h) => { const at = n; n += many[k - ones[h]] || 0; return at; }); };
    const each = async (k, visit) => { for (let s = (1 << k) - 1, row = 0; s < 1 << M; row += k) { visit(s, row); const c = s & -s, r = s + c; s = ((r ^ s) >>> 2) / c | r; if (!(row & 1023)) await rest(); } };
    let now = new Float64Array(first(11)[2048] * 11), next = new Float64Array(first(10)[2048] * 10); const y = new Float64Array(M * 5 + 1), into = new Uint8Array(M * 35).fill(M * 5), n = Array(M).fill(0);
    map.forEach((roads, u) => roads.forEach(([v, k]) => { if (!v--) return; if (!u) now[v] += W[k]; else { for (let a = 0; a < 5; a++) into[(v * 5 + a) * 7 + n[v]] = (u - 1) * 5 + (k - a + 5) % 5; n[v]++; } }));
    const town = t => (31 - Math.clz32(t & -t)) * 5;                         // the lowest town of a set, times 5
    for (let k = 1; k < 11; k++) { const at = first(k + 1);                  // one step further: y holds the counts of one set, turned 0 to 4 times
      await each(k, (s, row) => { for (let t = s; t; t &= t - 1) { const i = town(t), x = now[row++]; for (let j = 0; j < 5; j++) { const q = Math.floor(x / W[5 - j]); y[i + j] = (x - q * W[5 - j]) * W[j] + q; } }
        for (let v = 0; v < M; v++) if (!(s >> v & 1)) { const t = s | 1 << v; let sum = 0; for (let e = v * 35; e < v * 35 + 7; e++) sum += y[into[e]]; next[(at[t >> 12] + rank[t & 4095]) * (k + 1) + size(t & (1 << v) - 1)] = sum; }
        y.fill(0); }); [now, next] = [next, now]; }
    let sum = 0; const at = first(11), B = new Float64Array(5);              // the middle: a town w with 11 towns on one side and the other 11 on the other side
    await each(11, (s, row) => { for (let t = s; t; t &= t - 1) { const i = town(t); let x = now[row++]; for (let j = 0; j < 5; j++) { const q = Math.floor(x / 1024); y[i + (5 - j) % 5] = x - q * 1024; x = q; } }
      for (let w = 0; w < M; w++) { const o = (1 << M) - 1 ^ s ^ 1 << w; if (s >> w & 1 || o < s) continue; const line = (at[o >> 12] + rank[o & 4095]) * 11, from = w * 35; let b = 0; B.fill(0);
        for (let e = from; e < from + 7; e++) { const i = into[e], u = i / 5 | 0; if (u < M && o >> u & 1) { let x = now[line + size(o & (1 << u) - 1)], j = i % 5; for (let d = 0; d < 5; d++) { const q = Math.floor(x / 1024); B[j] += x - q * 1024; b += x - q * 1024; x = q; if (++j === 5) j = 0; } } }
        for (let d = 0; d < 5; d++) { let a = 0; for (let e = from + 7 * d; e < from + 7 * d + 7; e++) a += y[into[e]]; sum += a * (b - B[d]); } }   // the names must have turned: so leave out equal turns
      y.fill(0); });
    return 2 * sum; };                                                       // each pair of halves was seen once, and can be rung in either direction
  await say('Now every pattern on this map is counted, from nothing. That takes a few seconds …');
  let one = 0; try { one = await everyRing(maps[groups.findIndex(g => NAME[g] === '24153')]); } catch (e) { if (!(e instanceof RangeError)) throw e; }   // it needs 210 MB for a moment
  const total = maps.length * one, right = total === +five.total;
  if (!one) await say(`This device does not have enough free memory to count all ${fmt(five.total)} ways.`);
  else await say(`${fmt(one)} for one kind, and ${maps.length} times as many for all kinds: ${fmt(total)} ways. ${right ? 'That is the big number of this present.' : `But the list says ${fmt(five.total)}!`}`, right);

  // 4. the rings in our file, and the old wish: no bell in one place for more than two rows running. So a place left alone by one change must not be left alone by the next
  const five5 = w => [...w, ...w, ...w, ...w, ...w], polite = five.rule_abiding_patterns.map(changes), stored = [...polite, ...named.map(r => changes(r.block)), ...five.random_examples.map(changes)]; let true5 = true;
  for (const w of stored) { true5 &&= w.length === 24 && fair(rowsOf(five5(w)), 120); await rest(); }
  await say(`${stored.length} patterns are stored in the file of this present, ${named.length} of them with the names that ringers gave them. Each one was rung five times. ${true5 ? 'It gives all 120 rows, none twice, and ends at 12345.' : 'Not all of them give all 120 rows!'}`, true5);
  const alone = WAYS.map(w => [0, 1, 2, 3, 4].filter(p => !w.some(k => p === k || p === k + 1))), after = alone.map(a => all.slice(0, 7).filter(d => !alone[d].some(p => a.includes(p))));
  const forms = w => [w, [...w].reverse()].flatMap(v => v.map((_, i) => [...v.slice(i), ...v.slice(0, i)].join('')));   // the 48 ways to ring a pattern: start anywhere, in either direction
  const starts = new Set(polite.flatMap(forms)), flipped = w => w.map(c => [3, 2, 1, 0, 6, 5, 4][c]), smith = new Set(polite.map(w => [...forms(w), ...forms(flipped(w))].sort()[0])).size;   // mirror images counted once
  const search = async map => { const found = [], way = []; const go = (v, free, a) => { for (const c of way.length ? after[way[way.length - 1]] : after.keys()) { const [t, k] = map[v][c];
      if (t === 0) { if (!free && (a + k) % 5 && after[c].includes(way[0])) found.push([...way, c].join('')); } else if (free >> t & 1) { way.push(c); go(t, free ^ 1 << t, a + k); way.pop(); } } };
    for (const c of after.keys()) { const [t, k] = map[0][c]; way.push(c); go(t, (1 << map.length) - 2 ^ 1 << t, k); way.pop(); await rest(); } return found; };
  let hits = 0, listed = true; for (const map of maps) { const f = await search(map); hits += f.length; listed &&= f.every(w => starts.has(w)); }
  listed &&= hits === starts.size && hits === +five.rule_abiding && smith === 101;   // 101 is Richard Smith's number, published in August 2006
  await say(`Rings in which no bell stays in one place for more than two rows: a search finds ${fmt(hits)} ways. ${listed ? `They come from the ${polite.length} patterns in the file and no others. With mirror images counted once, these are ${smith}, as many as Richard Smith found in 2006.` : 'That does not fit the file!'}`, listed);

  // 5. pieces of any length: every step allowed, no row twice, home at the end
  const famous = Object.entries(OLD), ours = pieces.map(p => [...p.map(r => ID.get([...r].map(x => x - 1).join(''))), 0]);
  const true3 = famous.every(([n, o]) => fair(rowsOf(o[0]), +n)) && ours.every((p, i) => fair(p, pieces[i].length));
  await say(`The ${famous.length} famous pieces of this toy and the ${ours.length} other pieces in the file: ${true3 ? 'every step is allowed, no row comes twice, and each ends at 12345.' : 'at least one of them is wrong!'}`, true3);

  // 6. walk through every piece of up to 10 rows, one by one
  const home10 = Array(11).fill(0), open10 = Array(11).fill(0), used = new Uint8Array(120); used[0] = home10[1] = 1;
  const dash = (v, n) => { open10[n]++; for (const w of NEXT[v]) if (w === 0) home10[n]++; else if (n < 10 && !used[w]) { used[w] = 1; dash(w, n + 1); used[w] = 0; } };
  open10[1] = 1; for (const a of NEXT[0]) { used[a] = 1; open10[2]++; home10[2]++; for (const b of NEXT[a]) if (!used[b]) { used[b] = 1; dash(b, 3); used[b] = 0; await rest(); } used[a] = 0; }
  await same(`Every piece of up to 10 rows, walked one by one: ${home10.slice(2).map(fmt).join(', ')}.`, home10.every((x, n) => x === +loops[n]) && open10.every((x, n) => x === +paths[n]));

  // 7. longer pieces are cut in the middle: two halves from rounds to the same far row x that have no other row in common.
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
  const bag = []; for (let n = 11; n < 15; n++) { let sum = 0; for (const x of far) { sum += share(x) * await apart(x, n >> 1, n - (n >> 1)); await rest(); } bag.push(sum); }
  await same(`11 to 14 rows, cut in the middle and counted again: ${bag.map(fmt).join(', ')}.`, bag.every((s, i) => s === +loops[11 + i]));

  // 8. the counts beyond the encyclopedia come in parts, one for each kind of row in the middle: add the parts up, and count one part again
  const fresh = all.slice(known + 1, last + 1), at = parts.first_n, split = fresh.filter(n => parts.table[far[0]][n - at]), sum = n => far.reduce((s, x) => s + BigInt(share(x)) * BigInt(parts.table[x][n - at]), 0n);
  const whole = split.length > 0 && far.every(x => NAME[x] === parts.row[x]) && split.every(n => sum(n) === BigInt(loops[n]));
  await say(`Pieces of ${split[0]} to ${split[split.length - 1]} rows: each count was put together from ${far.length} parts, one for every kind of row that can stand in the middle. The parts add up${whole ? '.' : ' to something else!'}`, whole);
  if (early(9)) { const small = far.reduce((a, b) => +parts.table[b][0] < +parts.table[a][0] ? b : a), again = await apart(small, at >> 1, at - (at >> 1));
    await same(`One of these parts, counted again from nothing: ${fmt(again)} pieces of ${at} rows have ${NAME[small]} in the middle.`, again === +parts.table[small][0]); }

  // 9. all the rest: glue short random walks together, see how often a true piece comes out, and estimate the count from that
  const rand = kit.rng(Date.now()), short = {}, mark = new Int32Array(120); let round = 0;
  const strolls = s => { if (short[s]) return short[s]; const o = { any: [], to: all.map(() => []) }, way = [];
    const go = v => { if (way.length === s) { o.any.push([...way]); o.to[v].push([...way]); return; } NEXT[v].forEach((w, c) => { if (!used[w]) { used[w] = 1; way.push(c); go(w); way.pop(); used[w] = 0; } }); }; go(0); return short[s] = o; };
  const guess = async (steps, back, tries) => { const k = Math.ceil(steps / 5), walks = Array.from({ length: k }, (_, i) => strolls(Math.floor((steps + i) / k))); let sum = 0, squares = 0;
    for (let i = 0; i < tries; i++) { let v = 0, worth = 1; mark[0] = ++round;
      for (let j = 0; j < k && worth; j++) { const end = back && j === k - 1, list = end ? walks[j].to[undo(v)] : walks[j].any; worth *= list.length; if (!worth) break;
        const s = list[rand() * list.length | 0]; for (let c = 0; c < s.length; c++) { v = NEXT[v][s[c]]; if (mark[v] === round && !(end && c === s.length - 1)) { worth = 0; break; } mark[v] = round; } }
      sum += worth; squares += worth * worth; if (!(i & 4095)) await rest(); }
    const mean = sum / tries; return [mean, Math.sqrt((squares / tries - mean * mean) / tries)]; };
  const big = x => String(+(x / 1e12).toPrecision(3)), fits = (m, e, x) => Math.abs(m - x) < 5 * e, gcd = (a, b) => b ? gcd(b, a % b) : a, seen = []; let fit = true, wide = 0;
  // a round trip can start at any of its rows and be rung backwards: so the count is even, and 60 times the count can be shared out among n rows
  for (const n of fresh) { const [m, e] = await guess(n, true, 200000), q = n / gcd(n, 60); fit &&= fits(m, e, +loops[n]) && BigInt(loops[n]) % BigInt(q % 2 ? 2 * q : q) === 0n; wide = Math.max(wide, Math.ceil(500 * e / m)); seen.push(big(m)); }
  await say(`Random tries for ${fresh[0]} to ${last} rows point to ${seen.join(', ')} million million pieces, give or take ${wide} percent. ${fit ? 'The numbers on this page fit, and they can be divided as symmetry demands.' : 'The numbers on this page do not fit!'}`, fit);
  const long = all.slice(known + 1, paths.length); let fine = true; for (const n of long) { const [m, e] = await guess(n - 1, false, 50000); fine &&= fits(m, e, +paths[n]); }
  await say(`Pieces that may end in any row, ${long[0]} to ${long[long.length - 1]} rows long: the random tries ${fine ? 'fit the counts in the file as well' : 'do not fit the counts in the file'}.`, fine);
  await say(`Not proved here: ${one ? '' : 'the big number, and '}the exact counts for ${fresh[0]} to ${last} rows. That would take this device too long. How they were found and checked is told in the folder of this present, days/05-rings.`);
};
}
