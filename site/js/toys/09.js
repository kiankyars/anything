// Nine ladies dancing: queens that each hold hands with exactly two others.
{
const DIRS = [[0, 1], [1, 0], [1, 1], [1, -1], [0, -1], [-1, 0], [-1, -1], [-1, 1]], range = (a, b, step = 1) => { const out = []; for (let i = a; i <= b; i += step) out.push(i); return out; };
// hands(n, set) -> for every lady the nearest lady she sees in each of the eight directions
const hands = (n, set) => { const out = new Map(); for (const q of set) { const r = q / n | 0, c = q % n, seen = [];
  for (const [dr, dc] of DIRS) for (let y = r + dr, x = c + dc; y >= 0 && y < n && x >= 0 && x < n; y += dr, x += dc) if (set.has(y * n + x)) { seen.push(y * n + x); break; }
  out.set(q, seen); } return out; };
// when everybody holds two hands the ladies fall into rings; each ring is listed in dancing order, clockwise
const rings = (n, h) => { const left = new Set(h.keys()), out = []; while (left.size) { const first = left.values().next().value, ring = []; let q = first, from = -1;
  do { ring.push(q); left.delete(q); const next = h.get(q)[0] === from ? h.get(q)[1] : h.get(q)[0]; from = q; q = next; } while (q !== first && ring.length < 999);
  let area = 0; ring.forEach((a, i) => { const b = ring[(i + 1) % ring.length]; area += (a % n) * (b / n | 0) - (b % n) * (a / n | 0); }); out.push(area < 0 ? ring.reverse() : ring); } return out; };

// THE RECIPE (proved in days/09-ladies/proof.md). Odd floors: two places p <= q where a wall of ladies takes a side-step, on two walls (type 1 or 2), and a coin for
// every pair a, m-1-a beyond q. Even floors: a coin for every pair a, m-a from 4 on (type 3), and one extra dance (type 4). bits = the coins, free = how many there are.
const recipe = n => { const out = [], k = (n - 3) >> 1;
  if (n % 2) for (const q of range(1, k)) for (const bits of range(0, 2 ** (k - q) - 1)) { for (const p of range(1, q)) out.push({ type: 1, p, q, bits, free: k - q }); for (const p of range(1, q - 1)) out.push({ type: 2, p, q, bits, free: k - q }); }
  else { for (const bits of range(0, 2 ** ((n - 8) / 2) - 1)) out.push({ type: 3, bits, free: (n - 8) / 2 }); out.push({ type: 4, free: 0 }); }
  return out; };
const place = (n, { type, p, q, bits, free }) => { const m = n - 1, sum = type === 3 ? m : m - 1, first = type === 3 ? 4 : q + 1;
  const A = [...(type === 3 ? [2, m - 3] : range(1, q || 0)), ...range(0, free - 1).map(i => bits >> i & 1 ? sum - first - i : first + i)];
  const Q = type === 1 ? [[0, 0], [1, m], [m, 0], [m, m - 1], ...A.flatMap(a => [[a < p ? 0 : 1, a], [a + 1, a < q ? m : m - 1], [m - a, 0], [m, m - 1 - a]])]
    : type === 2 ? [...range(1, p).map(j => [0, j]), [1, m], [m, 0], [m, m], ...A.filter(a => a >= p).map(a => [1, a + 1]), ...A.flatMap(a => [[a + 1, m], [m - a, a < q ? 0 : 1], [m, m - a]])]
    : type === 3 ? [[m, 0], [m, m], [0, 1], [1, 0], [m - 1, 0], [2, m - 1], ...A.flatMap(a => [[0, a], [m, m - a], [m - a, 0], [a, m]])]
    : [[0, 0], [0, 1], [0, 3], ...range(4, m - 3, 2).map(j => [1, j]), [1, m], ...range(2, m - 1, 2).map(i => [i, 0]), ...range(3, m - 2, 2).map(i => [i, m]), [m - 2, 2], ...range(5, m - 2, 2).map(j => [m - 1, j]), [m, 2], [m, m - 1]];
  return Q.map(([r, c]) => r * n + c); };
const formula = n => n % 2 ? 3 * 2 ** ((n - 3) / 2) - n : 2 ** ((n - 8) / 2) + 1;
// the floors 3, 4 and 6 are too small for the recipe; their dances come from the data
const SMALL = [3, 4, 6], squares = (n, dance) => dance.rings.flat().map(([r, c]) => r * n + c), dances = (data, n) => SMALL.includes(n) ? data.boards[n].map(d => ({ given: squares(n, d), free: 0 })) : recipe(n);

Toys['09'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, sound, reduced, fmt } = kit;
  let n = 9, list = dances(data, n), set = new Set(), h = new Map(), at = -1, stop = null, phase = 0, circles = [], glide = null, coin = 0, note = '';
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:2.9em' }), dresses = [Stitch.sprite(9, 8), Stitch.sprite(9, 8, { W: '#f3b52f', Y: '#c4122f' }), Stitch.sprite(9, 8, { W: '#e5405a', Y: '#fffaf5' })];
  const mix = (a, b, t) => a + (b - a) * t, ease = t => t * t * (3 - 2 * t);
  const floor = canvas(1, (g, w) => {
    const u = w / n, mid = q => [(q % n + .5) * u, ((q / n | 0) + .5) * u];
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) { g.fillStyle = (r + c) % 2 ? C.light : '#185d49'; g.fillRect(c * u, r * u, u + .5, u + .5); }
    const where = new Map([...set].map(q => [q, mid(q)])), t = stop ? ease(Math.min(1, phase / .72)) : 0, moving = new Set();
    if (stop) for (const ring of circles) ring.forEach((q, i) => { const a = mid(q), b = mid(ring[(i + 1) % ring.length]); where.set(q, [mix(a[0], b[0], t), mix(a[1], b[1], t)]); });
    if (glide) for (const [q, old] of glide.from) { const a = mid(old), b = mid(q), s = ease(Math.min(1, glide.t)); where.set(q, [mix(a[0], b[0], s), mix(a[1], b[1], s)]); moving.add(q); }
    g.lineWidth = Math.max(3, u * .13); g.lineCap = 'round';
    for (const [q, seen] of h) for (const p of seen) if (q < p) { const [x, y] = where.get(q), [X, Y] = where.get(p), good = seen.length === 2 && h.get(p).length === 2; g.strokeStyle = good ? C.gold : 'rgba(255,250,245,.5)'; g.beginPath(); g.moveTo(x, y); g.lineTo(X, Y); g.stroke(); }
    const hop = stop ? Math.sin(Math.PI * t) * u * .16 : 0;
    for (const q of [...set].sort((a, b) => a - b).sort((a, b) => moving.has(a) - moving.has(b))) { const [x, y] = where.get(q), k = h.get(q).length, s = u * (moving.has(q) ? 1.2 : .94); g.drawImage(dresses[k === 2 ? 1 : k > 2 ? 2 : 0], x - s / 2, y - s / 2 - hop, s, s);
      if (k !== 2) { const d = Math.max(u * .19, 7); g.fillStyle = C.ink; g.beginPath(); g.arc(x + u * .3, y - u * .3, d, 0, 7); g.fill(); g.fillStyle = C.white; g.font = `700 ${d * 1.5}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(k, x + u * .3, y - u * .29); } }
  }, 'The dance floor');
  const waltz = beat => { const s = music && sound(); if (!s) return; const chord = [[196, 247, 294], [220, 262, 330], [147, 220, 294], [196, 247, 294]][beat % 4], t = s.now + .02; s.pluck(chord[0] / 2, t, .22, .6); s.pluck(chord[1], t + .27, .1, .3); s.pluck(chord[2], t + .27, .1, .3); s.pluck(chord[1], t + .54, .1, .3); s.pluck(chord[2], t + .54, .1, .3); };
  let music = false, beat = 0;
  const rest = () => { stop?.(); stop = null; phase = 0; glide?.stop(); glide = null; dance.textContent = 'Dance'; };
  const update = () => {
    h = hands(n, set); const two = [...h.values()].filter(v => v.length === 2).length, all = set.size > 0 && two === set.size; circles = all ? rings(n, h) : [];
    dance.disabled = !all; flip.disabled = at < 0 || !list[at].free; const best = 2 * n - 2;
    say.replaceChildren(...(at >= 0 ? [note, el('b', {}, `Dance ${fmt(at + 1)} of ${fmt(list.length)}: `), `${set.size} ladies in ${circles.length === 1 ? 'one ring' : circles.length + ' rings'}, the most that fit.`]
      : !set.size ? ['Tap a square to send a lady onto the floor.']
      : all ? [el('b', {}, 'Everyone holds exactly two hands. '), set.size === best ? `And ${best} ladies is the most this floor can hold!` : `${set.size} ladies dance. There is room for ${best}.`]
      : [`${set.size} ${set.size === 1 ? 'lady' : 'ladies'} on the floor, ${two} holding exactly two hands. Room for ${best}.`])); note = '';
    floor.redraw();
  };
  const showDance = i => { rest(); at = (i + list.length) % list.length; set = new Set(list[at].given || place(n, list[at])); update(); };
  // turn one coin over: four ladies walk along their walls to the mirrored places
  const flipCoin = () => { const now = list[at], bits = now.bits ^ 1 << coin++ % now.free, old = set; showDance(list.findIndex(d => d.type === now.type && d.p === now.p && d.q === now.q && d.bits === bits));
    note = 'Four ladies moved. '; update(); if (reduced) return; const gone = [...old].filter(q => !set.has(q)), from = new Map(), far = (a, b) => { const r = Math.abs((a / n | 0) - (b / n | 0)), c = Math.abs(a % n - b % n); return r && c ? 999 : r + c; };
    for (const q of set) if (!old.has(q)) from.set(q, gone.reduce((a, b) => far(b, q) < far(a, q) ? b : a));
    const g = glide = { from, t: 0, stop: loop((t, dt) => { g.t += dt / .7; if (g.t >= 1) { g.stop(); glide = null; } floor.redraw(); }) }; floor.redraw(); };
  floor.el.addEventListener('click', e => { rest(); const [x, y] = floor.at(e), u = floor.w / n, q = Math.min(n - 1, y / u | 0) * n + Math.min(n - 1, x / u | 0); at = -1; set.has(q) ? set.delete(q) : set.add(q); update(); });
  const flip = button('Flip a coin', flipCoin), dance = button('Dance', () => { if (stop) { rest(); floor.redraw(); return; } rest(); dance.textContent = 'Stop'; beat = 0; waltz(0);
    stop = loop((t, dt) => { phase += dt; if (phase >= .82) { phase -= .82; beat++; waltz(beat); } floor.redraw(); }); }, 'gold');
  const tune = button('Music', () => { music = !music; tune.setAttribute('aria-pressed', music); if (music) sound(); }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  root.append(say, floor.el, btns(dance, flip, button('Next dance', () => showDance(at + 1))), stepper('Floor', range(3, 25), n - 3, v => { n = v; list = dances(data, n); showDance(0); }, v => v + ' × ' + v),
    btns(tune, button('Clear the floor', () => { rest(); at = -1; set = new Set(); update(); }, 'alt')),
    el('p', { class: 'dim' }, 'A lady takes the hand of the first lady she sees in each direction: along the rows, the columns and the diagonals. The number shows how many hands she holds when it is not two.'));
  showDance(0);
  return () => { rest(); floor.stop(); };
};

// ---- the check
const words = ['r', 'c', 's', 'd'], turned = (n, Q) => { const m = n - 1, all = []; for (let g = 0; g < 8; g++) all.push(Q.map(q => { let r = q / n | 0, c = q % n; if (g & 1) r = m - r; if (g & 2) c = m - c; return g & 4 ? c * n + r : r * n + c; }).sort((a, b) => a - b).join()); return all.sort()[0]; };
const legal = (n, Q) => { const h = new Set(Q); if (h.size !== 2 * n - 2 || Q.length !== h.size || Q.some(q => !(q >= 0 && q < n * n))) return 0; const all = hands(n, h); for (const v of all.values()) if (v.length !== 2) return 0; return rings(n, all).length; };
// Every full dance on a small floor, by search. Only one fact is used: N ladies with two hands each stand on exactly 3N lines, so of the 6n-2 lines four stay empty.
const search = async (n, wait) => {
  const best = 2 * n - 2, all = range(0, n * n - 1), rays = all.map(q => DIRS.map(([a, b]) => { const out = []; for (let r = (q / n | 0) + a, c = q % n + b; r >= 0 && r < n && c >= 0 && c < n; r += a, c += b) out.push(r * n + c); return out; }).filter(r => r.length));
  const lines = {}; for (const q of all) { const r = q / n | 0, c = q % n; [r, c, r + c, r - c].forEach((v, i) => (lines[words[i] + v] ||= []).push(q)); }
  const found = [], todo = [new Uint8Array(n * n)]; let clock = performance.now(); // a square is 0 open, 1 lady, 2 empty
  next: while (todo.length) { if (performance.now() - clock > 40) { await wait(0); clock = performance.now(); }
    const s = todo.pop(); let ladies = 0;
    for (let again = true; again;) { again = false; ladies = 0; let open = 0; for (const v of s) if (v === 1) ladies++; else if (!v) open++;
      if (ladies > best || ladies + open < best) continue next; if (ladies === best && open) { for (const q of all) if (!s[q]) s[q] = 2; again = true; continue; }
      for (const q of all) if (s[q] < 2) { let sees = 0; const maybe = []; for (const ray of rays[q]) if (ray.some(p => s[p] === 1)) sees++; else if (ray.some(p => !s[p])) maybe.push(ray);
        if (s[q] === 1) { if (sees > 2 || sees + maybe.length < 2) continue next; if (sees === 2 && maybe.length) { for (const ray of maybe) for (const p of ray) if (!s[p]) s[p] = 2; again = true; } } else if (sees > 2) { s[q] = 2; again = true; } } }
    let empty = 0, pick = null; for (const l of Object.values(lines)) if (!l.some(q => s[q] === 1)) { const o = l.filter(q => !s[q]); if (!o.length) empty++; else if (!pick || o.length < pick.length) pick = o; }
    if (empty > 4) continue; if (!pick) { const q = s.indexOf(0); if (q >= 0) { const a = s.slice(), b = s.slice(); a[q] = 1; b[q] = 2; todo.push(a, b); } else if (empty === 4 && ladies === best) found.push(all.filter(q => s[q] === 1)); continue; }
    pick.forEach((q, i) => { const a = s.slice(); a[q] = 1; for (let j = 0; j < i; j++) a[pick[j]] = 2; todo.push(a); }); if (empty < 4) { const a = s.slice(); for (const q of pick) a[q] = 2; todo.push(a); } }
  return new Set(found.map(Q => turned(n, Q))); };

Checks['09'] = async (data, say, kit) => {
  const { fmt, wait } = kit; let ok = true, looked = 0;
  const stored = { ...data.boards, 9: data.nine, ...data.big_examples };
  for (const n of Object.keys(stored).map(Number)) { const forms = new Set(); for (const d of stored[n]) { const Q = squares(n, d); looked++; ok &&= legal(n, Q) === 1 && d.rings.length === 1; forms.add(turned(n, Q)); } ok &&= forms.size === stored[n].length; }
  await say(`Looked at all ${looked} stored dances: every lady holds exactly two hands, every floor is full, and it is always one single ring.`, ok);
  const same = (a, b) => a.size === b.size && [...a].every(x => b.has(x)), counts = Object.fromEntries(data.counts.map(c => [c.n, c.different]));
  for (const n of [3, 4, 5, 6, 7, 8, 9]) { const found = await search(n, wait), given = new Set(dances(data, n).map(d => turned(n, d.given || place(n, d))));
    await say(`${n} by ${n}: a complete search finds ${found.size} full ${found.size === 1 ? 'dance' : 'dances'}, ${SMALL.includes(n) ? 'as stored' : 'and the recipe gives the same'}.`, same(found, given) && found.size === counts[n]); }
  let made = 0, fine = true, clock = performance.now();
  for (let n = 5; n <= 25; n++) if (!SMALL.includes(n)) { const list = recipe(n), forms = new Set(); for (const d of list) { const Q = place(n, d); fine &&= legal(n, Q) === 1; forms.add(turned(n, Q)); made++; if (performance.now() - clock > 40) { await wait(0); clock = performance.now(); } }
    fine &&= forms.size === list.length && list.length === formula(n) && counts[n] === list.length; }
  await say(`Made all ${fmt(made)} dances of the recipe up to 25 by 25: all correct, all different, each one single ring, and as many as the formula says.`, fine);
  const top = data.exhaustively_checked_to, two = data.found_by_two_programs_to;
  await say(`Not checked here: that the recipe misses nothing from 10 by 10 on. Complete searches on a larger computer showed that up to ${top} by ${top}${two < top ? `, with two programs up to ${two} by ${two}` : ''}.`);
};
}
