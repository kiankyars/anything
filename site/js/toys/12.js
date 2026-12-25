// Twelve drummers: sixty beats on a ring. Every drummer strikes five of them, always the same jump apart, and no two drummers use the same jump.
{
const mod = (x, n) => ((x % n) + n) % n, beatsOf = (N, [d, a]) => [0, 1, 2, 3, 4].map(j => mod(a + j * d, N)), mix = (a, b, t) => a + (b - a) * t;
// Adapter: everything this door takes from days/12-drummers/data.json. A rhythm is a list of [jump, first beat], one pair for each drummer.
const crews = data => [[6, [data.loop6, data.loops?.smallest?.loop_other_class]], [12, data.loops12 || []], [21, [data.loop21]]]
  .map(([n, loops]) => ({ n, N: 5 * n, loops: loops.filter(Boolean).sort((x, y) => y.some(v => v[0] === n) - x.some(v => v[0] === n)), missing: 2 })).filter(c => c.loops.length);
const known = data => ({ counts: data.counts || {}, lineNoneUpTo: data.line_none_up_to });

Toys['12'] = (root, data, kit) => {
  const { C, el, button, slider, choice, canvas, loop, sound, reduced, rng } = kit, T = Stitch.THREAD, all = crews(data), random = rng(Date.now()), pick = n => Math.floor(random() * n);
  // Every drummer has a colour, the later ones two, and the number on the drum is the jump, so nobody has to rely on the colours.
  const LOOKS = [[T.Y], [T.R], [T.W], [C.blue], [T.O], [T.L], [T.P], [T.B], [T.I], [T.N], [T.R, T.W], [T.B, T.Y], [T.O, T.W], [T.W, T.R], [T.L, T.R], [T.Y, T.R], [T.P, T.B], [T.I, T.B], [T.N, T.W], [C.blue, T.W], [T.R, T.Y]];
  const NOTES = [147, 165, 196, 220, 262, 294, 330, 392, 440, 523, 587, 659, 784, 880, 1047, 1175]; // a scale of five notes, so that everything sounds well together
  const BODY = ['..WWWWWWW..', '.WWWWWWWWW.', 'HHHHHHHHHHH', '21211111212', '12111111121', '21211111212', '12111111121', 'HHHHHHHHHHH', '.HHHHHHHHH.'], UP = ['S.........S', '.S.......S.', '..S.....S..'], DOWN = ['...........', '...........', 'SSS.....SSS'];
  const ROWS = { 6: [3, 3], 12: [2, 4, 4, 2], 21: [3, 5, 5, 5, 3] }, bright = c => [1, 3, 5].reduce((s, i) => s + parseInt(c.slice(i, i + 2), 16), 0) > 380;
  let crew = all.find(c => c.n === 12) || all[0], which = 0, N = crew.N, team = [], owner = [], struck = [], sprites = new Map();
  let audio = null, clock = 0, until = 0, speed = 8, run = null, pos = null, idle = !reduced, view = null, hop = null, wave = null, puzzle = null, grab = null, glide = null, full = 0, seen = true;
  const NUMBER = ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'eleven', 'twelve'], word = k => NUMBER[k] || String(k), cap = s => s[0].toUpperCase() + s.slice(1);
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), tell = (bold, rest = '') => say.replaceChildren(el('b', {}, bold + ' '), rest);

  const map = () => { owner = Array(N).fill(null); for (const v of team) if (v.in) for (const x of beatsOf(N, [v.d, v.a])) owner[x] = v; };
  const load = (rhythm, turn = 0) => { N = crew.N; struck = Array(N).fill(-9); view = hop = wave = null; sprites = new Map();
    const rank = d => d === crew.n ? 0 : 4 * d < N ? 1 : 2; // who comes in when: first the one who divides the round evenly, then from long jumps to short ones, last those who need more than one round
    team = [...rhythm].sort((x, y) => rank(x[0]) - rank(y[0]) || y[0] - x[0]).map(([d, a], i) => ({ d, a: mod(a + turn, N), look: LOOKS[i], in: true, hit: -9 }));
    [...team].sort((x, y) => x.d - y.d).forEach((v, i) => { v.seat = i; v.note = NOTES[Math.round((crew.n - 1 - i) * 15 / (crew.n - 1))]; }); map(); };

  // ---- the picture
  const shape = () => { const { w, h } = wheel, cx = w / 2, cy = h / 2, R = h / 2 - 8, cols = N < 40 ? 2 : 1, rows = N > 90 ? 3 : 2, s = R / (N * cols / 6.2832 + rows / 2), inner = R - rows * s, list = ROWS[crew.n], mid = (list.length - 1) / 2;
    const p = (inner - 9) / Math.max(...list.map((k, y) => Math.hypot(k / 2 - .05, Math.abs(y - mid) + .45))), seats = list.flatMap((k, y) => Array.from({ length: k }, (_, x) => [cx + (x - (k - 1) / 2) * p, cy + (y - mid) * p]));
    return { cx, cy, R, cols, rows, s, inner, p, seats, at: (x, r) => [cx + r * Math.sin(x / N * 6.2832), cy - r * Math.cos(x / N * 6.2832)] }; };
  const spriteOf = v => { let q = sprites.get(v); if (!q) { const { cols, rows } = shape(), [a, b = a] = v.look, swap = { 1: a, 2: b, H: a === T.Y ? T.R : T.Y, S: T.P };
    q = { cell: Stitch.sprite((rows === 3 ? ['1', '2', '1'] : ['2', '1']).map(c => c.repeat(cols)), 36, swap), up: Stitch.sprite([...UP, ...BODY], 14, swap), down: Stitch.sprite([...DOWN, ...BODY], 14, swap), ink: bright(a) ? C.ink : C.white }; sprites.set(v, q); } return q; };
  const wheel = canvas(w => Math.min(w, 500), (g, w, h) => {
    const { cx, cy, R, cols, rows, s, inner, p, seats, at } = shape(), deep = rows * s, wide = cols * s, lost = puzzle?.now, star = lost || view, disc = (r, c) => { g.fillStyle = c; g.beginPath(); g.arc(cx, cy, r, 0, 7); g.fill(); };
    const cell = (x, lift, draw) => { g.save(); g.translate(...at(x, R - deep / 2 + 5 * lift)); g.rotate(x / N * 6.2832); g.scale(1 + .22 * lift, 1 + .22 * lift); draw(); g.restore(); };
    disc(R + 4, C.deep); disc(inner - 2, C.felt); g.lineCap = g.lineJoin = 'round'; g.textAlign = 'center'; g.textBaseline = 'middle';
    for (let x = 0; x < N; x++) { const v = owner[x], age = clock - struck[x], lift = !v ? 0 : view === v ? .8 : reduced ? (age < .15) * .8 : Math.max(0, 1 - age / .4);
      cell(x, lift, () => { if (!v) { g.fillStyle = lost ? C.gold : C.felt; g.fillRect(-wide * .4, -deep * .43, wide * .8, deep * .86); if (lost) { g.fillStyle = C.deep; g.fillRect(-wide * .4 + 2, -deep * .43 + 2, wide * .8 - 4, deep * .86 - 4); } return; } g.globalAlpha = lift ? 1 : lost ? .5 : view && view !== v ? .3 : 1; g.drawImage(spriteOf(v).cell, -wide * .48, -deep / 2, wide * .96, deep); }); }
    // a thread flies from the drum to its beat
    for (let x = 0; x < N; x++) { const v = owner[x], age = clock - struck[x]; if (!v || age > .45 || age < 0 || wave) continue; g.globalAlpha = (1 - age / .45) * .9; g.strokeStyle = v.look[0]; g.lineWidth = 3; g.beginPath(); g.moveTo(...seats[v.seat]); g.lineTo(...at(x, inner - 3)); g.stroke(); } g.globalAlpha = 1;
    for (const v of team) { const [x, y] = seats[v.seat], { up, down, ink } = spriteOf(v), age = clock - v.hit, hit = age >= 0 && age < .3 && !reduced ? Math.sin(age / .3 * Math.PI) : 0, mine = v === star, size = p * .9 * (mine ? 1.14 : 1), q = size / 11;
      g.globalAlpha = mine || !star && v.in ? 1 : lost ? (v.mine ? .7 : v.in ? .22 : .85) : .28;
      g.save(); g.translate(x, y + size * .5); g.scale(1 + .07 * hit, 1 - .13 * hit); g.drawImage(age >= 0 && age < .13 ? down : up, -size / 2, -12 * q, size, 12 * q); g.fillStyle = ink; g.font = `800 ${Math.max(12, size * .29)}px Schibsted Grotesk, sans-serif`; g.fillText(v.d, 0, -3.9 * q); g.restore(); } g.globalAlpha = 1;
    // the four jumps of one drummer, as hops along the inside of the ring
    const v = star || hop?.v; if (v) { const a = puzzle?.now ? puzzle.turn : v.a, far = hop?.v === v ? Math.min(4, (clock - hop.from) / .2) : 4, q = beatsOf(N, [v.d, a]), good = !puzzle?.now || q.every(x => !owner[x]), r = inner - 3, half = v.d / 2;
      g.strokeStyle = good ? C.gold : C.white; g.lineWidth = 3.5; if (hop && !star) g.globalAlpha = Math.max(0, Math.min(1, (2.4 - clock + hop.from) / .4)); g.beginPath();
      for (let j = 0; j < far; j++) { const t = Math.min(1, far - j), A = at(a + j * v.d, r), B = at(a + (j + 1) * v.d, r), M = at(a + j * v.d + half, r * Math.cos(half / N * 6.2832) - 2 * Math.min(14, 4 + v.d * 1.5)), P = [0, 1].map(i => mix(A[i], M[i], t)), Q = [0, 1].map(i => mix(P[i], mix(M[i], B[i], t), t)); g.moveTo(...A); g.quadraticCurveTo(...P, ...Q); }
      g.stroke(); q.forEach((x, j) => { if (j > far) return; const free = !puzzle?.now || !owner[x]; g.fillStyle = good ? C.gold : C.white; g.beginPath(); g.arc(...at(x, r), j ? 4.5 : 7.5, 0, 7); g.fill();
        if (puzzle?.now) cell(x, 0, () => { if (free) g.drawImage(spriteOf(v).cell, -wide * .48, -deep / 2, wide * .96, deep); g.strokeStyle = free ? C.gold : C.white; g.lineWidth = 3; g.strokeRect(-wide / 2, -deep / 2, wide, deep); if (!free) { g.beginPath(); g.moveTo(-wide / 2, -deep / 2); g.lineTo(wide / 2, deep / 2); g.moveTo(wide / 2, -deep / 2); g.lineTo(-wide / 2, deep / 2); g.stroke(); } }); });
      if (view && !puzzle?.now) { g.fillStyle = C.white; g.font = '700 14px Schibsted Grotesk, sans-serif'; const gap = N / 6.2832 * 24 / (inner - 20); q.forEach((x, j) => { if (j > far || v.d < gap && j % 4) return; const spot = at(x, inner - 22); g.strokeStyle = C.deep; g.lineWidth = 5; g.strokeText(x, ...spot); g.fillText(x, ...spot); }); } g.globalAlpha = 1; }
    if (pos !== null) { g.strokeStyle = C.white; g.lineWidth = 3; g.beginPath(); g.moveTo(...at(pos, inner - 5)); g.lineTo(...at(pos, R + 4)); g.stroke(); }
  }, 'A ring of beats with a drum for every drummer in the middle');

  // ---- sound and time
  const tone = (v, t, gain = 1) => { if (!audio) return; const low = v.note < 300; audio.drum(v.note, t, (low ? .34 : .17) * gain); audio.pluck(v.note, t, (low ? .1 : .16) * gain, .26); };
  const strike = x => { const v = owner[x]; if (v) { struck[x] = v.hit = clock; until = clock + .6; } return v; }, now = () => audio?.ctx.state === 'running' ? audio.now : clock;
  const waiting = () => team.find(v => !v.in);
  const join = v => { v.in = true; map(); for (const x of beatsOf(N, [v.d, v.a])) struck[x] = clock; hop = { v, from: clock }; if (run) run.last = run.beat; if (!waiting()) { wave = { from: clock, x: 0, quiet: true, time: .9 }; full = clock; } buttons(); about(); };
  // While the music plays, every frame orders the strokes of the next moment. The queue tells the picture when they are due.
  const keepTime = () => { const t = now(); if (run.when < t - .3 || run.when > t + .6) { run.when = t + .08; run.queue = []; }
    while (run.when < t + .15) { if (!puzzle && run.beat - run.last >= 30 && waiting()) join(waiting()); const x = run.beat % N, v = owner[x]; if (v) tone(v, run.when, view && view !== v ? .16 : 1); run.queue.push([x, run.when]); run.beat++; run.when += 1 / speed; }
    while (run.queue[0]?.[1] <= t) { run.at = run.queue.shift(); strike(run.at[0]); } if (run.at) pos = run.at[0] + (reduced ? 0 : Math.min(1, (t - run.at[1]) * speed)); };
  const end = loop((t, dt) => { clock = t;
    if (run) keepTime(); else if (idle && seen) { const old = Math.floor(pos ?? 0); pos = (pos ?? 0) + dt * 5; if (Math.floor(pos) !== old) strike(Math.floor(pos) % N); pos %= N; }
    if (hop) { until = clock + .1; const far = (clock - hop.from) / .2; while (hop.sound && hop.next <= Math.min(4, far)) { const x = beatsOf(N, [hop.v.d, hop.v.a])[hop.next++]; strike(x); if (!run) tone(hop.v, now()); } if (far > (view ? 5 : 13)) hop = null; }
    if (wave) { until = clock + .6; const x = Math.min(N, (clock - wave.from) / wave.time * N); while (wave.x < x) { const v = strike(wave.x++); if (v && !wave.quiet) tone(v, now(), .8); } if (wave.x >= N) wave = null; }
    if (run && full && clock > full + 1.5) { full = 0; buttons(); }
    if (glide) { until = clock + .1; const { v, from, way, start } = glide, k = Math.min(1, (clock - start) / (.35 + Math.abs(way) * .025)); puzzle.turn = mod(Math.round(from + way * k * k * (3 - 2 * k)), N); if (k === 1) { glide = null; place(v, puzzle.turn); } }
    if (seen && (run || idle || clock < until)) wheel.redraw(); });
  const eye = new IntersectionObserver(e => { seen = e[e.length - 1].isIntersecting; if (seen) wheel.redraw(); }); eye.observe(wheel.el);
  const refresh = () => { until = clock + .6; };

  // ---- words
  const about = () => { refresh(); const n = crew.n, k = team.filter(v => v.in).length;
    if (puzzle) return aboutPuzzle();
    if (view) return tell(view.d === 1 ? 'This drummer strikes five beats in a row:' : `This drummer jumps ${view.d} beats each time:`, beatsOf(N, [view.d, view.a]).join(', ') + '.');
    if (k < n) { const v = team[k - 1]; return tell(`${k === 1 ? '1 drummer' : k + ' drummers'}, ${5 * k} of ${N} beats.`, run ? (v.d === 1 ? 'The new one strikes five in a row.' : `${k === 1 ? 'This' : 'The new'} one jumps ${v.d} beats each time.`) : 'Press Play and the others come in too.'); }
    if (run) return tell(`All ${word(n)} are in. Not a single gap!`, team.every(v => 4 * v.d < N) ? 'And everyone keeps a steady beat.' : 'And no two ever strike together.');
    tell(`${cap(word(n))} drummers share ${N === 60 ? 'sixty' : N} beats.`, 'Press Play: they come in one by one.'); };
  const aboutPuzzle = () => { const { now: v, gone, turn, fresh, over } = puzzle, left = gone.filter(u => !u.in);
    if (over) return tell('Not a single gap!', `Next time ${word(crew.missing)} drummers will be missing.`);
    const stuck = left.find(u => !room(u)); if (stuck && gone.some(u => u.mine)) return tell(`No room for the ${stuck.d} any more.`, 'Tap a drum that you placed, to lift it out.');
    if (fresh) return tell(fresh, gone.every(u => !u.mine) ? 'Drag the ring until all five strokes fall into gaps.' : `Now drag the ${v.d} until all five strokes fall into gaps.`); const f = fits(v.d, turn);
    tell(f === 5 ? 'All five strokes fit!' : `${f} of 5 strokes fit.`, f === 5 ? (grab ? 'Let go.' : 'Tap the ring to put it there.') : grab ? 'Keep turning.' : 'Keep dragging, or tap a gap for the big dot.'); };

  // ---- the puzzle: some drummers have lost their place; turn each one until all its strokes fall into gaps
  const fits = (d, a) => beatsOf(N, [d, a]).filter(x => !owner[x]).length, room = v => owner.some((_, a) => fits(v.d, a) === 5);
  const take = (v, fresh = '') => { puzzle.now = v; puzzle.fresh = fresh; let a = pick(N); for (let i = 0; i < 40 && fits(v.d, a) > 3; i++) a = pick(N); puzzle.turn = a; about(); };
  const riddle = () => { rest(); load(crew.loops[pick(crew.loops.length)], pick(N)); const k = Math.min(crew.missing, crew.n), gone = team.map(v => [random(), v]).sort((x, y) => x[0] - y[0]).slice(0, k).map(x => x[1]); for (const v of gone) { v.home = v.a; v.in = false; } map(); puzzle = { gone }; take(gone[0], `${cap(word(k))} drummers got lost.`); buttons(); };
  const place = (v, a) => { v.a = a; v.in = true; v.mine = true; map(); beatsOf(N, [v.d, a]).forEach((x, j) => { struck[x] = clock + j * .07; tone(v, now() + .02 + j * .07); }); v.hit = clock; const left = puzzle.gone.filter(u => !u.in);
    if (left.length) return take(left[0], `The ${v.d} is back.`); puzzle.now = null; puzzle.over = true; crew.missing = Math.min(crew.n, puzzle.gone.length + 1); wave = { from: clock + .45, x: 0, time: N / 24 }; buttons(); about(); };
  const settle = () => { const { now: v, turn } = puzzle; if (fits(v.d, turn) === 5) place(v, turn); else about(); };
  // "Show me one" turns the drummer to the place where it came from; whoever stands there by mistake has to leave again
  const help = () => { const v = puzzle.now, goal = v.home; for (const u of new Set(beatsOf(N, [v.d, goal]).map(x => owner[x]).filter(Boolean))) { u.in = u.mine = false; } map(); if (reduced) return place(v, goal); const from = puzzle.turn, far = mod(goal - from, N), way = far > N / 2 ? far - N : far; glide = { v, from, way, start: clock }; };

  // ---- fingers: tap a drum or a beat to meet its drummer; in the puzzle drag round the ring
  const finger = e => { const [x, y] = wheel.at(e), { cx, cy } = shape(); return { x, y, r: Math.hypot(x - cx, y - cy), beat: mod(Math.atan2(x - cx, cy - y) / 6.2832 * N, N) }; };
  const turning = f => puzzle?.now && f.r > shape().inner * .84;
  const tap = f => { const { seats, p, inner } = shape(), far = seats.map(([x, y]) => Math.hypot(f.x - x, f.y - y)), i = far.indexOf(Math.min(...far)), hit = far[i] < p * .75 && f.r < inner ? team.find(v => v.seat === i) : null; if (!hit && f.r < inner * .84) { view = null; return about(); }
    if (puzzle && !puzzle.over) { if (hit) { if (hit.mine) { hit.in = hit.mine = false; map(); take(hit, `The ${hit.d} is out again.`); } else if (!hit.in) take(hit, `Now the ${hit.d}.`); else { hit.hit = clock; tone(hit, now()); refresh(); } return; }
      let best = Math.round(f.beat) % N, near = 3; owner.forEach((v, x) => { const g = Math.min(mod(x - f.beat, N), mod(f.beat - x, N)); if (!v && g < near) { near = g; best = x; } }); puzzle.turn = best; puzzle.fresh = ''; return settle(); }
    const v = hit || owner[Math.round(f.beat) % N]; if (!v) return; if (!v.in) { if (run) join(v); return; }
    audio ||= sound(); if (idle) { idle = false; pos = null; } if (view === v) { view = hop = null; return about(); } view = v; hop = { v, from: clock, next: 0, sound: !run }; about(); };
  const down = e => { if (!e.isPrimary || glide) return; const f = finger(e); grab = { f, last: f.beat, sum: 0, turn: puzzle?.turn, ring: turning(f), moved: false }; if (grab.ring) wheel.el.setPointerCapture?.(e.pointerId); };
  const move = e => { if (!grab) return; const f = finger(e); if (!grab.moved && Math.hypot(f.x - grab.f.x, f.y - grab.f.y) < 8) return; grab.moved = true; if (!grab.ring || !puzzle?.now) return;
    const step = mod(f.beat - grab.last + N / 2, N) - N / 2; grab.sum += step; grab.last = f.beat; const to = mod(Math.round(grab.turn + grab.sum), N); if (to !== puzzle.turn) { puzzle.turn = to; puzzle.fresh = ''; if (audio) audio.pluck(puzzle.now.note, now(), .05, .06); about(); } };
  const drop = () => { const g = grab; grab = null; if (!g) return; if (!g.moved) tap(g.f); else if (g.ring && puzzle?.now) settle(); };
  wheel.el.addEventListener('pointerdown', down); wheel.el.addEventListener('pointermove', move); wheel.el.addEventListener('pointerup', drop); wheel.el.addEventListener('pointercancel', () => { grab = null; about(); });
  // the page still scrolls under a finger, except when it turns a drummer
  wheel.el.addEventListener('touchstart', e => { if (turning(finger(e.touches[0]))) e.preventDefault(); }, { passive: false });

  // ---- buttons
  const rest = () => { run = null; pos = null; idle = false; glide = null; play.textContent = 'Play'; };
  const play = button('Play', () => { if (run) { rest(); buttons(); return about(); } audio = sound(); rest(); play.textContent = 'Stop'; view = null;
    if (!puzzle && !waiting()) { for (const v of team) v.in = false; team[0].in = true; map(); hop = { v: team[0], from: clock }; } const first = Math.max(0, owner.findIndex(Boolean)); run = { beat: first, when: now() + .06, queue: [], last: first }; buttons(); about(); }, 'gold'); // start at a stroke, so that the button answers at once
  const next = button('Next drummer', () => { if (waiting()) join(waiting()); }), everyone = button('Everybody', () => { for (const v of team) v.in = true; join(team[team.length - 1]); hop = null; });
  const fresh = () => { puzzle = null; load(crew.loops[which % crew.loops.length]); if (run) { rest(); play.click(); } else { buttons(); about(); } };
  const other = button('Another rhythm', () => { which++; fresh(); }), quiz = button('Puzzle', riddle), again = button('Next puzzle', riddle, 'gold'), show = button('Show me one', () => { if (puzzle.now && !glide) help(); }), back = button('Back', () => { rest(); fresh(); }, 'alt');
  const row = el('div', { class: 'btns' }), buttons = () => { row.replaceChildren(play, ...(puzzle ? [puzzle.over ? again : show, back] : run && (waiting() || full) ? [next, everyone] : crew.loops.length > 1 ? [quiz, other] : [quiz])); next.disabled = everyone.disabled = !waiting(); play.className = puzzle?.over ? '' : 'gold'; };
  const tempo = slider('Speed', 3, 14, speed, v => { speed = v; }, v => v + ' beats a second'), size = choice(all.map(c => c.N + ' beats'), all.indexOf(crew), i => { crew = all[i]; which = 0; if (puzzle) riddle(); else fresh(); });
  tempo.style.cssText = 'display:flex;align-items:center;gap:14px'; tempo.firstChild.style.flex = 'none';
  root.append(say, wheel.el, row, tempo, size, el('p', { class: 'dim' }, 'The number on a drum is its jump: from each of its five strokes to the next. No two are the same. Tap a drum to hear it. No sound? Check the silent switch.'));
  load(crew.loops[0]); buttons(); about();
  return () => { rest(); end(); eye.disconnect(); wheel.stop(); };
};

