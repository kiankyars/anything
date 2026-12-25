// The star on the tree: a number on every tip and every crossing, and every line of four has the same sum.
{
const TAU = Math.PI * 2, range = n => Array.from({ length: n }, (_, i) => i), WORDS = ['No', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven', 'Eight', 'Nine', 'Ten', 'Eleven', 'Twelve', 'Thirteen', 'Fourteen', 'Fifteen'];
// A star with n tips is a list of 2n numbers: first the tips, then the crossings, both clockwise. Line i starts at tip i, passes the crossings i and i+1 and ends at tip i+2.
const linesOf = n => range(n).map(i => [i, n + i, n + (i + 1) % n, (i + 2) % n]), goalOf = n => 4 * n + 2;
const sumsOf = (n, at) => linesOf(n).map(l => l.reduce((s, k) => s + at[k], 0)), rightOf = (n, at) => sumsOf(n, at).filter(s => s === goalOf(n)).length;
// The only place that knows how data.json is laid out. A count is stored in steps and every step in parts; in the parts each star is met twice, hence the half further down.
const book = data => ({ count: n => data.counts[n], fresh: data.new, calm: { ...data.calm_stars, stars: data.calm_stars.examples.map(e => e.flat()) }, stars: [...data.stars.flatMap(s => s.examples.map(e => [s.n, e.flat()])), ...data.calm_stars.examples.map(e => [data.calm_stars.n, e.flat()])],
  piece: data.cells.find(c => c.n === 16 && c.k === 1 && c.b === 32 && c.v_from === c.v_to), runs: data.runs.map(r => ({ n: r.n, steps: r.stages.map(s => ({ whole: 2 * s.S + s.H, parts: Object.values(s.by_b).map(([S, H]) => 2 * S + H) })) })) });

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
const inner = n => Math.min(Math.cos(TAU / n) / Math.cos(TAU / 2 / n), .82 - .02 * (n - 9)); // how far out the crossings are; the tips are at 1
const shape = (n, w, h) => { const u = Math.min(w, h), b = u * (.062 - .0017 * (n - 6)), edge = b + u * .014, half = Math.PI / n, angle = k => TAU * k / n - TAU / 4, xs = range(n).map(k => Math.cos(angle(k))), ys = range(n).map(k => Math.sin(angle(k)));
  const R = Math.min((w / 2 - edge) / Math.max(...xs), (h - 2 * edge) / (Math.max(...ys) - Math.min(...ys))), cx = w / 2, cy = h / 2 - R * (Math.max(...ys) + Math.min(...ys)) / 2, polar = (r, a) => [cx + r * Math.cos(a), cy + r * Math.sin(a)];
  const ring = R * inner(n), chord = R * Math.cos(2 * half), t = (1 - ring * Math.sin(half) / (R * Math.sin(2 * half))) / 2, dip = (chord - ring * Math.cos(half)) / (4 * t * (1 - t)); // a thread is a parabola through its four beads
  const x = ring * Math.sin(half), pen = Math.max(14, b * .74), room = b + pen * .75, off = i => 3 + pen * (.68 * Math.abs(Math.cos(angle(i))) + .46 * Math.abs(Math.sin(angle(i)))), side = i => n === 5 ? chord + off(i) : Math.min(chord - dip - off(i), x < room ? ring * Math.cos(half) - Math.sqrt(room * room - x * x) : 999); // how far from the middle a sum is written: clear of its thread and of the beads
  const beads = range(2 * n).map(k => k < n ? polar(R, angle(k)) : polar(ring, angle(k - n + .5))), threads = range(n).map(i => [beads[i], polar(chord - 2 * dip, angle(i + 1)), beads[(i + 2) % n]]), path = new Path2D(), part = (a, c, s) => a.map((v, j) => v + (c[j] - v) * s);
  path.moveTo(...beads[0]); range(n).forEach(i => { path.quadraticCurveTo(...part(threads[i][0], threads[i][1], t), ...beads[n + i]); const [, c, q] = threads[(i + n - 1) % n]; path.quadraticCurveTo(...part(c, q, 1 - t), ...q); }); path.closePath(); // the outline follows the threads from bead to bead
  return { n, w, h, u, b, R, cx, cy, pen, heart: n === 5 ? chord - 6 : side(0) - 12, beads, threads, path, tags: range(n).map(i => polar(side(i + 1), angle(i + 1))) }; };

const album = new Set(), level = {}; // which sizes were solved and how hard the next puzzle is; remembered as long as the page stays open
Toys['star'] = (root, data, kit) => {
  const { C, el, button, btns, canvas, loop, reduced, fmt, rng } = kit, T = Stitch.THREAD, night = Stitch.shade(T.B, .42), dusk = Stitch.shade(T.B, .8), facts = book(data);
  let n = 6, M = 26, lines = linesOf(n), star = facts.stars.find(s => s[0] === n)?.[1] || find(n), at = star, sums = sumsOf(n, at), mode = 'show', pairs = 0, used = 0, helped = 0; // star = the solution, at = the beads as they are now
  let picked = -1, asked = -1, ring = [], fly = null, cords = lines.map(() => 1), gold = 1, cheer = 1, glint = 0, stop = null, geo = null, discs = {}, quilts = {}, timer = 0, last = false, rare = false, calms = 0;

  // ---- the picture
  const sharp = () => Math.min(3, devicePixelRatio || 1), circle = (g, x, y, r) => { g.beginPath(); g.arc(x, y, r, 0, TAU); }, ease = t => t * t * (3 - 2 * t);
  const layout = (w, h) => { if (geo && geo.w === w && geo.h === h && geo.n === n) return geo; geo = shape(n, w, h); discs = {}; quilts = {}; return geo; };
  // fn gets the corner and the size of every cross stitch of the big star, in device pixels, and how far it is on the way from top left (-1.4) to bottom right (1.4)
  const cells = fn => { const d = sharp(), p = Math.round(geo.u / 38 * d), X = geo.cx * d, Y = geo.cy * d, R = geo.R * d; for (let y = Math.round(Y) % p - p; y < Y + R; y += p) for (let x = Math.round(X) % p - p; x < X + R; x += p) if (Math.hypot(x + p / 2 - X, y + p / 2 - Y) < R) fn(x, y, p, (x - X + y - Y) / R, d); };
  const quilt = colour => quilts[colour] ||= (() => { const d = sharp(), c = el('canvas', { width: Math.round(geo.w * d), height: Math.round(geo.h * d) }), g = c.getContext('2d'); let one = null; // the whole star in one colour: stitched once, cut along the outline, then only copied
    cells((x, y, p) => { if (!one) { one = el('canvas', { width: p, height: p }); Stitch.stitch(one.getContext('2d'), 0, 0, p, colour); } g.drawImage(one, x, y); }); g.scale(d, d); g.globalCompositeOperation = 'destination-in'; g.fill(geo.path); return c; })();
  const disc = (colour, r) => discs[colour] ||= (() => { const d = sharp() * 1.2, c = el('canvas', { width: Math.ceil(2 * r * d), height: Math.ceil(2 * r * d) }), g = c.getContext('2d'); g.scale(d, d); // a round piece of felt with a seam
    g.fillStyle = Stitch.shade(colour, .5); circle(g, r, r, r); g.fill(); g.fillStyle = colour; circle(g, r, r, r - 1.6); g.fill(); g.strokeStyle = Stitch.shade(colour, .72); g.lineWidth = 1.3; const seam = TAU * (r - 4.2) / 16; g.setLineDash([seam * .55, seam * .45]); circle(g, r, r, r - 4.2); g.stroke(); return c; })();
  const thread = (g, [p, c, q]) => { g.beginPath(); g.moveTo(...p); g.quadraticCurveTo(...c, ...q); g.stroke(); };
  const cord = (g, [p, c, q], t, colour, width) => { const mix = (a, b) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t], a = mix(p, c), part = [p, a, mix(a, mix(c, q))], k = Math.round(Math.hypot(q[0] - p[0], q[1] - p[1]) / 5.5); // the first part t of a twisted cord
    g.lineCap = 'round'; g.strokeStyle = Stitch.shade(colour, .45); g.lineWidth = width + 2.4; thread(g, part); g.strokeStyle = colour; g.lineWidth = width; thread(g, part); g.strokeStyle = Stitch.shade(colour, .68); g.lineWidth = 1.3; g.lineCap = 'butt'; g.beginPath();
    for (let i = 1; i <= k * t; i++) { const s = i / k, [x, y] = [0, 1].map(j => (1 - s) ** 2 * p[j] + 2 * s * (1 - s) * c[j] + s * s * q[j]), way = Math.atan2((1 - s) * (c[1] - p[1]) + s * (q[1] - c[1]), (1 - s) * (c[0] - p[0]) + s * (q[0] - c[0])) + .8, X = Math.cos(way) * width * .62, Y = Math.sin(way) * width * .62; g.moveTo(x - X, y - Y); g.lineTo(x + X, y + Y); } g.stroke(); };
  const words = (g, text, x, y, size, colour, weight = 700) => { g.fillStyle = colour; g.font = `${weight} ${size}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(text, x, y + size * .06); };
  const pic = canvas(w => Math.min(w, 520), (g, w, h) => {
    const { b, beads, tags, pen, heart, threads, path, cx, cy, R, u } = layout(w, h), t = fly ? ease(Math.min(1, fly.t)) : 1, wide = Math.max(4.5, u * .015);
    const where = k => { const to = beads[k]; if (!fly || !fly.from.has(k)) return to; const q = fly.from.get(k), a = q < 0 ? [cx, cy] : beads[q], bow = q < 0 ? 0 : .22 * Math.sin(Math.PI * t), dx = to[0] - a[0], dy = to[1] - a[1]; return [a[0] + dx * t - dy * bow, a[1] + dy * t + dx * bow]; };
    const loose = i => fly && lines[i].some(k => fly.from.has(k)), mine = i => picked >= 0 && lines[i].includes(picked) || asked === i, high = k => (k === picked ? 2 : 0) + (fly?.from.has(k) ? 1 : 0);
    const scene = golden => {
      const rnd = rng(4), step = u / 6; g.fillStyle = night; g.fillRect(0, 0, w, h); g.strokeStyle = golden ? T.Y : C.white; g.lineWidth = golden ? 1.8 : 1.2; g.globalAlpha = golden ? .95 : .45; g.beginPath(); // the night sky
      for (let y = 0; y < h; y += step) for (let x = 0; x < w; x += step) { const X = x + (.15 + rnd() * .7) * step, Y = y + (.15 + rnd() * .7) * step, s = (1.3 + rnd() * 2.2) * (golden ? 1.6 : 1); g.moveTo(X - s, Y); g.lineTo(X + s, Y); g.moveTo(X, Y - s); g.lineTo(X, Y + s); } g.stroke(); g.globalAlpha = 1;
      if (golden) g.drawImage(quilt(T.Y), 0, 0, w, h); else { g.fillStyle = dusk; g.fill(path); }
      if (golden && glint > 0 && glint < 1) { g.save(); g.beginPath(); cells((x, y, p, way, d) => { if (Math.abs(way - glint * 3.4 + 1.7) < .13) g.rect(x / d, y / d, p / d, p / d); }); g.clip(); g.drawImage(quilt(T.W), 0, 0, w, h); g.restore(); } // a band of silver runs across
      if (!golden) lines.forEach((l, i) => { if (cords[i] === 1) return; g.strokeStyle = mine(i) ? C.white : 'rgba(255,250,245,.62)'; g.lineWidth = mine(i) ? 4 : 2; g.lineCap = 'butt'; g.setLineDash(mine(i) ? [] : [6, 5]); thread(g, threads[i]); g.setLineDash([]); });
      lines.forEach((l, i) => { if (golden) cord(g, threads[i], 1, mine(i) ? T.W : T.R, wide); else if (cords[i]) cord(g, threads[i], cords[i], mine(i) ? T.O : T.Y, wide); });
      if (!golden) lines.forEach((l, i) => { if (sums[i] !== M && !loose(i)) words(g, sums[i], ...tags[i], pen * (mine(i) ? 1.25 : 1), mine(i) ? T.Y : C.white); });
      const big = Math.min(u * .16, heart * .82), ink = golden ? T.D : C.white; words(g, M, cx, cy - big * .28, big, ink, 800); words(g, 'every line', cx, cy + big * .41, Math.max(12, big * .3), ink);
      for (const k of range(2 * n).sort((a, c) => high(a) - high(c))) { const [x, y] = where(k), good = lines.every((l, i) => !l.includes(k) || cords[i] === 1), pop = Math.min(1, Math.max(0, cheer * 2.2 - Math.hypot(beads[k][0] - cx, beads[k][1] - cy) / R)), r = b * (k === picked ? 1.22 : 1 + .22 * Math.sin(Math.PI * pop) + (fly?.from.get(k) >= 0 ? .16 * Math.sin(Math.PI * t) : 0));
        g.drawImage(disc(k === picked ? T.R : good && !golden ? T.Y : T.W, b), x - r, y - r, 2 * r, 2 * r); words(g, at[k], x, y, r * 1.02, k === picked ? C.white : C.ink);
        const chosen = ring.includes(k); if (!fly && (chosen || asked >= 0 && lines[asked].includes(k))) { g.strokeStyle = chosen ? T.Y : C.white; g.lineWidth = 3; if (chosen) g.setLineDash([5, 4]); circle(g, x, y, r + 3); g.stroke(); g.setLineDash([]); } }
    };
    if (gold < 1) scene(false); if (gold > 0) { g.save(); if (gold < 1) { circle(g, cx, cy, ease(gold) * Math.hypot(w, h) / 2); g.clip(); } scene(true); g.restore(); }
  }, 'A star with a number on every tip and every crossing');

  // ---- everything that moves: first the beads fly, then the right lines turn to gold, then the whole star
  const settle = dt => { if (fly) { fly.t += dt / fly.time; if (fly.t < 1) return true; fly = null; }
    let busy = false; sums.forEach((s, i) => { if (s === M && cords[i] < 1) { cords[i] = Math.min(1, cords[i] + dt / .35); busy = true; } }); if (busy) return true;
    if (mode !== 'play' && cheer < 1) { cheer = Math.min(1, cheer + dt / .9); if (sums.every(s => s === M)) gold = cheer; return true; } if (gold === 1 && glint < 1) { glint = Math.min(1, glint + dt / .8); return true; } return false; };
  const wake = () => { if (reduced) while (settle(9)); else if (!stop) stop = loop((t, dt) => { if (!settle(dt)) { stop(); stop = null; } pic.redraw(); }); talk(); pic.redraw(); };
  const move = (next, time, burst) => { const old = at; at = next; sums = sumsOf(n, at); picked = asked = -1; ring = []; gold = cheer = glint = 0; cords = sums.map((s, i) => s === M && cords[i] === 1 && !burst ? 1 : 0);
    fly = { t: 0, time, from: new Map(range(2 * n).filter(k => burst || at[k] !== old[k]).map(k => [k, burst ? -1 : old.indexOf(at[k])])) }; };

  // ---- the words: never more than two lines on a small phone
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:clamp(1.45em,(680px - 100vw)*99,2.9em)' }), bold = t => el('b', {}, t), far = d => d ? `${Math.abs(d)} too ${d > 0 ? 'high' : 'low'}` : 'right';
  const talk = () => { const good = sums.filter(s => s === M).length, off = k => lines.flatMap((l, i) => l.includes(k) ? [sums[i] - M] : []), tell = (...parts) => say.replaceChildren(...parts); hint.hidden = mode !== 'play'; show.textContent = mode === 'play' ? 'Answer' : n === 5 ? 'Another star' : 'Another magic star';
    if (asked >= 0) { const l = lines[asked].slice(); if (geo.beads[l[0]][0] > geo.beads[l[3]][0]) l.reverse(); return tell(l.map(k => at[k]).join(' + ') + ' = ', bold(sums[asked]), `. That is ${far(sums[asked] - M)}.`); } // from left to right
    if (picked >= 0) { const [a, c] = off(picked); return a === c ? tell('Both lines through ', bold(at[picked]), ` are ${far(a)}. ${a ? 'Which bead belongs there?' : 'Tap another bead to swap the two.'}`) : tell('One line through ', bold(at[picked]), ` is ${far(a)}, one is ${far(c)}. Which bead goes there?`); }
    if (ring.length) { const a = off(ring[0]), [x, y] = ring.map(k => at[k]); return !used && !helped ? tell(bold('Oh!'), ' Two beads changed places. Swap ', bold(x), ' and ', bold(y), ': tap one, then the other.')
      : a[0] === a[1] && a[0] === x - y ? tell('Both lines through ', bold(x), ` are ${far(a[0])}, so `, bold(y), ' belongs there.') : tell('Try to swap ', bold(x), ' and ', bold(y), '.'); }
    if (mode === 'show' && n === facts.calm.n && range(n).every(k => at[k] > n / 2 && at[k] <= 1.5 * n)) return tell(bold('Magic and calm!'), ` The tips hold only ${n / 2 + 1}\u00a0to\u00a0${1.5 * n}. There are `, bold(fmt(facts.calm.count)), ' stars like this.');
    if (mode === 'show') return n === 5 ? tell('With 5 tips no star is magic. ', bold('3 of 5'), ' lines is the best there is.') : tell(bold('Magic!'), ` All ${n} lines make ${M}.`, ...(facts.count(n) ? [' This is one of ', bold(fmt(facts.count(n))), ' ways.'] : []));
    if (mode === 'won' && album.size === 12 && last) return tell(bold('Twelve golden stars!'), ' You solved every size from 5 to 16 tips. Merry Christmas!');
    if (mode === 'won') return tell(bold(n === 5 ? '3 of 5!' : 'Magic!'), n === 5 ? ' More is impossible with 5 tips. ' : ` All ${n} lines make ${M}. `, !pairs ? 'All is well again.' : `You needed ${used} ${used === 1 ? 'swap' : 'swaps'}${helped ? ` and ${helped} ${helped === 1 ? 'hint' : 'hints'}.` : used > pairs ? `. ${WORDS[pairs]} would do.` : ': perfect!'}`);
    if (!used && pairs) return tell(bold(pairs === 1 ? 'Two beads' : `${WORDS[pairs]} pairs`), `${pairs === 1 ? '' : ' of beads'} changed places. ${n === 5 ? 'Can you get 3 of the 5 lines right?' : good === 1 ? `Only 1 line still makes ${M}.` : good ? `${good}\u00a0of\u00a0${n} lines still make ${M}.` : `No line makes ${M} now.`}`);
    tell(bold(good ? `${good} of ${n}` : `None of the ${n}`), ` lines ${good > 1 ? 'are' : 'is'} right. ${n === 5 ? 'With 5 tips, 3 is the most anyone can get.' : `Every line should add up to ${M}.`}`); };

  // ---- what the buttons and the beads do
  let intro = () => { const m = mix(n, star, 1, rng(3)); mode = 'play'; pairs = 1; move(m.at, .8); ring = m.swapped[0]; wake(); }; // the first puzzle makes itself: as soon as somebody looks, two beads change places
  const quiet = () => { clearTimeout(timer); watch.disconnect(); intro = null; last = false; };
  const puzzle = () => { quiet(); star = find(n); mode = 'play'; pairs = Math.min(level[n] ||= n === 6 ? 1 : 2, n - 1); used = helped = 0; move(mix(n, star, pairs).at, .7); wake(); };
  const other = () => n === facts.calm.n && (rare = !rare) ? facts.calm.stars[calms++ % facts.calm.stars.length] : find(n); // with 16 tips every second one is a calm star from the data
  const display = () => { quiet(); if (mode !== 'play') star = other(); else if (pairs) level[n] = Math.max(1, pairs - 1); mode = 'show'; move(star, .7); wake(); };
  const size = v => { quiet(); n = v; rare = false; M = goalOf(n); lines = linesOf(n); star = at = find(n); mode = 'show'; move(star, .5, true); choose(); wake(); };
  const swap = (a, c) => { const next = at.slice(); [next[a], next[c]] = [next[c], next[a]]; if (mode !== 'play') { pairs = used = helped = 0; mode = 'play'; } used++; move(next, .42); if (rightOf(n, at) >= most(n)) { mode = 'won'; star = at; if (pairs && !helped) level[n] = Math.max(level[n] || 0, pairs + 1); if (pairs && !album.has(n)) { album.add(n); last = album.size === 12; choose(); if (!reduced) sizes[n - 5].firstChild.animate([{ transform: 'scale(1)' }, { transform: 'scale(1.5)' }, { transform: 'scale(1)' }], { duration: 700, delay: 700 }); } } wake(); };
  const help = () => { quiet(); fly = null; const home = k => at[k] === star[k], clear = ([a, c]) => (at[c] === star[a] && at[a] === star[c]) * 2 + lines.filter(l => l.includes(a)).every(l => l.every(k => k === a || home(k))); // best a pair that comes home together, and a line without other mistakes
    const pair = range(2 * n).filter(k => !home(k)).map(k => [k, at.indexOf(star[k])]).sort((p, q) => clear(q) - clear(p))[0]; if (!pair) return; helped++; picked = asked = -1; ring = pair; wake(); };
  pic.el.addEventListener('click', e => { if (!geo) return; if (intro) { const f = intro; quiet(); return f(); } fly = null; const [x, y] = pic.at(e), near = list => list.map((p, i) => [Math.hypot(p[0] - x, p[1] - y), i]).sort((p, q) => p[0] - q[0])[0], [d, k] = near(geo.beads), [dt, i] = near(geo.tags);
    if (dt < 20 && dt < d - geo.b * .7 && sums[i] !== M) { asked = asked === i ? -1 : i; picked = -1; ring = []; } else if (d > geo.b * 1.5 + 8) picked = asked = -1; else { asked = -1; if (picked < 0) picked = k; else if (picked === k) picked = -1; else return swap(picked, k); } wake(); });

  const show = button('Another magic star', display), hint = button('Hint', help, 'alt'), sizes = range(12).map(i => button('', () => size(i + 5)));
  const choose = () => sizes.forEach((b, i) => { const k = i + 5, done = album.has(k), points = range(2 * k).map(j => { const r = j % 2 ? 48 * inner(k) : 48, a = TAU * j / 2 / k - TAU / 4; return (r * Math.cos(a)).toFixed(1) + ',' + (r * Math.sin(a)).toFixed(1); }).join(' '); // the small stars to choose from
    b.setAttribute('aria-pressed', k === n); b.setAttribute('aria-label', `${k} tips${done ? ', solved' : ''}`); b.style.cssText = `padding:0;min-height:48px;background:${night};border:3px solid ${k === n ? C.white : 'transparent'}`;
    b.innerHTML = `<svg viewBox="-50 -50 100 100" width="100%" height="42" style="display:block" aria-hidden="true"><polygon points="${points}" fill="${done ? T.Y : dusk}"/><text y="13" text-anchor="middle" font-size="36" font-weight="700" fill="${done ? C.ink : C.white}">${k}</text></svg>`; });
  root.append(say, pic.el, btns(button('New puzzle', puzzle, 'gold'), hint, show), el('div', { style: 'display:flex;flex-wrap:wrap;gap:6px' }, ...[sizes.slice(0, 6), sizes.slice(6)].map(six => el('div', { style: 'flex:1 1 300px;display:grid;grid-template-columns:repeat(6,minmax(0,1fr));gap:6px' }, ...six))), el('p', { class: 'dim' }, 'Tap two beads to swap them. A small number is the sum of its pale line. Tap it to see why.'));
  const watch = new IntersectionObserver(([e]) => { if (timer || e.intersectionRatio < .6 && e.intersectionRect.height < innerHeight * .6) return; wake(); timer = setTimeout(() => { const f = intro; quiet(); f?.(); }, 2400); }, { threshold: [.2, .3, .4, .5, .6] });
  choose(); talk(); watch.observe(pic.el); document.fonts?.ready.then(() => pic.redraw());
  return () => { quiet(); stop?.(); stop = null; pic.stop(); };
};

// ---- the check
const magic = (n, at) => at.length === 2 * n && new Set(at).size === 2 * n && at.every(x => Number.isInteger(x) && x >= 1 && x <= 2 * n) && rightOf(n, at) === n;
const turned = (n, at) => range(2 * n).map(g => { const r = g >> 1, pick = k => g & 1 ? (r - k + 2 * n) % n : (r + k) % n; return [...range(n).map(k => at[pick(k)]), ...range(n).map(k => at[n + (g & 1 ? pick(k + 1) : pick(k))])].join(); }).sort()[0]; // the same name for all 2n turned and flipped copies
const bit = x => 1 << x - 1, all = n => 2 ** (2 * n) - 1 | 0, sum = list => list.reduce((a, b) => a + b, 0); // a set of numbers is one whole number, with a bit for each of them
// All ways to go on from line i, when the numbers in free are left over. The last line needs no test of its own: every number is on two lines, so all sums together are right anyway. tips and inside: the numbers that may go there.
const finish = (n, P, Q, i, free, tips = -1, inside = -1) => { const rest = goalOf(n) - P[i] - Q[i]; if (i === n - 2) { const q = rest - P[0]; return q > 0 && q <= 2 * n && free === bit(q) ? 1 : 0; }
  let ways = 0; for (let m = free & inside; m; m &= m - 1) { const q = 32 - Math.clz32(m & -m), p = rest - q; if (p > 0 && p <= 2 * n && p !== q && free & tips & bit(p)) { Q[i + 1] = q; P[i + 2] = p; ways += finish(n, P, Q, i + 1, free ^ bit(q) ^ bit(p), tips, inside); } } return ways; };
const start = (n, onTip, x, y) => ({ P: onTip ? [1, x] : [x, y], Q: [onTip ? y : 1], free: all(n) ^ 1 ^ bit(x) ^ bit(y) }); // turn the star until the 1 is on tip 0 or on crossing 0
const breath = wait => { let t = performance.now(); return async () => { if (performance.now() - t > 40) { await wait(0); t = performance.now(); } }; }; // lets the phone do other things in between
// every magic star with n tips, one by one
const count = async (n, rest) => { let seen = 0; for (const onTip of [true, false]) for (let x = 2; x <= 2 * n; x++) for (let y = 2; y <= 2 * n; y++) if (x !== y) { const { P, Q, free } = start(n, onTip, x, y); seen += finish(n, P, Q, 0, free); await rest(); } return seen / 2; }; // each star is met twice, once in the mirror
// The calm ones: only the n middle numbers on the tips. Tip 0 holds the smallest. Two small or two large numbers never fit next to each other inside, so one way around the star a small one comes first: that way is counted.
const calm = async (n, rest) => { const k = n / 2 + 1, tips = (2 ** n - 1) << n / 2; let seen = 0; for (let x = k + 1; x < k + n; x++) for (let y = 1; y < k; y++) { seen += finish(n, [k, x], [y], 0, all(n) ^ bit(k) ^ bit(x) ^ bit(y), tips, ~tips); await rest(); } return seen; };
// The star cut in two: how many magic stars have 1 and 2n on opposite tips and, next to the 1 on one side, a tip and a crossing that add up to v? List all ways to fill that half by the numbers they use. Then go through the other half: it must use exactly the numbers left over.
const cut = async (n, v, rest) => { const N = 2 * n, M = goalOf(n), between = all(n) ^ bit(1) ^ bit(N), P = [1], Q = [], known = new Map(); let stars = 0, found;
  const go = (i, free) => { const left = M - P[i] - Q[i], end = M - P[i + 1] - N; for (let m = free; m; m &= m - 1) { const low = m & -m, q = 32 - Math.clz32(low), p = left - q; if (p < 2 || p >= N || p === q || !(free & bit(p))) continue; const others = free ^ low ^ bit(p);
      if (i < n / 2 - 3) { Q[i + 1] = q; P[i + 2] = p; go(i + 1, others); } else { const r = end - q; if (r > 1 && r < N && others & bit(r)) found(others ^ bit(r)); } } }; // the last line of the half has 2n at its end and one free place
  const half = async v => { for (let x = 2; x < v; x++) for (let q = 2; q < N; q++) { const y = v - x, p = M - 1 - y - q, set = [x, y, q, p]; if (Math.min(...set) < 2 || Math.max(...set) >= N || new Set(set).size < 4) continue; [P[1], Q[0], Q[1], P[2]] = set; go(1, set.reduce((s, z) => s ^ bit(z), between)); await rest(); } };
  found = left => { const used = (between ^ left) >> 1; known.set(used, (known.get(used) || 0) + 1); }; await half(v); found = left => { stars += known.get(left >> 1) || 0; }; await half(M - v); return stars; };

Checks['star'] = async (data, say, kit) => {
  const { fmt, wait, rng } = kit, facts = book(data), rest = breath(wait), names = new Set(), tips = facts.stars.map(s => s[0]); let good = true;
  for (const [n, at] of facts.stars) { good &&= magic(n, at); names.add(n + ':' + turned(n, at)); await rest(); } good &&= names.size === facts.stars.length;
  await say(`Added up every line of the ${facts.stars.length} stored stars, with ${Math.min(...tips)} to ${Math.max(...tips)} tips: ${good ? 'all are magic, and no two are the same' : 'not all are magic and different'}.`, good);

  const small = range(6).map(i => i + 5), listed = small.map(facts.count), found = []; for (const n of small) found.push(await count(n, rest)); good = found.join() === listed.join();
  await say(`5 to 10 tips: a complete search finds ${found.map(fmt).join(', ')} magic stars, ${good ? 'as in the list' : `but the list says ${listed.map(fmt).join(', ')}`}.`, good);
  good = !found[0] && rightOf(5, find(5)) === 3;
  await say(`5 tips: ${good ? 'found a star with 3 right lines. Four right lines would make the fifth right too, and no such star exists' : 'could not confirm that 3 right lines are the most'}.`, good);

  const N = facts.calm.n, runs = n => facts.runs.filter(r => r.n === n), even = range(N / 2 - 3).map(i => 2 * i + 6), none = []; for (const n of even) none.push(await calm(n, rest));
  const quiet = await calm(N, rest), same = quiet === facts.calm.count && runs(N).every(r => r.steps.at(-1).whole === 2 * quiet); good = same && !sum(none); // the calm stars are the last step of both big counts
  await say(`${N} tips, only the calm stars, with the middle numbers on the tips: a complete search finds ${quiet}, ${same ? 'as in the big counts' : 'but the stored numbers are different'}. With ${even.slice(0, -1).join(', ')} or ${even.at(-1)} tips it finds ${sum(none) || 'none'}.`, good);
  const { n, v_from, value } = facts.piece, stars = await cut(n, v_from, rest);
  await say(`${n} tips, one piece of the big count: cut the star in two at the tips with 1 and ${2 * n}, listed the halves and found ${fmt(stars)} magic stars, ${stars === value ? 'as stored' : `but the stored number is ${fmt(value)}`}.`, stars === value);

  const rnd = rng(Date.now()), t0 = performance.now(), spent = () => performance.now() - t0; let walks = 0, total = 0, squares = 0, mean = 0, error = 1, off = 0; // Donald Knuth's way to guess the size of a search: walk by dice and multiply the numbers of choices
  while (spent() < 2500 || (error > .03 * mean || off > 3 * error) && spent() < 4500) { for (let j = 0; j < 100; j++) { const x = 2 + (rnd() * (2 * n - 1) | 0); let y = 2 + (rnd() * (2 * n - 2) | 0); if (y >= x) y++; let { P, Q, free } = start(n, rnd() < .5, x, y), weight = (2 * n - 1) * (2 * n - 2);
      for (let i = 0; i < n / 2 - 1 && weight; i++) { const left = goalOf(n) - P[i] - Q[i], can = []; for (let m = free; m; m &= m - 1) { const q = 32 - Math.clz32(m & -m), p = left - q; if (p > 0 && p <= 2 * n && p !== q && free & bit(p)) can.push(q); } weight *= can.length; if (weight) { const q = can[rnd() * can.length | 0]; Q[i + 1] = q; P[i + 2] = left - q; free ^= bit(q) ^ bit(left - q); } }
      const z = weight ? weight * finish(n, P, Q, n / 2 - 1, free) : 0; walks++; total += z; squares += z * z; } mean = total / walks; error = Math.sqrt((squares / walks - mean * mean) / walks); off = Math.abs(mean - facts.count(n)); await rest(); } // the first half of the lines by dice, the second half completely; in doubt a little longer
  const million = x => fmt(Math.round(x / 1e6)); good = off < 5 * error && error < .1 * mean;
  await say(`${n} tips, all of them: filled the star by dice, ${fmt(walks)} times. From how often that works out, this device guesses ${million(mean)} million magic stars, give or take ${million(3 * error)} million. ${good ? 'The exact count fits' : 'The exact count does not fit'}: ${fmt(facts.count(n))}.`, good);

  for (const n of facts.fresh) { const two = runs(n), ends = two.map(r => sum(r.steps.map(s => sum(s.parts))) / 2), pairs = two.map(r => range(Math.ceil(r.steps.length / 2)).map(i => sum(r.steps.slice(2 * i, 2 * i + 2).map(s => s.whole))).join());
    good = two.length === 2 && two.every(r => r.steps.every(s => sum(s.parts) === s.whole)) && two[0].steps[0].whole !== two[1].steps[0].whole && pairs[0] === pairs[1] && ends.every(e => e === facts.count(n));
    await say(`${n} tips: added up the ${sum(two.map(r => sum(r.steps.map(s => s.parts.length))))} stored parts of two big counts. They take the stars in different orders. ${good ? `They agree along the way, and both end at ${fmt(ends[0])}` : `But something does not fit: they end at ${ends.map(fmt).join(' and ')}, and the list says ${fmt(facts.count(n))}`}.`, good); }
  await say('Not checked here: the complete counts. For 16 tips three separate programs did that on a larger computer. For 17 tips it was one program, twice, and another one repeated only a part.');
};
}
