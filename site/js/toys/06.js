// Six geese a-laying: a snowflake is one feather made of hexagons, turned six times around a middle hexagon.
{
/* ---- the only place that knows how data.json is laid out ---- */
const read = data => ({ all: n => data.table[n]?.snowflakes, perfect: n => data.table[n]?.perfect, top: data.table.length - 1, printed: data.published_until_n,
  flakes: data.examples.map(e => ({ n: e.n, perfect: e.perfect, list: e.rings.flatMap((mask, k) => [...Array(k + 1).keys()].filter(i => mask >> i & 1).map(i => k * (k + 1) / 2 + i + 1)) })) });
// The counts for 1, 7, 13 ... 55 hexagons were in print before (OEIS A253927; Cyvin, Brunvoll and Cyvin 1989 and 1992).
const PRINTED = [1, 1, 2, 4, 11, 37, 136, 540, 2229, 9505];

/* ---- hexagons (q, r); a sixth of a turn takes (q, r) to (-r, q + r) ---- */
const DIR = [[1, 0], [0, 1], [-1, 1], [-1, 0], [0, -1], [1, -1]], RINGS = 30;
// Six hexagons that trade places when the flake turns are one "six" and share one number: 0 is the middle, ring k holds k sixes.
const six = (q, r) => { const k = Math.max(Math.abs(q), Math.abs(r), Math.abs(q + r)); if (!k) return 0; while (r < 0 || r >= k || q + r !== k) [q, r] = [-r, q + r]; return k * (k - 1) / 2 + r + 1; };
const AT = [[0, 0]], RING = [0], MIRROR = [0];
for (let k = 1; k <= RINGS; k++) for (let i = 0; i < k; i++) { const c = AT.length; AT.push([k - i, i]); RING.push(k); MIRROR.push(i ? c + k - 2 * i : c); }
const NEXT = new Int16Array(AT.length * 6); AT.forEach(([q, r], c) => DIR.forEach(([a, b], d) => { const o = six(q + a, r + b); NEXT[6 * c + d] = o < AT.length ? o : -1; }));
const copies = (c, fn) => { let [q, r] = AT[c]; for (let k = 0; k < 6; k++) { fn(q, r); [q, r] = [-r, q + r]; } };

// what an eye sees: which sixes hang together with the middle (and how far along), which float free, which empty ones are shut in
const look = on => {
  const level = new Map([[0, 0]]), rim = new Set(), holes = []; let far = 0;
  for (const [c, v] of level) for (let d = 0; d < 6; d++) { const o = NEXT[6 * c + d]; if (on.has(o) && !level.has(o)) level.set(o, v + 1); }
  for (const c of on.keys()) far = Math.max(far, RING[c]);
  const edge = far * (far + 1) / 2 + 1, air = new Set([edge]);                 // the ring just outside is all air; let the air flow in
  for (const c of air) for (let d = 0; d < 6; d++) { const o = NEXT[6 * c + d]; if (o > 0 && o <= edge + far && !on.has(o)) air.add(o); }
  for (let c = 1; c < edge; c++) if (!on.has(c) && !air.has(c)) holes.push(c);
  for (const c of [0, ...on.keys()]) for (let d = 0; d < 6; d++) { const o = NEXT[6 * c + d]; if (o > 0 && !on.has(o)) rim.add(o); }
  return { level, far, holes, rim: [...rim], loose: [...on.keys()].filter(c => !level.has(c)), perfect: [...on.keys()].every(c => on.has(MIRROR[c])) };
};
const name = list => [list, list.map(c => MIRROR[c])].map(l => [...l].sort((a, b) => a - b).join()).sort()[0];      // the same for a flake and its mirror image
// how many separate runs of felt lie around a hexagon: exactly one means that it can come or go without cutting the flake or closing a ring
const runs = (on, c) => { let k = 0, p = on[NEXT[6 * c + 5]]; for (let d = 0; d < 6; d++) { const o = on[NEXT[6 * c + d]]; if (o && !p) k++; p = o; } return k; };

// A fair way to a random snowflake: point at any six and switch it on or off, if the flake stays in one piece without holes.
// Every switch can be undone just as easily, so in the long run all flakes of one size come up equally often. We stop after some
// thousand switches, so it is very nearly fair, not perfectly.
const plucker = rand => {
  const on = new Uint8Array(AT.length); let size = 0, was;
  return (n, mirror) => {
    if (was !== mirror || size > n || !size) { on.fill(0); on[0] = on[1] = size = 1; was = mirror; }
    const sixes = n * (n + 1) / 2; let list;
    do {
      for (let i = 0; i < 1000 + 100 * n * n; i++) {
        const c = 2 + Math.floor(rand() * (sixes - 1)), m = mirror ? MIRROR[c] : c, g = (on[c] ? -1 : 1) * (m === c ? 1 : 2);
        if (size + g > n || runs(on, c) !== 1) continue;
        on[c] ^= 1; if (m !== c) { if (runs(on, m) !== 1) { on[c] ^= 1; continue; } on[m] ^= 1; } size += g;
      }
      list = [...on.keys()].filter(c => c && on[c]);
    } while (size !== n || rand() < .5 && !list.every(c => on[MIRROR[c]]));     // two mirror images count as one flake, so together they get one chance
    return list;
  };
};

// Every way to build outward from the first six, each exactly once (Redelmeier's method), with a running count of the holes.
// mirror = true: only mirror-perfect ones. Returns how many without holes there are of each size; pauses now and then.
const census = function* (N, mirror) {
  const on = new Uint8Array(AT.length), met = on.slice(), list = new Int16Array(12 * N + 24), at = new Int16Array(N + 2), top = at.slice(), count = Array(N + 1).fill(0);
  let len = 1, deep = 0, i = 0, size = 0, holes = 0, steps = 0; on[0] = met[0] = met[1] = list[0] = count[0] = 1;
  const add = c => { holes += runs(on, c) - 1; on[c] = 1; }, drop = c => { on[c] = 0; holes -= runs(on, c) - 1; };
  for (;;) {
    if (i < len) {
      const c = list[i], m = mirror ? MIRROR[c] : c, g = m === c ? 1 : 2; if (size + g > N) { i++; continue; }
      add(c); if (m !== c) add(m); size += g; if (!holes) count[size]++;
      if (size < N) { at[deep] = i++; top[deep++] = len; for (let e = 0; e < 6 * g; e++) { let o = NEXT[e < 6 ? 6 * c + e : 6 * m + e - 6]; if (mirror) o = Math.min(o, MIRROR[o]); if (!met[o]) { met[o] = 1; list[len++] = o; } } if (!(++steps & 8191)) yield; continue; }
    } else { if (!deep) return count; i = at[--deep]; while (len > top[deep]) met[list[--len]] = 0; }
    const c = list[i++], m = mirror ? MIRROR[c] : c; if (m !== c) { drop(m); size--; } drop(c); size--;
  }
};

/* ---- the plaything ---- */
const TAU = 2 * Math.PI, X = q => 1.5 * q, Y = (q, r) => Math.sqrt(3) * (r + q / 2);
const hexagon = (g, x, y, s) => { for (let a = 0; a < 6; a++) g[a ? 'lineTo' : 'moveTo'](x + s * Math.cos(a * TAU / 6), y + s * Math.sin(a * TAU / 6)); g.closePath(); };
const clamp = t => Math.max(0, Math.min(1, t)), mix = (a, b, t) => a + (b - a) * t, soft = t => t * t * (3 - 2 * t), land = t => 1 + 2.1 * (t - 1) ** 3 + 1.1 * (t - 1) ** 2;
const FAN = [3, -2, 2, -1, 1, 0], FALL = 1.2, OPEN = .75, found = {};          // found[n]: name -> little picture; kept while the page is open

Toys['06'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, fmt, reduced } = kit, T = Stitch.THREAD, info = read(data), rand = Math.random, random = plucker(rand), dpr = Math.min(3, devicePixelRatio || 1);
  const most = Math.min(28, info.top), sizes = Array.from({ length: most }, (_, i) => i + 1);
  let on = new Map(), see, want = 7, mirror = false, now = 0, seen = true, R = 5, view = 1, fall = null, plucks = 0, touched = false, snow = [], crumbs = [], tiles = {}, quilt = {}, gander = {}, spin = -9, news = -9, here = '', hop = Array(6).fill(-9), tall = 0, wide = 0;

  /* small pictures, drawn once */
  const paper = (w, h, fn) => { const c = document.createElement('canvas'); c.width = Math.ceil(w); c.height = Math.ceil(h); fn(c.getContext('2d')); return c; };
  const felt = (hex, S) => paper(2.1 * S, 2.1 * S, g => { const r = kit.rng(7); g.translate(1.05 * S, 1.05 * S); g.beginPath(); hexagon(g, 0, 0, S * .985); g.fillStyle = Stitch.shade(hex, .8); g.fill();
    g.beginPath(); hexagon(g, 0, 0, S * .92); g.fillStyle = hex; g.fill(); g.clip(); g.lineWidth = Math.max(.6, S * .025);
    for (let i = 0; i < 70; i++) { const a = r() * TAU, d = Math.sqrt(r()) * S, b = a + r() * 3, x = d * Math.cos(a), y = d * Math.sin(a); g.strokeStyle = Stitch.shade(hex, i % 2 ? .93 : 1.05); g.beginPath(); g.moveTo(x, y); g.lineTo(x + S * .16 * Math.cos(b), y + S * .16 * Math.sin(b)); g.stroke(); } });
  const mini = (list, side = 48) => { let far = 1; for (const c of list) copies(c, (q, r) => { far = Math.max(far, Math.hypot(X(q), Y(q, r))); }); const D = side * dpr, s = D / 2 / (far + 1);
    return paper(D, D, g => { g.translate(D / 2, D / 2); g.fillStyle = C.white; g.beginPath(); for (const c of list) copies(c, (q, r) => hexagon(g, s * X(q), s * Y(q, r), s * .93)); g.fill(); g.fillStyle = C.gold; g.beginPath(); hexagon(g, 0, 0, s * .93); g.fill(); }); };

  /* where things are */
  const place = (w, h) => { const strip = Math.min(48, w * .105), H = h - strip - 8; return { strip, cx: w / 2, cy: H / 2 + 4, unit: r => Math.min(H / (Math.sqrt(3) * (2 * r + 1)), w / (3 * r + 2)) }; };
  const goose = (i, w) => { const u = Math.round(Math.min(9, w * .0195) * dpr) / dpr, k = i < 3 ? i : 5 - i, x = 5 + u * (k === 1 ? 10 : 3), y = 5 + u * (k === 2 ? 10.4 : 3); return [i < 3 ? x : w - x, y, u]; };      // three in each upper corner
  const drift = (w, h) => { const { cx, cy } = place(w, h), [x, y] = goose(fall.goose, w), p = clamp((now - fall.t) / FALL), e = soft(p), sway = p * TAU * 1.5; return { p, x: (x - cx) * (1 - e) + Math.sin(sway) * (1 - p) * w * .12, y: (y - cy) * (1 - p), a: Math.cos(sway) * .7 * (1 - p), z: mix(.3, 1, e) }; };

  const pic = canvas(w => Math.min(w, 520), (g, w, h) => {
    const { strip, cx, cy, unit } = place(w, h), s = unit(R) * view, age = f => reduced ? 1 : clamp((now - f.t) / OPEN), key = `${w} ${h} ${s} ${R}`;
    if (tiles.key !== key) { const S = s * dpr; tiles = { key, white: felt(T.W, S), ice: felt(T.I, S), gold: felt(T.Y, S) };
      quilt = paper(w * dpr, h * dpr, g => { g.scale(dpr, dpr); g.fillStyle = C.deep; g.fillRect(0, 0, w, h); g.translate(cx, cy); g.fillStyle = C.felt; g.beginPath(); for (let q = -R; q <= R; q++) for (let r = Math.max(-R, -R - q); r <= Math.min(R, R - q); r++) hexagon(g, s * X(q), s * Y(q, r), s * .93); g.fill(); }); }
    g.drawImage(quilt, 0, 0, w, h);
    const patches = (list, colour, size = .93) => { g.fillStyle = colour; g.beginPath(); for (const c of list) copies(c, (q, r) => hexagon(g, s * X(q), s * Y(q, r), s * size)); g.fill(); };
    // earlier flakes fall as snow
    for (const f of snow) { const p = f.from ? soft(clamp((now - f.t) / 1.1)) : 1, z = f.from ? mix(f.from.z, f.z, p) : f.z; g.save(); g.globalAlpha = mix(1, .34, p); g.translate(f.from ? mix(f.from.x, f.x * w, p) : f.x * w, f.from ? mix(f.from.y, f.y * h, p) : f.y * h); g.rotate(f.a); g.drawImage(p < 1 && f.big || f.img, -z / 2, -z / 2, z, z); g.restore(); }
    g.save(); g.translate(cx, cy);
    // lighter places: here it can grow. Before the first tap one six at a time gives a little wave.
    const rim = see.rim.filter(c => RING[c] <= R);
    if (!fall) { patches(rim, C.light); if (!touched && !reduced && rim.length) { const c = rim[Math.floor(now / 2) * 5 % rim.length]; g.globalAlpha = Math.sin(Math.PI * clamp(now % 2 / 1.2)); patches([c], T.L); g.globalAlpha = 1; } }
    if (mirror) { g.strokeStyle = C.gold; g.globalAlpha = .8; g.lineWidth = 1.5; g.setLineDash([5, 5]); g.beginPath(); for (let k = 0; k < 6; k++) { const a = k * TAU / 12, l = s * (k % 2 ? 1.73 : 1.5) * (R + .4); g.moveTo(-l * Math.cos(a), -l * Math.sin(a)); g.lineTo(l * Math.cos(a), l * Math.sin(a)); } g.stroke(); g.setLineDash([]); g.globalAlpha = 1; }
    // the flake, first all felt, then all thread; while it opens, the copies fan out from the one feather
    const d = fall && drift(w, h), turn = reduced ? 0 : TAU / 6 * (land(clamp((now - spin) / .8)) - 1);
    const sew = fn => { for (const k of d ? [0] : FAN) for (const [c, f] of on) { g.save(); if (d) { g.translate(d.x, d.y); g.rotate(d.a); g.scale(d.z, d.z); } g.rotate(turn + (d ? 0 : k * land(age(f)) * TAU / 6)); g.scale(s, s); fn(f, see.level.get(c)); g.restore(); } };
    sew((f, v) => { if (v === undefined) { g.globalAlpha = .5; g.translate(0, reduced ? 0 : .09 * Math.sin(now * 3)); } g.drawImage(v % 2 ? tiles.white : tiles.ice, X(f.at[0]) - 1.05, Y(...f.at) - 1.05, 2.1, 2.1); });
    g.save(); g.rotate(turn); g.drawImage(tiles.gold, -1.05 * s, -1.05 * s, 2.1 * s, 2.1 * s); g.restore();
    g.lineCap = 'round'; sew(f => { g.strokeStyle = C.blue; g.lineWidth = .08; g.stroke(f.hem); g.strokeStyle = T.B; g.lineWidth = .14; g.stroke(f.vein); if (!d) { g.globalAlpha = reduced ? 1 : clamp((now - f.t - OPEN * .8) / .3); g.stroke(f.tie); } });
    if (!d) { g.strokeStyle = C.orange; g.lineWidth = Math.max(2, s * .17); g.beginPath(); for (const c of see.holes) copies(c, (q, r) => { const x = s * X(q), y = s * Y(q, r), e = s * .32; g.moveTo(x - e, y - e); g.lineTo(x + e, y + e); g.moveTo(x + e, y - e); g.lineTo(x - e, y + e); }); g.stroke(); }
    for (const k of crumbs) { const t = now - k.t, z = s * Math.max(0, 1 - t / .9); g.save(); g.translate(k.x + k.u * t, k.y + 60 * t + 220 * t * t); g.rotate(k.w * t); g.drawImage(tiles[k.felt], -z * 1.05, -z * 1.05, z * 2.1, z * 2.1); g.restore(); }
    g.restore();
    // six geese; the plucked one hops
    const u = goose(0, w)[2]; if (gander.u !== u) gander = { u, img: Stitch.sprite(6, Math.round(u * dpr)) };
    for (let i = 0; i < 6; i++) { const [x, y] = goose(i, w), t = clamp((now - hop[i]) / .6); g.save(); g.translate(x, y - Math.abs(Math.sin(t * TAU)) * u * 1.4); if (i < 3) g.scale(-1, 1); g.drawImage(gander.img, -3 * u, -3 * u, 6 * u, 6 * u); g.restore(); }
    // the shelf: flakes of this size found so far; a dot for each empty place
    g.fillStyle = C.felt; g.fillRect(0, h - strip, w, strip);
    const mine = [...found[want]?.entries() ?? []], total = +info.all(want), late = Math.max(0, mine.length - 11), e = Math.min(w / 11, strip) - 3;
    for (let i = 0; i < Math.min(11, total); i++) { const x = w / 11 * (i + .5), y = h - strip / 2, it = mine[late + i]; if (!it) { g.fillStyle = C.light; g.beginPath(); hexagon(g, x, y, 4); g.fill(); continue; }
      const mark = it[0] === here, z = e * (mark && !reduced ? 2.2 - 1.2 * soft(clamp((now - news) / .5)) : 1); g.drawImage(it[1], x - z / 2, y - z / 2, z, z); if (mark) { g.fillStyle = C.gold; g.fillRect(x - e * .3, h - 3, e * .6, 3); } }
  }, 'A honeycomb of felt hexagons with a snowflake in the middle, and six stitched geese in the corners');

  /* words */
  const b = t => el('b', {}, t), say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:4.35em' }), tally = el('span', { style: 'flex:1 1 0;line-height:1.25' });
  const speak = (...words) => { say.replaceChildren(...words); if (wide !== pic.w) { wide = pic.w; tall = 0; say.style.minHeight = wide > 600 ? '2.9em' : '4.35em'; } if (say.offsetHeight > tall) say.style.minHeight = (tall = say.offsetHeight) + 'px'; };      // it may grow once, but the picture never jumps back and forth
  const count = () => { const k = found[want]?.size ?? 0, all = info.all(want); tally.textContent = all > 1e6 ? `${k} found` : `${k} of ${fmt(all)} found`; };
  const tell = () => {
    const n = on.size, hex = 6 * n + 1, all = info.all(n); here = '';
    if (!n) speak('One hexagon alone. Tap a light one beside it, and its five partners come along.');
    else if (see.loose.length) speak(b('Not in one piece. '), `${6 * see.loose.length} hexagons float free. Join them to the rest, or tap them away.`);
    else if (see.holes.length) speak(b('It has holes. '), `Fill the ${6 * see.holes.length} hexagons marked with a cross, and it is a snowflake.`);
    else {
      const mine = found[n] ||= new Map(), list = [...on.keys()], old = mine.has(here = name(list)); if (!old) mine.set(here, mini(list)); news = now;
      if (!old && all > 1 && mine.size === +all) { feast(mine); speak(b(all > 2 ? `You have all ${all}! ` : 'You have both! '), `There is no other snowflake with ${hex} hexagons.`); }
      else speak(b(`${n} × 6 + 1 = ${hex} hexagons. `), all === undefined ? 'That is beyond our count.' : +all === 1 ? 'The only snowflake of this size.' : `One of ${fmt(all)} snowflakes of this size` + (old ? '. You have found this one before.'
        : see.perfect ? `, one of ${fmt(info.perfect(n))} that are mirror-perfect.` : n > info.printed ? '. That count is new.' : '. In a mirror it whirls the other way.'));
    }
    count();
  };

  /* changing the flake */
  const thread = () => { for (const [c, f] of on) { const [q, r] = f.at, x = X(q), y = Y(q, r), v = see.level.get(c); f.vein = new Path2D(); f.tie = new Path2D(); f.hem = new Path2D();
    DIR.forEach(([a, e], d) => { const o = six(q + a, r + e), p = [d, d + 1].map(k => [x + .76 * Math.cos(k * TAU / 6), y + .76 * Math.sin(k * TAU / 6)]), at = on.get(o)?.at;
      if (o && !at) for (const [i, j] of [[.12, .42], [.58, .88]]) { f.hem.moveTo(mix(p[0][0], p[1][0], i), mix(p[0][1], p[1][1], i)); f.hem.lineTo(mix(p[0][0], p[1][0], j), mix(p[0][1], p[1][1], j)); }
      if (v !== undefined && see.level.get(o) === v - 1) { const l = !o || at[0] === q + a && at[1] === r + e ? f.vein : f.tie; l.moveTo(x, y); l.lineTo(X(q + a), Y(q + a, r + e)); } }); } };
  const settle = fit => { see = look(on); thread(); const r = Math.max(4, see.far + 1, fit ? 0 : R); if (r !== R) { const { unit } = place(pic.w, pic.h); view = pic.w && !reduced ? view * unit(R) / unit(r) : 1; R = r; }
    if (on.size) size.set((want = Math.min(most, on.size)) - 1); };
  // one feather: one hexagon from every six, all hanging together, held as upright as possible
  const feather = list => { const out = new Map(), line = [[0, -1]]; for (const [q, r] of line) { const c = six(q, r); if (!list.includes(c) || out.has(c)) continue; out.set(c, { at: [q, r], t: now }); for (const [a, e] of DIR) line.push([q + a, r + e]); }
    const all = [...out.values()], low = () => all.reduce((v, f) => v + Y(...f.at), 0), turn = n => { while (n--) for (const f of all) f.at = [-f.at[1], f.at[0] + f.at[1]]; }, lows = [0, 1, 2, 3, 4, 5].map(() => { const v = low(); turn(1); return v; }); turn(lows.indexOf(Math.min(...lows))); return out; };
  const flurry = (img, from, big) => { snow.push({ img, big, x: rand(), y: .4 + rand() * .4, z: 24 + rand() * 22, a: 0, w: (rand() - .5) * .5, v: 8 + rand() * 9, p: rand() * 9, t: now, from: reduced ? null : from }); if (snow.length > 24) snow.shift(); };
  const letGo = () => { if (!on.size || !pic.w) return; const { cx, cy, unit } = place(pic.w, pic.h), d = fall ? drift(pic.w, pic.h) : { x: 0, y: 0, z: 1 }; const list = [...on.keys()]; let far = 1; for (const c of list) far = Math.max(far, Math.hypot(X(AT[c][0]), Y(...AT[c]))); flurry(mini(list), { x: cx + d.x, y: cy + d.y, z: unit(R) * 2 * (far + 1) * d.z }, reduced ? null : mini(list, 240)); };
  const feast = mine => { hop = hop.map((_, i) => now + .1 * i); [...mine.values()].slice(0, 22).forEach((img, i) => flurry(img, { x: (i % 11 + .5) * pic.w / 11, y: pic.h, z: 40 })); };
  const unfold = () => { fall = null; for (const [c, f] of on) f.t = now + .03 * see.level.get(c); tell(); };            // the tips follow a little later than the middle
  const pluck = (n, from = plucks++ % 6) => {
    touched = true; letGo(); fall = null; on = feather(random(n, mirror)); settle(true); hop[from] = now; if (reduced) { tell(); pic.redraw(); return; }
    fall = { t: now, goose: from }; here = ''; count(); speak(b(`A feather of ${n} ${n > 1 ? 'hexagons' : 'hexagon'}. `), 'Six turned copies around the gold middle make a snowflake.');
  };
  const poke = (q, r) => {
    const c = six(q, r); touched = true; if (fall) unfold(); if (!c) { spin = now; speak(b('A sixth of a turn, '), 'and it looks the same.'); return; } if (RING[c] > R) return;
    const add = !on.has(c), s = place(pic.w, pic.h).unit(R);
    for (const o of new Set(mirror ? [c, MIRROR[c]] : [c])) if (add && !on.has(o)) { let at, near = 1e9; copies(o, (a, e) => { const d = Math.hypot(X(a - q), Y(a - q, e - r)); if (d < near) { near = d; at = [a, e]; } }); on.set(o, { at, t: now }); }
      else if (!add && on.delete(o) && !reduced) copies(o, (a, e) => crumbs.push({ x: s * X(a), y: s * Y(a, e), u: (rand() - .5) * 60, w: (rand() - .5) * 8, t: now, felt: see.level.get(o) % 2 ? 'white' : 'ice' }));
    settle(false); tell(); pic.redraw();
  };
  pic.el.addEventListener('click', ev => {
    const [px, py] = pic.at(ev), { cx, cy, unit } = place(pic.w, pic.h), s = unit(R) * view; for (let i = 0; i < 6; i++) { const [x, y, u] = goose(i, pic.w); if (Math.max(Math.abs(px - x), Math.abs(py - y)) < 3.3 * u) { pluck(want, i); return; } }
    const q = (px - cx) / s / 1.5, r = (py - cy) / s / Math.sqrt(3) - q / 2; let best, near = 1; for (const a of [Math.floor(q), Math.ceil(q)]) for (const e of [Math.floor(r), Math.ceil(r)]) { const d = Math.hypot(X(a - q), Y(a - q, e - r)); if (d < near) { near = d; best = [a, e]; } } if (best) poke(...best); });

  const size = stepper('Size', sizes, want - 1, n => { want = n; pluck(n); }, n => 6 * n + 1); size.append(tally);
  const twin = button('Mirror', () => { mirror = !mirror; twin.setAttribute('aria-pressed', mirror); pic.redraw(); }, 'alt'); twin.setAttribute('aria-pressed', 'false');
  root.append(say, pic.el, btns(button('Pluck a feather', () => pluck(want), 'gold'), twin, button('Clear', () => { touched = true; letGo(); fall = null; on = new Map(); settle(true); tell(); pic.redraw(); }, 'alt')), size,
    el('p', { class: 'dim' }, 'Tap a hexagon and its five partners follow. Tap the gold middle to give the flake a sixth of a turn. A flake and its mirror image count as one.'));

  /* start: snow from the uniform samples in the data, and one of the prettiest flakes with 43 hexagons */
  const old = info.flakes.filter(f => f.n > 3 && f.n < 13); for (let i = 0; i < 10 && old.length; i++) { flurry(mini(old[Math.floor(rand() * old.length)].list)); Object.assign(snow[i], { y: rand(), a: rand() * 6 }); }
  on = feather([1, 2, 4, 7, 11, 12, 15]); for (const f of on.values()) f.t = -9; settle(true); tell();
  const io = new IntersectionObserver(e => { seen = e[0].isIntersecting; }); io.observe(pic.el);
  const stop = reduced ? null : loop((t, dt) => {
    if (!seen || !pic.w) return; now += dt; view = Math.abs(view - 1) < .004 ? 1 : view + (1 - view) * Math.min(1, dt * 9); crumbs = crumbs.filter(k => now - k.t < .9);
    for (const f of snow) { f.a += f.w * dt; if (f.from && now - f.t < 1.1) continue; f.big = null; f.y += f.v * dt / pic.h; f.x += Math.sin(now * .6 + f.p) * 6 * dt / pic.w; if (f.y > 1.08) { f.y = -.08; f.x = rand(); } }
    if (fall && now - fall.t >= FALL) unfold(); pic.redraw();
  });
  return () => { stop?.(); io.disconnect(); pic.stop(); };
};