// ---- the check
// A rhythm is right when every beat is struck exactly once, by as many drummers as promised, and no two of them use the same jump.
// (Jumping back is the same as jumping forward from the other end; and all jumps that cut the round into five equal parts give the same five strokes.)
const perfect = (n, rhythm) => { const N = 5 * n, seen = Array(N).fill(0), jumps = new Set();
  for (const [d, a] of rhythm) { const q = beatsOf(N, [d, a]), short = Math.min(mod(d, N), mod(-d, N)); if (new Set(q).size < 5) return false; for (const x of q) seen[x]++; jumps.add(5 * short % N ? short : n); }
  return rhythm.length === n && jumps.size === n && seen.every(k => k === 1); };
// How many rhythms are there for n drummers with jumps up to `longest`? Take the first empty beat, try every unused jump and every place in its drummer's five strokes.
// On a round the drummer who strikes beat 0 may as well start there: turning the round moves any of its five strokes to beat 0, so each such find counts five times.
// On a straight line the strokes may not run past the end. Beats are bits, in three words of thirty; jumps are bits too.
const countAll = async (n, longest, line, wait) => { const N = 5 * n, full = [0, 30, 60].map(k => 2 ** Math.max(0, Math.min(30, N - k)) - 1), through = Array.from({ length: N }, () => []); let count = 0, bit = 1, even = 0, todo = [], clock = performance.now(), worth = 1;
  for (let d = 1; d <= longest; d++) { if (!line && (d !== n && 5 * d % N === 0 || new Set(beatsOf(N, [d, 0])).size < 5)) continue;
    for (let a = 0; a < (line ? N - 4 * d : d === n ? n : N); a++) { const q = beatsOf(N, [d, a]), w = [0, 0, 0]; for (const x of q) w[x / 30 | 0] |= 1 << x % 30; for (const x of line ? [a] : q) if (x || !a) through[x].push([bit, ...w]); } bit <<= 1; if (d === n) even = bit >> 1; }
  const fill = (jumps, a, b, c, steps) => { const A = full[0] & ~a, B = full[1] & ~b, E = full[2] & ~c; if (!(A | B | E)) { count += worth; return; } if (!steps) { todo.push([jumps, a, b, c]); return; }
    for (const [j, p, q, r] of through[A ? 31 - Math.clz32(A & -A) : B ? 61 - Math.clz32(B & -B) : 91 - Math.clz32(E & -E)]) if (!(jumps & j || a & p || b & q || c & r)) fill(jumps | j, a | p, b | q, c | r, steps - 1); };
  for (const [j, p, q, r] of through[0]) { worth = line || j === even ? 1 : 5; todo = []; fill(j, p, q, r, 1);
    for (const start of todo) { fill(...start, 99); if (performance.now() - clock > 30) { await wait(0); clock = performance.now(); } } } return count; }; // with pauses for the screen

