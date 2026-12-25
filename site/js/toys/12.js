// Twelve drummers: sixty beats on a circle. Every drummer strikes five of them, always the same jump apart, and no two drummers use the same jump.
{
const T = () => Stitch.THREAD, mod = (x, n) => ((x % n) + n) % n;
const beatsOf = (N, [d, a]) => [0, 1, 2, 3, 4].map(j => mod(a + j * d, N));
// The steady drummer (jump N/5) comes first if there is one, then long jumps to short ones, and those that go round more than once at the end.
const inOrder = (N, loop) => { const rank = d => d === N / 5 ? -999 : 4 * d < N ? -d : d; return [...loop].sort((x, y) => rank(x[0]) - rank(y[0])); };
// Adapter: everything this toy takes from days/12-drummers/data.json
const crews = data => [[6, data.loops6 || (data.loop6 && [data.loop6])], [12, data.loops12], [21, data.loops21 || (data.loop21 && [data.loop21])]].filter(c => c[1]?.length)
  .map(([n, loops]) => ({ n, N: 5 * n, loops: loops.map(l => inOrder(5 * n, l)).sort((x, y) => (y[0][0] === n) - (x[0][0] === n)) }));

Toys['12'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, canvas, loop, sound, reduced, rng } = kit, all = crews(data), random = rng(12);
  const colours = [T().Y, T().R, T().W, C.blue, T().O, T().L, T().P, T().B, T().N, T().I, T().K, T().D], strand = [T().Y, C.red, T().W, C.blue, T().O, T().L, T().P, C.blue, T().O, T().I, C.pink, C.red], thread = colours.map(c => Stitch.sprite(['Y'], 26, { Y: c })), hole = Stitch.sprite(['Y'], 26, { Y: '#0c3b2f' });
  let crew = all.find(c => c.n === 12) || all[0], which = 0, drummers = [], owner = [], playing = 0, picked = -1, stop = null, pos = -1, next = 0, slow = false, puzzle = null, level = 2, wave = null;
  const word = k => ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten', 'eleven', 'twelve'][k] || String(k), cap = s => s[0].toUpperCase() + s.slice(1);
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:clamp(2.9em, (380px - 100vw) * 99, 4.35em)' }), tell = (...t) => say.replaceChildren(...t), b = t => el('b', {}, t);
  const map = () => { owner = Array(crew.N).fill(-1); drummers.forEach((v, i) => { if (i < playing) for (const x of beatsOf(crew.N, v)) owner[x] = i; }); };
  const wheel = canvas(1, (g, w) => {
    const N = crew.N, mid = w / 2, s = Math.min(28, w * 2.72 / N), rows = Math.max(1, Math.round(29 / s)), deep = s * rows, R = mid - 7, inner = R - deep - 5, ang = x => x / N * 2 * Math.PI - Math.PI / 2, at = (x, r) => [mid + r * Math.cos(ang(x)), mid + r * Math.sin(ang(x))];
    g.fillStyle = C.deep; g.beginPath(); g.arc(mid, mid, mid - 1, 0, 7); g.fill(); g.fillStyle = C.felt; g.beginPath(); g.arc(mid, mid, inner + 1, 0, 7); g.fill();
    // every drummer's four jumps are threads across the drum; the thread that has been played last shines
    const web = (v, r = inner) => { g.beginPath(); beatsOf(N, v).forEach((x, i) => g[i ? 'lineTo' : 'moveTo'](...at(x, r))); g.stroke(); }, chosen = picked >= 0 ? drummers[picked] : puzzle?.try;
    g.lineJoin = g.lineCap = 'round'; if (!chosen) for (let i = 0; i < playing; i++) { g.strokeStyle = strand[i % 12]; g.globalAlpha = .8; g.lineWidth = 2; web(drummers[i]); } g.globalAlpha = 1;
    if (pos >= 0 && !chosen) for (let k = 0; k < 3; k++) { const x = mod(Math.floor(pos) - k, N), o = owner[x]; if (o < 0) continue; const q = beatsOf(N, drummers[o]), i = q.indexOf(x); if (i > 3) continue; g.strokeStyle = strand[o % 12]; g.lineWidth = 5 - k; g.globalAlpha = 1 - k * .25; g.beginPath(); g.moveTo(...at(x, inner)); g.lineTo(...at(q[i + 1], inner)); g.stroke(); } g.globalAlpha = 1;
    if (chosen) { const q = beatsOf(N, chosen); g.strokeStyle = C.gold; g.lineWidth = 3.5; web(chosen); q.forEach((x, i) => { g.fillStyle = C.gold; g.beginPath(); g.arc(...at(x, inner), i ? 4 : 7, 0, 7); g.fill(); });
      g.fillStyle = C.white; g.font = '600 15px Schibsted Grotesk, sans-serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; const near = q.some((x, i) => q.some((y, j) => i !== j && Math.min(mod(x - y, N), mod(y - x, N)) < N / 14)); q.forEach((x, i) => { if (!near || !i || i === 4) g.fillText(x, ...at(x, inner - 21)); }); }
    if (pos >= 0) { const x = reduced ? Math.floor(pos) : pos; g.strokeStyle = C.white; g.lineWidth = 2.5; g.beginPath(); g.moveTo(...at(x, inner - w * .1)); g.lineTo(...at(x, inner)); g.stroke(); }
    for (let x = 0; x < N; x++) { const o = owner[x], since = pos < 0 ? 99 : mod(pos - x, N), lift = o < 0 ? 0 : Math.max(0, 1 - since / 2.5) + (wave === null ? 0 : Math.max(0, 1 - Math.abs(wave * (N + 8) - 4 - x) / 4)), z = s * (1 + .4 * Math.min(1, lift));
      g.save(); g.translate(...at(x, R - deep / 2)); g.rotate(ang(x)); g.globalAlpha = o >= 0 && picked >= 0 && o !== picked && lift < .4 ? .35 : 1; for (let k = 0; k < rows; k++) g.drawImage(o < 0 ? hole : thread[o % 12], (k - rows / 2) * z, -z / 2, z, z); g.restore();
    }
    for (const x of puzzle ? [puzzle.first, puzzle.wrong] : []) if (x != null) { g.save(); g.translate(...at(x, R - deep / 2)); g.rotate(ang(x)); g.strokeStyle = puzzle.first === x ? C.gold : C.white; g.lineWidth = 3; g.strokeRect(-deep / 2 - 1.5, -s / 2 - 1.5, deep + 3, s + 3); g.restore(); } // last, or the next stitch would cover them
  }, 'A drum with the beats of the round on its rim and a thread for every jump');

  // sound: long jumps are big drums, short jumps small ones; the chosen drummer is heard above the rest
  const NOTES = [82.4, 98, 110, 130.8, 146.8, 164.8, 196, 220, 261.6, 293.7, 329.6, 392];
  const strike = (s, x, t) => { const o = owner[x]; if (o < 0) return; const f = NOTES[o % 12], loud = (picked < 0 ? 1 : o === picked ? 1.25 : .28) * (f > 210 ? .75 : 1); if (f > 210) s.pluck(f, t, .24 * loud, .22); s.drum(f, t, .42 * loud); };
  const rest = () => { stop?.(); stop = null; pos = -1; play.textContent = 'Play'; };
  const start = () => { const s = sound(); let from = (s ? s.now : 0) + .12; next = 0; play.textContent = 'Stop'; stop = loop(t => { const now = s ? s.now : t, rate = slow ? 3.5 : 8; if (now - from > next / rate + .4 || start.rate !== rate) { from = now + .05 - next / rate; start.rate = rate; }
    while (from + next / rate < now + .14) { if (s) strike(s, next % crew.N, Math.max(now, from + next / rate)); next++; } pos = Math.max(0, (now - from) * rate); wheel.redraw(); }); start.rate = slow ? 3.5 : 8; };
  const play = button('Play', () => { if (stop) rest(); else start(); wheel.redraw(); }, 'gold');

  const about = () => { const n = crew.n, N = crew.N;
    if (picked >= 0) { const [d] = drummers[picked], q = beatsOf(N, drummers[picked]); tell(b(d === 1 ? 'This drummer plays five beats in a row: ' : `This drummer jumps ${d} beats each time: `), q.join(', ') + (4 * d >= N ? ', round and round.' : '.')); }
    else if (puzzle) tell(b(`${cap(word(puzzle.missing))} ${puzzle.missing === 1 ? 'drummer is' : 'drummers are'} missing. `), puzzle.first == null ? 'Tap an empty beat, then that drummer’s next one.' : `From beat ${puzzle.first}: where does this drummer strike next?`);
    else if (playing < n) tell(b(`${cap(word(playing))} ${playing === 1 ? 'drummer strikes' : 'drummers strike'} ${5 * playing} of the ${N} beats. `), 'Add the others.');
    else tell(b(`${cap(word(n))} drummers, ${N} beats. `), drummers.every(v => 4 * v[0] < N) ? 'Everyone keeps a steady beat, and no two ever strike together.' : 'Each beat is struck once. Tap one to see its drummer.'); wheel.redraw(); };
  const setUp = () => { drummers = crew.loops[which % crew.loops.length]; playing = crew.n; picked = -1; puzzle = null; count.replaceWith(count = makeCount()); map(); layout(); about(); };
  const makeCount = () => { const e = stepper('Drummers', Array.from({ length: crew.n }, (_, i) => i + 1), crew.n - 1, v => { playing = v; picked = -1; map(); about(); }); e.append(pace); return e; };

  // the puzzle: some drummers are gone; two taps on empty beats fix the start and the jump, the other three strokes follow
  const begin = () => { const keep = crew.loops[Math.floor(random() * crew.loops.length)], order = keep.map((v, i) => [random(), i]).sort((x, y) => x[0] - y[0]).map(x => x[1]), k = Math.min(level, crew.n - 1), gone = order.slice(0, k);
    drummers = [...keep.filter((v, i) => !gone.includes(i))]; puzzle = { missing: k, answers: gone.map(i => keep[i]), base: drummers.length, first: null }; playing = drummers.length; picked = -1; map(); layout(); about(); };
  const finish = () => { const k = puzzle.asked; puzzle = null; picked = -1; level = Math.min(k + 1, 5); map(); layout(); tell(b('Not a single gap. '), `Next time ${word(level)} drummers will be missing.`);
    waves.splice(0).forEach(f => f()); const s = sound(); let x = 0, part = 0;
    const end = loop((t, dt) => { part += dt / 1.2; while (s && x < Math.min(1, part) * crew.N) strike(s, x++, s.now + .03); wave = reduced || part >= 1 ? null : part; if (part >= 1) end(); wheel.redraw(); }); waves.push(end); }, waves = []; // sound beat by beat: leaving the door ends it at once
  const add = v => { puzzle.asked ??= puzzle.missing; drummers.push(v); playing = drummers.length; puzzle.missing--; puzzle.first = puzzle.wrong = puzzle.try = null; picked = drummers.length - 1; map(); layout(); if (!puzzle.missing) return finish(); const [d] = v; tell(b(`Yes, a jump of ${d}. `), `${cap(word(puzzle.missing))} more to find.`); wheel.redraw(); };
  const used = d => drummers.some(u => u[0] === d || 5 * d % crew.N === 0 && 5 * u[0] % crew.N === 0);
  const guess = x => { const N = crew.N; picked = -1; puzzle.wrong = null; if (puzzle.first === x) { puzzle.first = puzzle.try = null; return about(); } if (puzzle.first == null) { puzzle.first = x; puzzle.try = null; return about(); }
    let d = mod(x - puzzle.first, N), a = puzzle.first; if (2 * d > N) { d = N - d; a = mod(a - 4 * d, N); } const v = [d, a], q = beatsOf(N, [mod(x - puzzle.first, N), puzzle.first]), bad = q.find(y => owner[y] >= 0), same = used(d);
    if (bad === undefined && new Set(q).size === 5 && !same) return add(v);
    puzzle.try = [mod(x - puzzle.first, N), puzzle.first]; puzzle.wrong = bad ?? null; puzzle.first = null; tell(b('Not quite. '), bad !== undefined ? `With this jump beat ${bad} would come too, and it is taken.` : new Set(q).size < 5 ? 'With this jump the drummer comes back too early.' : `Another drummer jumps ${d} beats already.`); wheel.redraw(); };
  wheel.el.addEventListener('click', e => { const [x, y] = wheel.at(e), m = wheel.w / 2, N = crew.N, turn = mod((Math.atan2(y - m, x - m) + Math.PI / 2) / (2 * Math.PI) * N, N), far = Math.hypot(x - m, y - m) / m, near = Math.round(turn) % N;
    if (far < .2) { picked = -1; if (puzzle) puzzle.try = puzzle.wrong = null; return about(); }
    if (puzzle) { let best = -1, gap = 2.2; owner.forEach((o, i) => { const g = Math.min(mod(i - turn, N), mod(turn - i, N)); if (o < 0 && g < gap) { gap = g; best = i; } }); if (best >= 0) return guess(best); }
    picked = owner[near] === picked ? -1 : owner[near]; if (puzzle) puzzle.try = puzzle.wrong = null; about(); });

  const pace = button('Slow', () => { slow = !slow; pace.setAttribute('aria-pressed', slow); }, 'alt'); pace.setAttribute('aria-pressed', 'false');
  const other = button('Another rhythm', () => { which++; setUp(); }), riddle = button('Puzzle', begin);
  const show = button('Show me one', () => { const free = v => !used(v[0]) && beatsOf(crew.N, v).every(x => owner[x] < 0), v = puzzle.answers.find(free); if (v) add(v); else tell('One of your drummers is in the way. Take the last one back.'); }), undo = button('Take back', () => { if (drummers.length > puzzle.base) { drummers.pop(); playing = drummers.length; puzzle.missing++; } puzzle.first = puzzle.try = puzzle.wrong = null; picked = -1; map(); layout(); about(); }), quit = button('Leave the puzzle', () => setUp(), 'alt');
  const row = el('div', { class: 'btns' }), crewRow = choice(all.map(c => `${c.N} beats`), all.indexOf(crew), i => { crew = all[i]; which = 0; level = 2; setUp(); });
  let count = el('div'); const layout = () => { row.replaceChildren(...(puzzle ? [play, show, undo] : [play, riddle, crew.loops.length > 1 ? other : ''])); if (puzzle) undo.disabled = drummers.length === puzzle.base; count.style.display = puzzle ? 'none' : ''; crewRow.style.display = puzzle || all.length < 2 ? 'none' : ''; quit.style.display = puzzle ? '' : 'none'; };
  root.append(say, wheel.el, row, count, crewRow, el('div', { class: 'btns' }, quit), el('p', { class: 'dim' }, 'A drummer always jumps ahead by the same number of beats, four times. No two drummers use the same jump. No sound? Check the silent switch.'));
  setUp();
  return () => { rest(); waves.forEach(f => f()); wheel.stop(); };
};

// ---- the check
// Is this a perfect loop? Every beat once, five different beats per drummer, and all jumps different (all jumps that divide the round into five sound the same).
const perfect = (n, loop) => { const N = 5 * n, seen = Array(N).fill(0), jumps = new Set(); for (const [d, a] of loop) { const q = beatsOf(N, [d, a]); if (new Set(q).size < 5) return false; for (const x of q) seen[x]++; const j = Math.min(mod(d, N), mod(-d, N)); jumps.add(5 * j % N ? j : n); }
  return loop.length === n && jumps.size === n && seen.every(c => c === 1); };
// All loops for n drummers: take the first empty beat and try every unused jump and every place in the drummer's five strokes. Beats are bits (0-29 and 30 on), jumps too.
const countLoops = async (n, wait) => { const N = 5 * n, through = Array.from({ length: N }, () => []), full = [N < 30 ? 2 ** N - 1 : 2 ** 30 - 1, N < 30 ? 0 : 2 ** (N - 30) - 1]; let total = 0, bit = 1;
  for (let d = 1; 2 * d < N; d++) { if (d !== n && (5 * d % N === 0 || new Set(beatsOf(N, [d, 0])).size < 5)) continue;
    for (let a = 0; a < (d === n ? n : N); a++) { let low = 0, high = 0; const q = beatsOf(N, [d, a]); for (const x of q) if (x < 30) low |= 1 << x; else high |= 1 << x - 30; for (const x of q) through[x].push([bit, low, high]); } bit <<= 1; }
  const go = (used, low, high) => { const l = full[0] & ~low, h = full[1] & ~high; if (!l && !h) { total++; return; } const x = l ? 31 - Math.clz32(l & -l) : 61 - Math.clz32(h & -h);
    for (const [j, lo, hi] of through[x]) if (!(used & j || low & lo || high & hi)) go(used | j, low | lo, high | hi); };
  for (const [j, lo, hi] of through[0]) { go(j, lo, hi); await wait(0); } return total; };
// On a straight line the first empty beat must be somebody's first stroke. `first` is the jump of the drummer who strikes beat 0.
const countLine = (n, first) => { const N = 5 * n, taken = new Uint8Array(N), used = new Uint8Array(N); let total = 0; const go = left => { if (!left) { total++; return; } let x = 0; while (taken[x]) x++;
  for (let d = 1; x + 4 * d < N; d++) if ((x || d === first) && !used[d] && !taken[x + d] && !taken[x + 2 * d] && !taken[x + 3 * d] && !taken[x + 4 * d]) { for (let j = 0; j < 5; j++) taken[x + j * d] = 1; used[d] = 1; go(left - 1); used[d] = 0; for (let j = 0; j < 5; j++) taken[x + j * d] = 0; } }; go(n); return total; };

Checks['12'] = async (data, say, kit) => { const { fmt, wait } = kit;
  for (const { n, N, loops } of crews(data)) await say(`${loops.length === 1 ? 'The rhythm' : `All ${loops.length} rhythms`} for ${n} drummers here: each of the ${N} beats is struck exactly once, and no two drummers use the same jump.`, loops.every(l => perfect(n, l)));
  const known = data.counts || {}; let ok = true, text = []; for (let n = 2; n <= 8; n++) { const c = await countLoops(n, wait); ok &&= known[n] === c; text.push(c); }
  await say(`Counted every rhythm for 2 to 8 drummers from scratch: ${text.join(', ')}. So nobody can do it with fewer than six.`, ok && text.slice(0, 4).every(c => !c) && text[4] > 0);
  let none = true; for (let n = 2; n <= 16; n++) for (let d = 1; 4 * d < 5 * n; d++) { none &&= countLine(n, d) === 0; await wait(0); } await say('On a straight line instead of a circle: no rhythm at all for 2 to 16 drummers.', none);
  await say(`Not checked here: the larger searches${data.line_none_up_to ? `, for example that the straight line stays impossible up to ${data.line_none_up_to} drummers` : ''}. They took a larger computer.`);
};
}
