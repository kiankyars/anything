// The star on the tree: a number on every tip and every crossing, and every line of four has the same sum.
{
const TAU = Math.PI * 2, range = n => Array.from({ length: n }, (_, i) => i), WORDS = ['No', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven', 'Eight', 'Nine', 'Ten', 'Eleven', 'Twelve', 'Thirteen', 'Fourteen', 'Fifteen'];
// A star with n tips is a list of 2n numbers: first the tips, then the crossings, both clockwise. Line i starts at tip i, passes the crossings i and i+1 and ends at tip i+2.
const linesOf = n => range(n).map(i => [i, n + i, n + (i + 1) % n, (i + 2) % n]), goalOf = n => 4 * n + 2;
const sumsOf = (n, at) => linesOf(n).map(l => l.reduce((s, k) => s + at[k], 0)), rightOf = (n, at) => sumsOf(n, at).filter(s => s === goalOf(n)).length;
// the only place that knows how data.json is laid out
const book = data => ({ count: n => data.counts[n], fresh: data.new, stars: [...data.stars.flatMap(s => s.examples.map(e => [s.n, e.flat()])), ...data.calm_stars.examples.map(e => [data.calm_stars.n, e.flat()])],
  runs: data.runs.map(r => ({ n: r.n, parts: r.stages.map(s => 2 * s.S + s.H) })) }); // every star is met twice in a big count, hence the halves further down

// Five tips can never be magic: 3 right lines are the most. (Not 4: every number is on two lines, so the five sums together are 2 * 55 = 5 * 22, and with four right the fifth is right too.)
const most = n => n === 5 ? 3 : n;
const shuffle = (list, rnd) => { for (let i = list.length - 1; i > 0; i--) { const j = rnd() * (i + 1) | 0; [list[i], list[j]] = [list[j], list[i]]; } return list; };
// A new magic star, found on this phone: go around the star, each line leaves one free choice. In a dead end step back, after many dead ends start again.
const find = (n, rnd = Math.random) => { const N = 2 * n, M = goalOf(n), P = [], Q = [], used = []; let steps = 0, order;
  if (n === 5) { do order = shuffle(range(10).map(x => x + 1), rnd); while (rightOf(5, order) < 3); return order; }
  const go = i => { const rest = M - P[i] - Q[i]; if (i === n - 2) { const q = Q[n - 1] = rest - P[0]; return q > 0 && q <= N && !used[q]; } if (steps++ > 4000) return false;
    for (const q of order) { const p = rest - q; if (p > 0 && p <= N && p !== q && !used[p] && !used[q]) { used[p] = used[q] = true; Q[i + 1] = q; P[i + 2] = p; if (go(i + 1)) return true; used[p] = used[q] = false; } } return false; };
  do { steps = 0; used.fill(false); order = shuffle(range(N).map(x => x + 1), rnd); [P[0], P[1], Q[0]] = order; used[P[0]] = used[P[1]] = used[Q[0]] = true; } while (!go(0)); return [...P.slice(0, n), ...Q.slice(0, n)]; };
// mix up some pairs of beads, never two that share a line
const mix = (n, star, pairs, rnd = Math.random) => { const lines = linesOf(n); for (;;) { const at = star.slice(), free = shuffle(range(2 * n), rnd), swapped = [];
  while (free.length > 1 && swapped.length < pairs) { const a = free.pop(), j = free.findIndex(b => !lines.some(l => l.includes(a) && l.includes(b))); if (j < 0) continue; const [b] = free.splice(j, 1); [at[a], at[b]] = [at[b], at[a]]; swapped.push([a, b]); }
  if (swapped.length === pairs && rightOf(n, at) < most(n)) return { at, swapped }; } };

// Where everything goes. With ten tips or more the crossings would crowd the tips, so they move inwards, and the threads sag like garlands.
const shape = (n, w, h) => { const u = Math.min(w, h), b = u * (.062 - .0017 * (n - 6)), edge = b + u * .014, half = Math.PI / n, angle = k => TAU * k / n - TAU / 4, xs = range(n).map(k => Math.cos(angle(k))), ys = range(n).map(k => Math.sin(angle(k)));
  const R = Math.min((w / 2 - edge) / Math.max(...xs), (h - 2 * edge) / (Math.max(...ys) - Math.min(...ys))), cx = w / 2, cy = h / 2 - R * (Math.max(...ys) + Math.min(...ys)) / 2, polar = (r, a) => [cx + r * Math.cos(a), cy + r * Math.sin(a)];
  const ring = R * Math.min(Math.cos(2 * half) / Math.cos(half), .82 - .024 * (n - 9)), chord = R * Math.cos(2 * half), t = (1 - ring * Math.sin(half) / (R * Math.sin(2 * half))) / 2, dip = (chord - ring * Math.cos(half)) / (4 * t * (1 - t)); // a thread is a parabola through its four beads
  const x = ring * Math.sin(half), room = b + 11, off = i => 6 + 10 * Math.abs(Math.cos(angle(i))) + 7 * Math.abs(Math.sin(angle(i))), side = i => n === 5 ? chord + off(i) : Math.min(chord - dip - off(i), x < room ? ring * Math.cos(half) - Math.sqrt(room * room - x * x) : 999); // how far from the middle a sum is written: clear of its thread and of the beads
  const beads = range(2 * n).map(k => k < n ? polar(R, angle(k)) : polar(ring, angle(k - n + .5))), threads = range(n).map(i => [beads[i], polar(chord - 2 * dip, angle(i + 1)), beads[(i + 2) % n]]), path = new Path2D(), part = (a, c, s) => a.map((v, j) => v + (c[j] - v) * s);
  path.moveTo(...beads[0]); range(n).forEach(i => { path.quadraticCurveTo(...part(threads[i][0], threads[i][1], t), ...beads[n + i]); const [, c, q] = threads[(i + n - 1) % n]; path.quadraticCurveTo(...part(c, q, 1 - t), ...q); }); path.closePath(); // the outline follows the threads from bead to bead
  return { n, w, h, u, b, R, cx, cy, heart: n === 5 ? chord - 6 : side(0) - 12, beads, threads, path, tags: range(n).map(i => polar(side(i + 1), angle(i + 1))) }; };

Toys['star'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, reduced, fmt, rng } = kit, T = Stitch.THREAD, night = Stitch.shade(T.B, .42), dusk = Stitch.shade(T.B, .8), facts = book(data), level = {};
  let n = 6, M = 26, lines = linesOf(n), star = facts.stars.find(s => s[0] === n)[1], at = star, sums = sumsOf(n, at), mode = 'show', pairs = 0, used = 0, helped = false; // star = the solution, at = the beads as they are now
  let picked = -1, asked = -1, ring = [], fly = null, cords = lines.map(() => 1), gold = 1, cheer = 1, stop = null, geo = null, stitched = null, discs = {}, timer = 0;

  // ---- the picture
  const sharp = () => Math.min(3, devicePixelRatio || 1), circle = (g, x, y, r) => { g.beginPath(); g.arc(x, y, r, 0, TAU); }, ease = t => t * t * (3 - 2 * t);
  const layout = (w, h) => { if (geo && geo.w === w && geo.h === h && geo.n === n) return geo; geo = shape(n, w, h); discs = {}; const d = sharp(), s = geo.u / Math.round(geo.u / 9.5);
    stitched = el('canvas', { width: Math.round(w * d), height: Math.round(h * d) }); const g = stitched.getContext('2d'); g.scale(d, d); g.clip(geo.path); // the golden star is stitched once and then only copied
    for (let y = geo.cy % s - s; y < h; y += s) for (let x = geo.cx % s - s; x < w; x += s) if (Math.hypot(x + s / 2 - geo.cx, y + s / 2 - geo.cy) < geo.R) Stitch.stitch(g, x, y, s, T.Y); return geo; };
  const disc = (colour, r) => discs[colour] ||= (() => { const d = sharp() * 1.2, c = el('canvas', { width: Math.ceil(2 * r * d), height: Math.ceil(2 * r * d) }), g = c.getContext('2d'); g.scale(d, d); // a round piece of felt with a seam
    g.fillStyle = Stitch.shade(colour, .5); circle(g, r, r, r); g.fill(); g.fillStyle = colour; circle(g, r, r, r - 1.6); g.fill(); g.strokeStyle = Stitch.shade(colour, .72); g.lineWidth = 1.3; const seam = TAU * (r - 4.2) / 16; g.setLineDash([seam * .55, seam * .45]); circle(g, r, r, r - 4.2); g.stroke(); return c; })();
  const thread = (g, [p, c, q]) => { g.beginPath(); g.moveTo(...p); g.quadraticCurveTo(...c, ...q); g.stroke(); };
  const cord = (g, [p, c, q], t, colour, width) => { const mix = (a, b) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t], a = mix(p, c), part = [p, a, mix(a, mix(c, q))], k = Math.round(Math.hypot(q[0] - p[0], q[1] - p[1]) / 5.5); // the first part t of a twisted cord
    g.lineCap = 'round'; g.strokeStyle = Stitch.shade(colour, .45); g.lineWidth = width + 2.4; thread(g, part); g.strokeStyle = colour; g.lineWidth = width; thread(g, part); g.strokeStyle = Stitch.shade(colour, .68); g.lineWidth = 1.3; g.lineCap = 'butt'; g.beginPath();
    for (let i = 1; i <= k * t; i++) { const s = i / k, [x, y] = [0, 1].map(j => (1 - s) ** 2 * p[j] + 2 * s * (1 - s) * c[j] + s * s * q[j]), way = Math.atan2((1 - s) * (c[1] - p[1]) + s * (q[1] - c[1]), (1 - s) * (c[0] - p[0]) + s * (q[0] - c[0])) + .8, X = Math.cos(way) * width * .62, Y = Math.sin(way) * width * .62; g.moveTo(x - X, y - Y); g.lineTo(x + X, y + Y); } g.stroke(); };
  const words = (g, text, x, y, size, colour, weight = 700) => { g.fillStyle = colour; g.font = `${weight} ${size}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(text, x, y + size * .06); };
  const pic = canvas(w => Math.min(w, 520), (g, w, h) => {
    const { b, beads, tags, heart, threads, path, cx, cy, R, u } = layout(w, h), t = fly ? ease(Math.min(1, fly.t)) : 1, wide = Math.max(4.5, u * .015);
    const where = k => { const to = beads[k]; if (!fly || !fly.from.has(k)) return to; const q = fly.from.get(k), a = q < 0 ? [cx, cy] : beads[q], bow = q < 0 ? 0 : .22 * Math.sin(Math.PI * t), dx = to[0] - a[0], dy = to[1] - a[1]; return [a[0] + dx * t - dy * bow, a[1] + dy * t + dx * bow]; };
    const loose = i => fly && lines[i].some(k => fly.from.has(k)), mine = i => picked >= 0 && lines[i].includes(picked) || asked === i, high = k => (k === picked ? 2 : 0) + (fly?.from.has(k) ? 1 : 0);
    const scene = golden => {
      const rnd = rng(4), step = u / 6; g.fillStyle = night; g.fillRect(0, 0, w, h); g.strokeStyle = golden ? T.Y : C.white; g.lineWidth = golden ? 1.8 : 1.2; g.globalAlpha = golden ? .95 : .45; g.beginPath(); // the night sky
      for (let y = 0; y < h; y += step) for (let x = 0; x < w; x += step) { const X = x + (.15 + rnd() * .7) * step, Y = y + (.15 + rnd() * .7) * step, s = (1.3 + rnd() * 2.2) * (golden ? 1.6 : 1); g.moveTo(X - s, Y); g.lineTo(X + s, Y); g.moveTo(X, Y - s); g.lineTo(X, Y + s); } g.stroke(); g.globalAlpha = 1;
      if (golden) g.drawImage(stitched, 0, 0, w, h); else { g.fillStyle = dusk; g.fill(path); }
      if (!golden) lines.forEach((l, i) => { if (cords[i] === 1) return; g.strokeStyle = mine(i) ? C.white : 'rgba(255,250,245,.62)'; g.lineWidth = mine(i) ? 4 : 2; g.lineCap = 'butt'; g.setLineDash(mine(i) ? [] : [6, 5]); thread(g, threads[i]); g.setLineDash([]); });
      lines.forEach((l, i) => { if (golden) cord(g, threads[i], 1, mine(i) ? T.W : T.R, wide); else if (cords[i]) cord(g, threads[i], cords[i], mine(i) ? T.O : T.Y, wide); });
      if (!golden) lines.forEach((l, i) => { if (sums[i] !== M && !loose(i)) words(g, sums[i], ...tags[i], Math.max(14, b * .74) * (mine(i) ? 1.25 : 1), mine(i) ? T.Y : C.white); });
      const size = Math.min(u * .16, heart * .82), ink = golden ? T.D : C.white; words(g, M, cx, cy - size * .16, size, ink, 800); words(g, 'every line', cx, cy + size * .56, Math.max(12, size * .33), ink);
      for (const k of range(2 * n).sort((a, c) => high(a) - high(c))) { const [x, y] = where(k), good = lines.every((l, i) => !l.includes(k) || cords[i] === 1), pop = Math.min(1, Math.max(0, cheer * 2.2 - Math.hypot(beads[k][0] - cx, beads[k][1] - cy) / R)), r = b * (k === picked ? 1.22 : 1 + .22 * Math.sin(Math.PI * pop) + (fly?.from.get(k) >= 0 ? .16 * Math.sin(Math.PI * t) : 0));
        g.drawImage(disc(k === picked ? T.R : good && !golden ? T.Y : T.W, b), x - r, y - r, 2 * r, 2 * r); words(g, at[k], x, y, r * 1.02, k === picked ? C.white : C.ink);
        const chosen = ring.includes(k); if (!fly && (chosen || asked >= 0 && lines[asked].includes(k))) { g.strokeStyle = chosen ? T.Y : C.white; g.lineWidth = 3; if (chosen) g.setLineDash([5, 4]); circle(g, x, y, r + 3); g.stroke(); g.setLineDash([]); } }
    };
    if (gold < 1) scene(false); if (gold > 0) { g.save(); if (gold < 1) { circle(g, cx, cy, ease(gold) * Math.hypot(w, h) / 2); g.clip(); } scene(true); g.restore(); }
  }, 'A star with a number on every tip and every crossing');

  // ---- everything that moves: first the beads fly, then the right lines turn to gold, then the whole star
  const settle = dt => { if (fly) { fly.t += dt / fly.time; if (fly.t < 1) return true; fly = null; }
    let busy = false; sums.forEach((s, i) => { if (s === M && cords[i] < 1) { cords[i] = Math.min(1, cords[i] + dt / .35); busy = true; } }); if (busy) return true;
    if (mode !== 'play' && cheer < 1) { cheer = Math.min(1, cheer + dt / .9); if (sums.every(s => s === M)) gold = cheer; return true; } return false; };
  const wake = () => { if (reduced) while (settle(9)); else if (!stop) stop = loop((t, dt) => { if (!settle(dt)) { stop(); stop = null; } pic.redraw(); }); talk(); pic.redraw(); };
  const move = (next, time, burst) => { const old = at; at = next; sums = sumsOf(n, at); picked = asked = -1; ring = []; gold = cheer = 0; cords = sums.map((s, i) => s === M && cords[i] === 1 && !burst ? 1 : 0);
    fly = { t: 0, time, from: new Map(range(2 * n).filter(k => burst || at[k] !== old[k]).map(k => [k, burst ? -1 : old.indexOf(at[k])])) }; };

  // ---- the words: never more than two lines on a small phone
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), bold = t => el('b', {}, t), far = d => d ? `${Math.abs(d)} too ${d > 0 ? 'much' : 'little'}` : 'right';
  const talk = () => { const good = sums.filter(s => s === M).length, off = k => lines.flatMap((l, i) => l.includes(k) ? [sums[i] - M] : []), tell = (...parts) => say.replaceChildren(...parts); hint.disabled = mode !== 'play'; show.textContent = mode === 'play' ? 'Show the answer' : n === 5 ? 'Another star' : 'Another magic star';
    if (asked >= 0) return tell(lines[asked].map(k => at[k]).join(' + ') + ' = ', bold(sums[asked]), `. That is ${far(sums[asked] - M)}.`);
    if (picked >= 0) { const [a, c] = off(picked); return a === c ? tell('Both lines of ', bold(at[picked]), ` are ${far(a)}. ${a ? 'Which bead belongs there?' : 'Tap another bead to swap them.'}`) : tell('One line of ', bold(at[picked]), ` is ${far(a)}, one is ${far(c)}. Which bead goes there?`); }
    if (ring.length) { const [a, c] = ring.map(off), [x, y] = ring.map(k => at[k]); return !used && !helped ? tell(bold('Oh!'), ' Two beads changed places. Swap ', bold(x), ' and ', bold(y), ': tap one, then the other.')
      : a[0] === a[1] && a[0] === x - y ? tell('Both lines of ', bold(x), ` are ${far(a[0])}, so `, bold(y), ' belongs there.') : tell('Try to swap ', bold(x), ' and ', bold(y), '.'); }
    if (mode === 'show') return n === 5 ? tell('With 5 tips no star is magic. ', bold('3 of 5'), ' lines is the best there is.') : tell(bold('Magic!'), ` All ${n} lines make ${M}. This is one of `, bold(fmt(facts.count(n))), ' ways.');
    if (mode === 'won') return tell(bold(n === 5 ? '3 of 5!' : 'Magic!'), n === 5 ? ' Nobody can do better with 5 tips. ' : ` All ${n} lines make ${M}. `, !pairs ? 'All is well again.' : `You needed ${used} ${used === 1 ? 'swap' : 'swaps'}${helped ? ' and a hint.' : used > pairs ? `. ${WORDS[pairs]} would do.` : ': perfect!'}`);
    if (!used && pairs) return tell(bold(pairs === 1 ? 'Two beads' : `${WORDS[pairs]} pairs`), `${pairs === 1 ? '' : ' of beads'} changed places. ${n === 5 ? 'Can you get 3 of the 5 lines right?' : good === 1 ? `Only 1 line still makes ${M}.` : good ? `${good} of ${n} lines still make ${M}.` : `No line makes ${M} now.`}`);
    tell(bold(`${good || 'None'} of ${n}`), ` lines ${good === 1 ? 'is' : 'are'} right. ${n === 5 ? 'With 5 tips, 3 is the most anyone can get.' : `Every line should add up to ${M}.`}`); };

  // ---- what the buttons and the beads do
  let intro = () => { const m = mix(n, star, 1, rng(3)); mode = 'play'; pairs = 1; move(m.at, .8); ring = m.swapped[0]; wake(); }; // the first puzzle makes itself: as soon as somebody looks, two beads change places
  const quiet = () => { clearTimeout(timer); watch.disconnect(); intro = null; };
  const puzzle = () => { quiet(); star = find(n); mode = 'play'; pairs = Math.min(level[n] ||= n === 6 ? 1 : 2, n - 1); used = 0; helped = false; move(mix(n, star, pairs).at, .7); wake(); };
  const display = () => { quiet(); if (mode !== 'play') star = find(n); else if (pairs) level[n] = Math.max(1, pairs - 1); mode = 'show'; move(star, .7); wake(); };
  const size = v => { quiet(); n = v; M = goalOf(n); lines = linesOf(n); star = at = find(n); mode = 'show'; move(star, .5, true); wake(); };
  const swap = (a, c) => { const next = at.slice(); [next[a], next[c]] = [next[c], next[a]]; if (mode !== 'play') { pairs = used = 0; helped = false; mode = 'play'; } used++; move(next, .42); if (rightOf(n, at) >= most(n)) { mode = 'won'; if (pairs && !helped) level[n] = pairs + 1; } wake(); };
  const help = () => { quiet(); fly = null; const home = k => at[k] === star[k], clear = ([a, c]) => (at[c] === star[a] && at[a] === star[c]) * 2 + lines.filter(l => l.includes(a)).every(l => l.every(k => k === a || home(k))); // best a pair that comes home together, and a line without other mistakes
    const pair = range(2 * n).filter(k => !home(k)).map(k => [k, at.indexOf(star[k])]).sort((p, q) => clear(q) - clear(p))[0]; if (!pair) return; helped = true; picked = asked = -1; ring = pair; wake(); };
  pic.el.addEventListener('click', e => { if (!geo) return; if (intro) { const f = intro; quiet(); return f(); } fly = null; const [x, y] = pic.at(e), near = list => list.map((p, i) => [Math.hypot(p[0] - x, p[1] - y), i]).sort((p, q) => p[0] - q[0])[0], [d, k] = near(geo.beads), [dt, i] = near(geo.tags);
    if (dt < 20 && dt < d - geo.b * .7 && sums[i] !== M) { asked = asked === i ? -1 : i; picked = -1; ring = []; } else if (d > geo.b * 1.5 + 8) picked = asked = -1; else { asked = -1; if (picked < 0) picked = k; else if (picked === k) picked = -1; else return swap(picked, k); } wake(); });

  const show = button('Another magic star', display), hint = button('Hint', help, 'alt'), tips = stepper('Tips', range(12).map(i => i + 5), 1, size); tips.append(hint);
  root.append(say, pic.el, btns(button('New puzzle', puzzle, 'gold'), show), tips, el('p', { class: 'dim' }, 'Tap two beads to swap them. A small number shows what a pale line adds up to now. Tap it to see why.'));
  const watch = new IntersectionObserver(([e]) => { if (e.isIntersecting && !timer) timer = setTimeout(() => { const f = intro; quiet(); f?.(); }, 1100); }, { threshold: .6 });
  talk(); watch.observe(pic.el); document.fonts?.ready.then(() => pic.redraw());
  return () => { quiet(); stop?.(); stop = null; pic.stop(); };
};

// ---- the check
const magic = (n, at) => at.length === 2 * n && new Set(at).size === 2 * n && at.every(x => Number.isInteger(x) && x >= 1 && x <= 2 * n) && rightOf(n, at) === n;
const turned = (n, at) => range(2 * n).map(g => { const r = g >> 1, pick = k => g & 1 ? (r - k + 2 * n) % n : (r + k) % n; return [...range(n).map(k => at[pick(k)]), ...range(n).map(k => at[n + (g & 1 ? pick(k + 1) : pick(k))])].join(); }).sort()[0]; // the same name for all 2n turned and flipped copies
// All ways to go on from line i, when the numbers in free (one bit each) are left over. The last line needs no test of its own: every number is on two lines, so all sums together are right anyway.
const bit = x => 1 << x - 1, finish = (n, P, Q, i, free) => { const rest = 4 * n + 2 - P[i] - Q[i]; if (i === n - 2) { const q = rest - P[0]; return q > 0 && q <= 2 * n && free === bit(q) ? 1 : 0; }
  let ways = 0; for (let m = free; m; m &= m - 1) { const q = 32 - Math.clz32(m & -m), p = rest - q; if (p > 0 && p <= 2 * n && p !== q && free & bit(p)) { Q[i + 1] = q; P[i + 2] = p; ways += finish(n, P, Q, i + 1, free ^ bit(q) ^ bit(p)); } } return ways; };
const start = (n, onTip, x, y) => ({ P: onTip ? [1, x] : [x, y], Q: [onTip ? y : 1], free: (2 ** (2 * n) - 1 | 0) ^ 1 ^ bit(x) ^ bit(y) }); // turn the star until the 1 is on tip 0 or on crossing 0
const rest = async (clock, wait) => { if (performance.now() - clock.t > 40) { await wait(0); clock.t = performance.now(); } };

Checks['star'] = async (data, say, kit) => {
  const { fmt, wait, rng } = kit, facts = book(data), clock = { t: performance.now() }, names = new Set();
  let good = true; for (const [n, at] of facts.stars) { good &&= magic(n, at); names.add(n + ':' + turned(n, at)); }
  await say(`Added up every line of the ${facts.stars.length} stored stars, with ${Math.min(...facts.stars.map(s => s[0]))} to ${Math.max(...facts.stars.map(s => s[0]))} tips: all are magic, and no two are the same.`, good && names.size === facts.stars.length);
  for (const n of range(6).map(i => i + 5)) { let seen = 0; for (const onTip of [true, false]) for (let x = 2; x <= 2 * n; x++) for (let y = 2; y <= 2 * n; y++) if (x !== y) { const { P, Q, free } = start(n, onTip, x, y); seen += finish(n, P, Q, 0, free); await rest(clock, wait); }
    await say(`${n} tips: a complete search finds ${seen ? fmt(seen / 2) : 'no'} magic ${seen === 2 ? 'star' : 'stars'}, as in the list.`, seen / 2 === facts.count(n)); } // each star is met twice, once in the mirror
  for (const n of facts.fresh) { const totals = facts.runs.filter(r => r.n === n).map(r => r.parts.reduce((a, b) => a + b, 0) / 2), parts = facts.runs.filter(r => r.n === n).map(r => r.parts.join());
    await say(`${n} tips: added up the stored parts of ${totals.length} separate counts. The parts differ, the totals agree: ${[...new Set(totals)].map(fmt).join(' and ')}.`, totals.length > 1 && new Set(parts).size === parts.length && totals.every(t => t === facts.count(n)));
    if (n > 16) continue; const rnd = rng(Date.now()), N = 2 * n, t0 = performance.now(); let walks = 0, sum = 0, squares = 0; // Donald Knuth's way to guess the size of a search: walk by dice and multiply the number of choices
    while (performance.now() - t0 < 3500 || walks < 2000) { for (let j = 0; j < 200; j++) { const x = 2 + (rnd() * (N - 1) | 0); let y = 2 + (rnd() * (N - 2) | 0); if (y >= x) y++; let { P, Q, free } = start(n, rnd() < .5, x, y), weight = (N - 1) * (N - 2);
        for (let i = 0; i < 8 && weight; i++) { const left = 4 * n + 2 - P[i] - Q[i], can = []; for (let m = free; m; m &= m - 1) { const q = 32 - Math.clz32(m & -m), p = left - q; if (p > 0 && p <= N && p !== q && free & bit(p)) can.push(q); } weight *= can.length; if (weight) { const q = can[rnd() * can.length | 0]; Q[i + 1] = q; P[i + 2] = left - q; free ^= bit(q) ^ bit(left - q); } }
        const z = weight ? weight * finish(n, P, Q, 8, free) : 0; walks++; sum += z; squares += z * z; } await rest(clock, wait); }
    const mean = sum / walks, error = Math.sqrt((squares / walks - mean * mean) / walks), million = x => fmt(Math.round(x / 1e6));
    await say(`${n} tips: filled the star by dice, ${fmt(walks)} times. From how often that works out, this device guesses ${million(mean)} million magic stars, give or take ${million(error)} million. The exact count is ${fmt(facts.count(n))}.`, Math.abs(mean - facts.count(n)) < 5 * error); }
  await say(`Not checked here: the complete count for ${facts.fresh.join(' and ')} tips. Two different programs did that on a larger computer.`);
};
}