Checks['12'] = async (data, say, kit) => { const { fmt, wait } = kit, { counts, lineNoneUpTo } = known(data);
  for (const { n, N, loops } of crews(data)) { const longest = Math.max(...loops.flat().map(v => v[0])), steady = 4 * longest < N;
    await say(`${loops.length === 1 ? 'The rhythm' : loops.length === 2 ? 'Both rhythms' : `All ${loops.length} rhythms`} for ${n} drummers here: each of the ${N} beats is struck exactly once and no two drummers use the same jump.${steady ? ` Everyone is done within one round: the longest jump is ${longest}, and four of them make ${4 * longest}.` : ''}`, loops.every(l => perfect(n, l))); }
  const found = []; for (let n = 2; n <= 8; n++) found.push(await countAll(n, 5 * n / 2, false, wait));
  await say(`Counted all rhythms for 2 to 8 drummers from scratch: ${found.map((c, i) => fmt(c / (5 * i + 10))).join(', ')}, when turning the round does not make a new one. So nobody can do it with fewer than six.`, found.every((c, i) => c === counts[i + 2]) && found.slice(0, 4).every(c => !c) && found[4] > 0);
  let none = 0; for (let n = 2; n <= 11; n++) none += await countAll(n, (5 * n - 1) / 4, false, wait); await say('If everyone must be done within one round: a complete search finds nothing for 2 to 11 drummers.', none === 0);
  none = 0; for (let n = 2; n <= 16; n++) none += await countAll(n, (5 * n - 1) / 4, true, wait); await say('On a straight line instead of a round: a complete search finds nothing for 2 to 16 drummers.', none === 0);
  await say(`Not checked here: the number of rhythms for 12 drummers${lineNoneUpTo ? ` and that the straight line stays impossible up to ${lineNoneUpTo} drummers` : ''}. Those searches needed a larger computer.`);
};
}