/* ---- the check ---- */
Checks['06'] = async (data, say, kit) => {
  const { wait, fmt } = kit, info = read(data), start = performance.now(), secs = () => (performance.now() - start) / 1000; let rest = start;
  const breathe = async () => { if (performance.now() - rest > 40) { await wait(0); rest = performance.now(); } };
  // 1. The simple way: start with one six, add another in every possible place, keep one of each kind, and then look for holes.
  let crowd = new Map([['1', [1]]]); const simple = [1];
  for (let n = 1; n < PRINTED.length; n++) {
    let good = 0; const next = new Map();
    for (const list of crowd.values()) { if (!look(new Set(list)).holes.length) good++; if (n < PRINTED.length - 1) for (const c of list) for (let d = 0; d < 6; d++) { const o = NEXT[6 * c + d]; if (o > 0 && !list.includes(o)) { const more = [...list, o]; next.set(name(more), more); } } await breathe(); }
    simple.push(good); crowd = next;
  }
  await say(`Built piece by piece, here and now: ${simple.join(', ')} snowflakes with 1, 7, 13 and so on up to ${6 * simple.length - 5} hexagons. These are the numbers printed in 1992${simple.every((v, n) => v === +info.all(n)) ? ', and our table begins the same way' : ''}.`, simple.join() === PRINTED.join() && simple.every((v, n) => v === +info.all(n)));
  // 2. The fast way, one sixth at a time, as far as this device gets in a few seconds.
  const run = async g => { for (;;) { const x = g.next(); if (x.done) return x.value; await breathe(); } };
  let n = simple.length, took = 0; for (; n <= info.top && (n === simple.length || secs() + took * 5 < 9); n++) {
    const t = secs(), twins = (await run(census(n, false)))[n], perfect = (await run(census(n, true)))[n], all = (twins + perfect) / 2; took = secs() - t;
    await say(`${6 * n + 1} hexagons: ${fmt(all)} snowflakes, ${fmt(perfect)} of them mirror-perfect. ${all === +info.all(n) && perfect === +info.perfect(n) ? 'A new number, and our table has the same.' : `Our table says ${fmt(info.all(n))} and ${fmt(info.perfect(n))}!`}`, all === +info.all(n) && perfect === +info.perfect(n));
  }
  // 3. The pictures.
  const names = new Set(); let bad = 0, perfect = 0; for (const f of info.flakes) { const set = new Set(f.list), see = look(set); names.add(name(f.list)); perfect += see.perfect; if (set.size !== f.n || see.loose.length || see.holes.length || see.perfect !== f.perfect) bad++; await breathe(); }
  await say(`${info.flakes.length} example flakes in the data, ${perfect} of them mirror-perfect: each has the right size, is one piece, has no hole, and no two are the same.`, !bad && names.size === info.flakes.length);
  // 4. Is the plucking fair? Eleven snowflakes have 25 hexagons.
  const draw = plucker(kit.rng(6)), tally = new Map(); for (let i = 0; i < 1100; i++) { const k = name(draw(4, false)); tally.set(k, (tally.get(k) || 0) + 1); await breathe(); }
  const often = [...tally.values()], low = Math.min(...often), high = Math.max(...often);
  await say(`1,100 plucked feathers of 4 hexagons gave ${often.length} different snowflakes, each between ${low} and ${high} times. A fair draw gives about 100 each.`, often.length === +info.all(4) && low > 65 && high < 135);
  if (n <= info.top) await say(`Not repeated here: the counts from ${6 * n + 1} to ${6 * info.top + 1} hexagons. Each step up takes this simple program about five times longer; they come from a faster method on a bigger computer.`);
};
}
