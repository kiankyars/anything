// Twelve drummers: sixty beats on a circle. Every drummer strikes five of them, always the same jump apart, and no two play the same pattern, not even turned.
{
const T = () => Stitch.THREAD, mod = (x, n) => ((x % n) + n) % n;
const beatsOf = (N, [d, a]) => [0, 1, 2, 3, 4].map(j => mod(a + j * d, N));
// The steady drummer (jump N/5) comes first if there is one, then long jumps to short ones, and those that go round more than once at the end.
const inOrder = (N, loop) => { const rank = d => d === N / 5 ? -999 : 4 * d < N ? -d : d; return [...loop].sort((x, y) => rank(x[0]) - rank(y[0])); };
// Multiply all beats by u, counted round the circle: a rhythm becomes a rhythm. A jump of more than half a round is the same pattern read backwards.
const times = (N, loop, u) => loop.map(([d, a]) => { const e = mod(u * d, N), b = mod(u * a, N); return 2 * e > N ? [N - e, mod(b + 4 * e, N)] : [e, b]; });
// Adapter: everything this toy takes from days/12-drummers/data.json. `ways` = number of rhythms, turns not counted. For six drummers all eight ways come from two of them.
const crews = data => [[6, [data.loop6, data.loops.smallest.loop_other_class].flatMap(l => [1, 7, 23, 29].map(u => times(30, l, u)))], [12, data.loops12], [21, [data.loop21]]]
  .map(([n, loops]) => ({ n, N: 5 * n, ways: data.counts_up_to_turning[n], loops: loops.map(l => inOrder(5 * n, l)).sort((x, y) => (y[0][0] === n) - (x[0][0] === n)) }));
const noneUpTo = data => data.loops.within_one_round_none.n_max_checked; // nobody can do it within one round with 2 to this many drummers

Toys['12'] = (root, data, kit) => {
  const { C, el, button, stepper, choice, canvas, loop, sound, reduced, rng, fmt } = kit, all = crews(data), random = rng(12);
  const colours = [T().Y, T().R, T().W, C.blue, T().O, T().L, T().P, T().B, T().N, T().I, '#a583cc', T().D], strand = [T().Y, C.red, T().W, C.blue, T().O, T().L, T().P, C.blue, T().O, T().I, '#a583cc', C.red], thread = colours.map(c => Stitch.sprite(['Y'], 26, { Y: c })), hole = Stitch.sprite(['Y'], 26, { Y: '#0c3b2f' });
  let crew = all.find(c => c.n === 12) || all[0], which = 0, drummers = [], owner = [], playing = 0, picked = -1, stop = null, pos = -1, next = 0, slow = false, puzzle = null, level = 2, wave = null, shift = 0;
  const word = k => ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'eleven', 'twelve'][k] || String(k), cap = s => s[0].toUpperCase() + s.slice(1);
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:clamp(2.9em, (380px - 100vw) * 99, 4.35em)' }), tell = (...t) => say.replaceChildren(...t), b = t => el('b', {}, t);
  const tint = i => (i + shift) % crew.n % 12; // in a puzzle the drummers you find get the brightest colours
  const map = () => { owner = Array(crew.N).fill(-1); drummers.forEach((v, i) => { if (i < playing) for (const x of beatsOf(crew.N, v)) owner[x] = i; }); };
  const wheel = canvas(1, (g, w) => {
    const N = crew.N, mid = w / 2, s = Math.min(28, w * 2.72 / N), rows = Math.max(1, Math.round(29 / s)), deep = s * rows, R = mid - 7, inner = R - deep - 5, ang = x => x / N * 2 * Math.PI - Math.PI / 2, at = (x, r) => [mid + r * Math.cos(ang(x)), mid + r * Math.sin(ang(x))];
    g.fillStyle = C.deep; g.beginPath(); g.arc(mid, mid, mid - 1, 0, 7); g.fill(); g.fillStyle = C.felt; g.beginPath(); g.arc(mid, mid, inner + 1, 0, 7); g.fill();
    // every drummer's four jumps are threads across the drum; the thread that has been played last shines
    const web = (v, r = inner) => { g.beginPath(); beatsOf(N, v).forEach((x, i) => g[i ? 'lineTo' : 'moveTo'](...at(x, r))); g.stroke(); }, chosen = picked >= 0 ? drummers[picked] : puzzle?.try;
    g.lineJoin = g.lineCap = 'round'; if (!chosen) for (let i = 0; i < playing; i++) { g.strokeStyle = strand[tint(i)]; g.globalAlpha = .8; g.lineWidth = 2; web(drummers[i]); } g.globalAlpha = 1;
    if (pos >= 0 && !chosen) for (let k = 0; k < 3; k++) { const x = mod(Math.floor(pos) - k, N), o = owner[x]; if (o < 0) continue; const q = beatsOf(N, drummers[o]), i = q.indexOf(x); if (i > 3) continue; g.strokeStyle = strand[tint(o)]; g.lineWidth = 5 - k; g.globalAlpha = 1 - k * .25; g.beginPath(); g.moveTo(...at(x, inner)); g.lineTo(...at(q[i + 1], inner)); g.stroke(); } g.globalAlpha = 1;
    if (chosen) { const q = beatsOf(N, chosen); g.strokeStyle = C.gold; g.lineWidth = 3.5; web(chosen); q.forEach((x, i) => { g.fillStyle = C.gold; g.beginPath(); g.arc(...at(x, inner), i ? 4 : 7, 0, 7); g.fill(); });
      g.fillStyle = C.white; g.font = '600 15px Schibsted Grotesk, sans-serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; const near = q.some((x, i) => q.some((y, j) => i !== j && Math.min(mod(x - y, N), mod(y - x, N)) < N / 14)); g.strokeStyle = C.felt; g.lineWidth = 6; q.forEach((x, i) => { if (!near || !i || i === 4) for (const f of ['strokeText', 'fillText']) g[f](x, ...at(x, inner - 21)); }); }
    if (pos >= 0) { const x = reduced ? Math.floor(pos) : pos; g.strokeStyle = C.white; g.lineWidth = 2.5; g.beginPath(); g.moveTo(...at(x, inner - w * .1)); g.lineTo(...at(x, inner)); g.stroke(); }
    for (let x = 0; x < N; x++) { const o = owner[x], since = pos < 0 ? 99 : mod(pos - x, N), lift = o < 0 ? 0 : Math.max(0, 1 - since / 2.5) + (wave === null ? 0 : Math.max(0, 1 - Math.abs(wave * (N + 8) - 4 - x) / 4)), z = s * (1 + .4 * Math.min(1, lift));
      g.save(); g.translate(...at(x, R - deep / 2)); g.rotate(ang(x)); g.globalAlpha = o >= 0 && picked >= 0 && o !== picked && lift < .4 ? puzzle ? .65 : .35 : 1; for (let k = 0; k < rows; k++) g.drawImage(o < 0 ? hole : thread[tint(o)], (k - rows / 2) * z, -z / 2, z, z); g.restore();
    }
    for (const x of puzzle ? [puzzle.first, puzzle.wrong] : []) if (x != null) { g.save(); g.translate(...at(x, R - deep / 2)); g.rotate(ang(x)); g.strokeStyle = puzzle.first === x ? C.gold : C.white; g.lineWidth = 3; g.strokeRect(-deep / 2 - 1.5, -s / 2 - 1.5, deep + 3, s + 3); g.restore(); } // last, or the next stitch would cover them
  }, 'A drum with the beats of the round on its rim and a thread for every jump'); wheel.el.style.cssText += 'width:min(100%,35rem);justify-self:center';

  // sound: long jumps are big drums, short jumps small ones; the chosen drummer is heard above the rest
  const NOTES = [82.4, 98, 110, 130.8, 146.8, 164.8, 196, 220, 261.6, 293.7, 329.6, 392];
  const strike = (s, x, t) => { const o = owner[x]; if (o < 0) return; const f = NOTES[o % 12], loud = (picked < 0 ? 1 : o === picked ? 1.25 : .28) * (f > 210 ? .75 : 1); if (f > 210) s.pluck(f, t, .24 * loud, .22); s.drum(f, t, .42 * loud); };
  const rest = () => { stop?.(); stop = null; pos = -1; play.textContent = 'Play'; };
  const start = () => { const s = sound(), began = s?.now; let from = (s ? s.now : 0) + .12, mute = !s, speed = 0; next = 0; play.textContent = 'Stop'; stop = loop(t => {
    const still = !s || t > 1 && s.now === began, now = still ? t : s.now, late = still ? 0 : Math.min(.3, s.ctx.outputLatency || 0), rate = slow ? 3.5 : 8; // if a phone gives no sound, the hand goes round anyway
    if (still !== mute || speed !== rate || now - from > next / rate + .4) { if (speed) from = now + .05 - next / rate; mute = still; speed = rate; }
    while (from + next / rate < now + .14) { if (!still) strike(s, next % crew.N, Math.max(now, from + next / rate)); next++; } pos = Math.max(0, (now - late - from) * rate); wheel.redraw(); }); };
  const play = button('Play', () => { if (stop) rest(); else start(); wheel.redraw(); }, 'gold');

  const about = () => { const n = crew.n, N = crew.N;
    if (picked >= 0) { const [d] = drummers[picked], q = beatsOf(N, drummers[picked]); tell(b(d === 1 ? 'This drummer plays five beats in a row: ' : `This drummer jumps ${d} beats each time: `), q.join(', ') + (4 * d >= N ? ', round and round.' : '.')); }
    else if (puzzle) tell(b(`${cap(word(puzzle.missing))} ${puzzle.missing === 1 ? 'drummer is' : 'drummers are'} missing. `), puzzle.first == null ? 'Tap an empty beat, then that drummer’s next one.' : `From beat ${puzzle.first}: where does this drummer strike next?`);
    else if (playing < n) tell(b(`${cap(word(playing))} ${playing === 1 ? 'drummer strikes' : 'drummers strike'} ${5 * playing} of the ${N} beats. `), 'Press + for the next one.');
    else tell(b(`${cap(word(n))} drummers, ${N} beats. `), drummers.every(v => 4 * v[0] < N) ? `All finish within one round. A crew of 2 to ${noneUpTo(data)} cannot.`
      : `${crew.loops.length === crew.ways ? `Way ${which % crew.ways + 1} of ${crew.ways}` : `One of ${fmt(crew.ways)} ways`}. Tap a beat to see its drummer.`); wheel.redraw(); };
  const setUp = () => { drummers = crew.loops[which % crew.loops.length]; playing = crew.n; picked = -1; puzzle = null; shift = 0; count.replaceWith(count = makeCount()); map(); layout(); about(); };
  const makeCount = () => { const e = stepper('Drummers', Array.from({ length: crew.n }, (_, i) => i + 1), crew.n - 1, v => { playing = v; picked = -1; map(); about(); }); e.append(pace); return e; };

  // the puzzle: some drummers are gone; two taps on empty beats fix the start and the jump, the other three strokes follow
  const begin = () => { const keep = crew.loops[Math.floor(random() * crew.loops.length)], order = keep.map((v, i) => [random(), i]).sort((x, y) => x[0] - y[0]).map(x => x[1]), k = Math.min(level, crew.n - 1), gone = order.slice(0, k);
    drummers = [...keep.filter((v, i) => !gone.includes(i))]; puzzle = { missing: k, answers: gone.map(i => keep[i]), base: drummers.length, first: null }; shift = k; playing = drummers.length; picked = -1; map(); layout(); about(); };
  const finish = () => { const k = puzzle.asked, { helped } = puzzle; puzzle = null; picked = -1; level = Math.min(helped ? k : k + 1, 5); map(); layout(); tell(b('Not a single gap. '), `Next time ${word(level)} drummers will be missing.`);
    roll(sound()); };
  const waves = [], roll = s => { waves.splice(0).forEach(f => f()); let x = 0, part = 0; // one wave round the drum; sound beat by beat, so that leaving the door ends it at once and a phone that is still waking up does not play the first beats all together
    const end = loop((t, dt) => { part += dt / 1.2; for (; s && x < Math.min(1, part) * crew.N; x++) if (s.ctx.state === 'running') strike(s, x, s.now + .03); wave = reduced || part >= 1 ? null : part; if (part >= 1) end(); wheel.redraw(); }); waves.push(end); };
  const eye = new IntersectionObserver(e => { if (e.some(x => x.isIntersecting)) { eye.disconnect(); if (!stop) roll(null); } }, { threshold: .6 }); if (!reduced) eye.observe(wheel.el); // a silent one says hello
  const add = (v, found = 'Yes') => { puzzle.asked ??= puzzle.missing; drummers.push(v); playing = drummers.length; puzzle.missing--; puzzle.first = puzzle.wrong = puzzle.try = null; picked = drummers.length - 1; map(); layout(); if (!puzzle.missing) return finish(); const [d] = v; tell(b(`${found}, a jump of ${d}. `), `${cap(word(puzzle.missing))} more to find.`); wheel.redraw(); };
  const used = d => drummers.some(u => u[0] === d || 5 * d % crew.N === 0 && 5 * u[0] % crew.N === 0);
  const guess = x => { const N = crew.N; picked = -1; puzzle.wrong = null; if (puzzle.first === x) { puzzle.first = puzzle.try = null; return about(); } if (puzzle.first == null) { puzzle.first = x; puzzle.try = null; return about(); }
    let d = mod(x - puzzle.first, N), a = puzzle.first; if (2 * d > N) { d = N - d; a = mod(a - 4 * d, N); } const v = [d, a], q = beatsOf(N, [mod(x - puzzle.first, N), puzzle.first]), bad = q.find(y => owner[y] >= 0), same = used(d);
    if (bad === undefined && new Set(q).size === 5 && !same) return add(v);
    puzzle.try = [mod(x - puzzle.first, N), puzzle.first]; puzzle.wrong = bad ?? null; puzzle.first = null; tell(b('Not quite. '), bad !== undefined ? `With this jump beat ${bad} would come too, and it is taken.` : new Set(q).size < 5 ? 'With this jump the drummer comes back too early.' : 'Another drummer plays this pattern already, only turned.'); wheel.redraw(); };
  wheel.el.addEventListener('click', e => { const [x, y] = wheel.at(e), m = wheel.w / 2, N = crew.N, turn = mod((Math.atan2(y - m, x - m) + Math.PI / 2) / (2 * Math.PI) * N, N), far = Math.hypot(x - m, y - m) / m, near = Math.round(turn) % N;
    if (far < .2) { picked = -1; if (puzzle) puzzle.try = puzzle.wrong = null; if (!stop) roll(sound()); return about(); }
    if (puzzle) { let best = -1, gap = Math.max(.6, Math.min(2.2, 3.5 * N / m)); /* a finger may miss an empty beat by 19 pixels */ owner.forEach((o, i) => { const g = Math.min(mod(i - turn, N), mod(turn - i, N)); if (o < 0 && g < gap) { gap = g; best = i; } }); if (best >= 0) return guess(best); }
    picked = owner[near] === picked ? -1 : owner[near]; if (puzzle) puzzle.try = puzzle.wrong = null; about(); if (!puzzle && owner[near] < 0) tell(b(`Nobody strikes beat ${near} yet. `), 'Press + for the next drummer.'); });

  const pace = button('Slow', () => { slow = !slow; pace.setAttribute('aria-pressed', slow); }, 'alt'); pace.setAttribute('aria-pressed', 'false');
  const other = button('Another rhythm', () => { which++; setUp(); }), riddle = button('Puzzle', begin);
  const show = button('Show me one', () => { const free = v => !used(v[0]) && beatsOf(crew.N, v).every(x => owner[x] < 0), v = puzzle.answers.find(free); if (v) { puzzle.helped = true; add(v, 'Here is one'); } else tell('One of your drummers is in the way. Take the last one back.'); }), undo = button('Take back', () => { if (drummers.length > puzzle.base) { drummers.pop(); playing = drummers.length; puzzle.missing++; } puzzle.first = puzzle.try = puzzle.wrong = null; picked = -1; map(); layout(); about(); }), quit = button('Leave the puzzle', () => setUp(), 'alt');
  const row = el('div', { class: 'btns' }), crewRow = choice(all.map(c => `${c.N} beats`), all.indexOf(crew), i => { crew = all[i]; which = 0; level = 2; setUp(); });
  const rules = el('p', { class: 'dim' }, 'A drummer always jumps ahead by the same number of beats, four times. No two drummers play the same pattern, not even turned.');
  let count = el('div'); const layout = () => { row.replaceChildren(...(puzzle ? [play, show, undo, quit] : [play, riddle, crew.loops.length > 1 ? other : ''])); if (puzzle) undo.disabled = drummers.length === puzzle.base; count.style.display = puzzle ? 'none' : ''; crewRow.style.display = puzzle || all.length < 2 ? 'none' : ''; rules.style.display = puzzle ? '' : 'none'; };
  root.append(say, wheel.el, row, count, crewRow, rules);
  setUp();
  return () => { rest(); waves.forEach(f => f()); eye.disconnect(); wheel.stop(); };
};

// ---- the check
const gcd = (a, b) => b ? gcd(b, a % b) : a, more = n => Array.from({ length: n }, (_, i) => i);
// A pattern without its place: the five gaps between its beats, read round the circle from the best starting point.
const shape = (N, v) => { const q = beatsOf(N, v).sort((a, b) => a - b), gaps = q.map((x, i) => mod(q[(i + 1) % 5] - x, N)); return gaps.map((_, i) => [...gaps.slice(i), ...gaps.slice(0, i)].join()).sort()[0]; };
// Is this a rhythm? Every beat struck once, and no two drummers with the same pattern, not even turned.
const perfect = (n, loop) => { const seen = Array(5 * n).fill(0); for (const v of loop) for (const x of beatsOf(5 * n, v)) seen[x]++; return loop.length === n && seen.every(c => c === 1) && new Set(loop.map(v => shape(5 * n, v))).size === n; };
// A rhythm turned so that its shortest jump starts at beat 0: two rhythms are the same up to turning if these words agree.
const turned = (N, loop) => { const l = [...loop].sort((x, y) => x[0] - y[0]); return l.map(([d, a]) => d + ':' + mod(a - l[0][1], N)).join(' '); };

// All jumps with a pattern of its own: five different beats, at most half a round (d and N - d are the same pattern), and of n and 2n, which strike the same beats, only n.
// Deal the beats into five groups by their remainder after division by 5. A drummer strikes every group once or, if the jump is a multiple of 5, one group five times.
// All groups are equally large, so all have equally many drummers of the second kind. Hence with fewer than five such jumps none of them can be used.
const jumpsOf = (n, oneRound) => { const N = 5 * n, all = more(N).reverse().filter(d => 2 * d <= N && (N / gcd(d, N) > 5 || d === n) && !(oneRound && 4 * d >= N)); return all.filter(d => d % 5 === 0).length < 5 ? all.filter(d => d % 5) : all; };

// All ways for n drummers to share 5n beats if one plays `first` and the others use some of `jumps`: always take the beat that the fewest drummers can still strike, and try them all.
// The answer is a list: ways without a jump from `special`, ways with one, with two, ...
const search = async (n, first, jumps, special, wait) => {
  const N = 5 * n, start = beatsOf(N, first), all = [], mirror = x => mod(4 * first[0] - x, N);
  jumps.forEach((d, i) => { for (const a of more(d === n ? n : N)) { const q = beatsOf(N, [d, a]); if (!q.some(x => start.includes(x))) all.push([...q, N + i]); } });
  // a drummer is six numbers below 96, five beats and a jump: six bits in three words
  const bits = list => [0, 1, 2].map(w => list.reduce((m, x) => x >> 5 === w ? m | 1 << x : m, 0)), [f0, f1, f2] = bits(more(N)), who = Uint8Array.from(all.flat()), mask = Int32Array.from(all.flatMap(q => bits(q)));
  const list = new Int32Array(all.length * n + 9), count = new Int32Array(N + jumps.length), mark = more(N).map(() => 0).concat(jumps.map(d => special(d) ? 1 : 0)), ways = Array(n + 1).fill(0); let later = [];
  const go = (from, to, left, t0, t1, t2, marks, weight) => {                  // list[from..to] = drummers who can still join, t = beats and jumps that are taken
    if (left === 1) { for (let i = from; i < to; i++) ways[marks + mark[who[6 * list[i] + 5]]] += weight || 1; return; }
    if (later && left === n - 3) { later.push([list.slice(from, to), left, t0, t1, t2, marks, weight]); return; }
    for (let c = 0; c < count.length; c++) count[c] = 0;
    for (let i = from; i < to; i++) { const o = 6 * list[i]; count[who[o]]++; count[who[o + 1]]++; count[who[o + 2]]++; count[who[o + 3]]++; count[who[o + 4]]++; count[who[o + 5]]++; }
    let some = 0, least = 1e9, x = 0; for (let j = N; j < count.length; j++) if (count[j]) some++; if (some < left) return; // too few jumps left
    if (weight) { for (let c = some === left ? count.length : N; c--;) { const k = count[c]; if (k && k < least) { least = k; x = c; } } } else while (!count[x] || mirror(x) === x) x++;
    for (let i = from; i < to; i++) { const p = 3 * list[i]; if (!(mask[p + (x >> 5)] >>> x & 1)) continue; const p0 = mask[p], p1 = mask[p + 1], p2 = mask[p + 2], jump = who[2 * p + 5];
      let k = to, a0 = t0 | p0, a1 = t1 | p1, a2 = t2 | p2, w = weight;
      for (let m = from; m < to; m++) { const q = list[m], o = 3 * q, q0 = mask[o], q1 = mask[o + 1], q2 = mask[o + 2], clash = q0 & p0 | q1 & p1 | q2 & p2, free = ~(clash | -clash) >> 31; // -1 or 0
        list[k] = q; k -= free; a0 |= q0 & free; a1 |= q1 & free; a2 |= q2 & free; }
      if (!w) { const y = mirror(x), hits = q => mask[3 * q + (y >> 5)] >>> y & 1; w = 1;  // only at the start: mirror images come in pairs, so if two drummers strike x and
        if (!hits(p / 3)) { w = 2; const end = k; k = to; for (let m = to; m < end; m++) if (!(hits(list[m]) && who[6 * list[m] + 5] < jump)) list[k++] = list[m]; } } // its mirror beat, look at one order and count double
      if ((a0 & f0) === f0 && (a1 & f1) === f1 && (a2 & f2) === f2) go(to, k, left - 1, t0 | p0, t1 | p1, t2 | p2, marks + mark[jump], w); } };  // every beat can still be struck
  more(all.length).forEach(p => { list[p] = p; }); go(0, all.length, n - 1, ...bits(start), special(first[0]) ? 1 : 0, 0);
  const rest = later; later = null; let next = 0; for (const [l, ...r] of rest) { list.set(l); go(0, l.length, ...r); if (performance.now() > next) { await wait(0); next = performance.now() + 40; } } return ways; };

// Rhythms that use only these jumps, turned so that the longest one starts at beat 0.
const countOnly = async (n, jumps, wait) => { let sum = 0; for (let i = 0; i + n <= jumps.length; i++) sum += (await search(n, [jumps[i], 0], jumps.slice(i + 1), () => false, wait))[0]; return sum; };
// All rhythms, turns not counted. Multiplied by a number u without a common factor with 5n, a rhythm becomes a rhythm, and the jump 1 becomes the jump u. So every rhythm with
// such a jump comes from one in which the jump 1 starts at beat 0, and it comes from there k times if it has k jumps of this kind. The rhythms without any are counted directly.
const countAll = async (n, wait) => { const jumps = jumpsOf(n), unit = d => gcd(d, 5 * n) === 1, units = jumps.filter(unit).length;
  return (await search(n, [1, 0], jumps.filter(d => d > 1), unit, wait)).reduce((sum, c, k) => k ? sum + units * c / k : sum, await countOnly(n, jumps.filter(d => !unit(d)), wait)); };

Checks['12'] = async (data, say, kit) => { const { fmt, wait } = kit;
  const wheels = crews(data);
  await say(`The wheel above has ${wheels.map(({ n, loops }, i) => `${i ? i === wheels.length - 1 ? ' and ' : ', ' : ''}${loops.length > 1 ? loops.length : 'one'}${i ? '' : ' rhythms'} for ${n}${i ? '' : ' drummers'}`).join('')}, all different. In each of them every beat is struck exactly once, and no two drummers play the same pattern, not even turned.`,
    wheels.every(({ n, N, loops }) => loops.every(l => perfect(n, l)) && new Set(loops.map(l => turned(N, l))).size === loops.length));
  for (const { n, N, loops } of wheels) { const longest = Math.max(...loops.flat().map(v => v[0]));
    if (n > noneUpTo(data)) await say(`All ${n} finish within one round. The longest jump is ${longest} beats, and four of them make ${4 * longest}, less than ${N}.`, 4 * longest < N); }
  const known = n => data.counts_up_to_turning[n] ?? data.counts[n], wrong = n => found[n] === known(n) ? '' : ` The page has ${fmt(known(n))} for ${n} drummers.`, found = {}; for (let n = 2; n < 12; n++) found[n] = await countAll(n, wait); const small = Object.keys(found), miss = small.map(wrong).join('');
  await say(`Counted from scratch for 2 to 11 drummers, turned copies left out: ${small.map(n => fmt(found[n])).join(', ')} rhythms. So 2, 3, 4 or 5 drummers cannot do it, and six can.${miss}`, !miss && [2, 3, 4, 5].every(n => !found[n]) && found[6] > 0);
  found[12] = await countAll(12, wait); await say(`Counted from scratch for twelve drummers: ${fmt(found[12])} rhythms.${wrong(12)}`, !wrong(12));
  let inside = 0; for (let n = 2; n <= 16; n++) inside += await countOnly(n, jumpsOf(n, true), wait);
  await say(`If all must finish within one round: ${inside || 'no'} rhythm for 2 to 16 drummers. So there is none on a straight line either.`, inside === 0);
  await say(`Not checked here: 17 to ${noneUpTo(data)} drummers within one round. There, two separate programs on a larger computer found nothing.`);
};
}
