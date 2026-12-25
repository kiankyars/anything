// Six geese a-laying: a snowflake is one feather made of hexagons, turned six times around a middle hexagon.
{
/* ---- the only place that knows how data.json is laid out ---- */
// Row n is about 6 n + 1 tiles. The table ends before the first count that no second program has confirmed.
const read = data => {
  const stop = data.table.findIndex(r => !(r.programs_agreeing > 1)), table = stop < 0 ? data.table : data.table.slice(0, stop);
  const adds = (r, n) => { const [all, perfect, pairs, both] = [r.snowflakes, r.perfect, r.lopsided, r.fixed].map(BigInt); return r.n === n && r.hexagons === 6 * n + 1 && all === perfect + pairs && both === perfect + 2n * pairs; };
  return { adds: table.filter(adds).length, all: n => table[n]?.snowflakes, perfect: n => table[n]?.perfect, top: table.length - 1, printed: data.published_until_n,
    flakes: (data.examples ?? []).map(e => ({ n: e.n, perfect: e.perfect, list: e.rings.flatMap((mask, k) => [...Array(k + 1).keys()].filter(i => Math.floor(mask / 2 ** i) % 2).map(i => k * (k + 1) / 2 + i + 1)) })) };
};
// The counts for 1, 7, 13 ... 55 tiles were published before (OEIS A253927, from papers by Cyvin, Brunvoll and Cyvin, 1989 and 1992).
const PRINTED = [1, 1, 2, 4, 11, 37, 136, 540, 2229, 9505];

/* ---- hexagons (q, r); a sixth of a turn takes (q, r) to (-r, q + r) ---- */
const DIR = [[1, 0], [0, 1], [-1, 1], [-1, 0], [0, -1], [1, -1]], RINGS = 60;                // more rings than any flake here needs
// Six hexagons that trade places when the flake turns are one "six" and share one number: 0 is the middle, ring k holds k sixes.
const six = (q, r) => { const k = Math.max(Math.abs(q), Math.abs(r), Math.abs(q + r)); if (!k) return 0; while (r < 0 || r >= k || q + r !== k) [q, r] = [-r, q + r]; return k * (k - 1) / 2 + r + 1; };
const AT = [[0, 0]], RING = [0], MIRROR = [0];                                     // one hexagon of each six, its ring, and the six seen in a mirror
for (let k = 1; k <= RINGS; k++) for (let i = 0; i < k; i++) { const c = AT.length; AT.push([k - i, i]); RING.push(k); MIRROR.push(i ? c + k - 2 * i : c); }
const NEXT = new Int16Array(AT.length * 6);                                        // the six hexagons around it, in a circle; -1 = beyond the last ring
AT.forEach(([q, r], c) => DIR.forEach(([a, b], d) => { const o = six(q + a, r + b); NEXT[6 * c + d] = o < AT.length ? o : -1; }));
const around = (c, fn) => { for (let d = 0; d < 6; d++) fn(NEXT[6 * c + d]); }, copies = (c, fn) => { let [q, r] = AT[c]; for (let k = 0; k < 6; k++) { fn(q, r); [q, r] = [-r, q + r]; } };

// What an eye sees: which sixes hang together with the middle (and how far along), which float free, which empty ones are shut in.
const look = on => {
  const keys = [...on.keys()], far = Math.max(0, ...keys.map(c => RING[c])), edge = far * (far + 1) / 2 + 1, level = new Map([[0, 0]]), air = new Set([edge]), rim = new Set(), holes = [];
  for (const [c, v] of level) around(c, o => { if (on.has(o) && !level.has(o)) level.set(o, v + 1); });
  for (const c of air) around(c, o => { if (o > 0 && o <= edge + far && !on.has(o)) air.add(o); });       // the ring just outside is all air; let the air flow in
  for (let c = 1; c < edge; c++) if (!on.has(c) && !air.has(c)) holes.push(c);
  for (const c of [0, ...keys]) around(c, o => { if (o > 0 && !on.has(o)) rim.add(o); });
  return { far, level, holes, rim: [...rim], loose: keys.filter(c => !level.has(c)), perfect: keys.every(c => on.has(MIRROR[c])) };
};
// a name that is the same for a flake and its mirror image
const name = list => [list, list.map(c => MIRROR[c])].map(l => [...l].sort((a, b) => a - b).join()).sort()[0];
// How many separate runs of felt lie around a hexagon? One run: it can come or go without cutting the flake or closing a ring.
const runs = (on, c) => { let k = 0, p = on[NEXT[6 * c + 5]]; for (let d = 0; d < 6; d++) { const o = on[NEXT[6 * c + d]]; if (o && !p) k++; p = o; } return k; };

// A fair way to a random snowflake: point at any six and switch it on or off, if the flake stays in one piece without holes.
// Every switch can be undone just as easily, so in the long run all flakes of one size come up equally often. We stop after some
// thousand switches, so this is very nearly fair, not perfectly.
const plucker = rand => {
  const on = new Uint8Array(AT.length); let size = 0, was;
  return (n, mirror) => {
    if (was !== mirror || size > n || !size) { on.fill(0); on[0] = on[1] = size = 1; was = mirror; }
    const sixes = n * (n + 1) / 2; let list, turns = 1000 + 50 * n * n;
    do {
      for (; turns > 0; turns--) {
        const c = 2 + Math.floor(rand() * (sixes - 1)), m = mirror ? MIRROR[c] : c, g = (on[c] ? -1 : 1) * (m === c ? 1 : 2);
        if (size + g > n || runs(on, c) !== 1) continue;
        on[c] ^= 1; if (m !== c) { if (runs(on, m) !== 1) { on[c] ^= 1; continue; } on[m] ^= 1; } size += g;
      }
      list = [...on.keys()].filter(c => c && on[c]); turns = 400 + 12 * n * n;      // wrong size or an unlucky coin: stir a little more
    } while (size !== n || rand() < .5 && !list.every(c => on[MIRROR[c]]));        // two mirror images count as one flake, so together they get one chance
    return list;
  };
};

// Every way to build outward from the first six, each exactly once (Redelmeier's method), with a running count of the holes.
// mirror = true: only the perfect ones, which look the same in a mirror. Returns how many without holes there are of each size; pauses now and then.
// It turns back early when there is no room left to fill the holes, one six for each.
const census = function* (N, mirror) {
  const on = new Uint8Array(AT.length), met = on.slice(), list = new Int16Array(12 * N + 24), at = new Int16Array(N + 2), top = at.slice(), count = Array(N + 1).fill(0);
  let len = 1, deep = 0, i = 0, size = 0, holes = 0, steps = 0; on[0] = met[0] = met[1] = list[0] = count[0] = 1;
  const add = c => { holes += runs(on, c) - 1; on[c] = 1; }, drop = c => { on[c] = 0; holes -= runs(on, c) - 1; };
  const meet = c => { for (let e = 6 * c; e < 6 * c + 6; e++) { const o = mirror ? Math.min(NEXT[e], MIRROR[NEXT[e]]) : NEXT[e]; if (!met[o]) { met[o] = 1; list[len++] = o; } } };
  for (;;) {
    if (i < len) {
      const c = list[i], m = mirror ? MIRROR[c] : c, g = m === c ? 1 : 2; if (size + g > N) { i++; continue; }
      add(c); if (m !== c) add(m); size += g; if (!holes) count[size]++;
      if (size + (holes || 1) <= N) { at[deep] = i++; top[deep++] = len; meet(c); if (m !== c) meet(m); if (!(++steps & 8191)) yield; continue; }
    } else { if (!deep) return count; i = at[--deep]; while (len > top[deep]) met[list[--len]] = 0; }
    const c = list[i++], m = mirror ? MIRROR[c] : c; if (m !== c) { drop(m); size--; } drop(c); size--;
  }
};

/* ---- the plaything ---- */
const TAU = 2 * Math.PI, X = q => 1.5 * q, Y = (q, r) => Math.sqrt(3) * (r + q / 2), CORNER = [0, 1, 2, 3, 4, 5, 6].map(k => [Math.cos(k * TAU / 6), Math.sin(k * TAU / 6)]);
const hexagon = (g, x, y, s) => { CORNER.forEach(([a, b], k) => { if (k < 6) g[k ? 'lineTo' : 'moveTo'](x + s * a, y + s * b); }); g.closePath(); };
const clamp = t => Math.max(0, Math.min(1, t)), mix = (a, b, t) => a + (b - a) * t, soft = t => t * t * (3 - 2 * t), land = t => 1 + 2.1 * (t - 1) ** 3 + 1.1 * (t - 1) ** 2;
const FAN = [3, -2, 2, -1, 1, 0], FALL = 1.2, OPEN = .75, SHELF = 11;              // the six copies in drawing order; seconds; places on the shelf
const found = {};                                                                  // found[size]: name -> { list, img }; kept while the page is open

Toys['06'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, fmt, reduced } = kit, T = Stitch.THREAD, info = read(data), rand = Math.random, random = plucker(rand), dpr = Math.min(3, devicePixelRatio || 1);
  const sizes = Array.from({ length: info.top }, (_, i) => i + 1);
  let on = new Map(), see, want = 7, mirror = false;                               // the flake: six -> { at: its hexagon on the feather, t: when it opens }
  let now = 0, seen = true, touched = false, fall = null, spin = -9, news = -9, busy = 0, here = '', plucks = 0, hop = Array(6).fill(-9), snow = [], crumbs = [];
  let R = 5, view = 1, rim, light, tiles = {}, gander = {}, quilt, still, rest = false, tall = 0, wide = 0;

  /* small pictures, drawn once */
  const paper = (w, h, fn, c = document.createElement('canvas')) => { c.width = Math.ceil(w); c.height = Math.ceil(h); fn(c.getContext('2d')); return c; };
  const felt = (hex, S) => paper(2.1 * S, 2.1 * S, g => {
    const r = kit.rng(7); g.translate(1.05 * S, 1.05 * S); g.beginPath(); hexagon(g, 0, 0, S * .985); g.fillStyle = Stitch.shade(hex, .8); g.fill();
    g.beginPath(); hexagon(g, 0, 0, S * .92); g.fillStyle = hex; g.fill(); g.clip(); g.lineWidth = Math.max(.6, S * .025);
    for (let i = 0; i < 70; i++) { const a = r() * TAU, d = Math.sqrt(r()) * S, b = a + r() * 3, x = d * Math.cos(a), y = d * Math.sin(a);      // short fibres
      g.strokeStyle = Stitch.shade(hex, i % 2 ? .93 : 1.05); g.beginPath(); g.moveTo(x, y); g.lineTo(x + S * .16 * Math.cos(b), y + S * .16 * Math.sin(b)); g.stroke(); }
  });
  const reach = list => Math.max(1, ...list.map(c => Math.hypot(X(AT[c][0]), Y(...AT[c]))));
  const mini = (list, D = 48 * dpr) => paper(D, D, g => {
    const s = D / 2 / (reach(list) + 1); g.translate(D / 2, D / 2); g.fillStyle = C.white; g.beginPath(); for (const c of list) copies(c, (q, r) => hexagon(g, s * X(q), s * Y(q, r), s * .93)); g.fill();
    g.fillStyle = C.gold; g.beginPath(); hexagon(g, 0, 0, s * .93); g.fill();
  });

  /* where things are */
  const place = (w, h) => { const strip = Math.min(48, w * .105), H = h - strip - 8; return { strip, cx: w / 2, cy: H / 2 + 4, unit: r => Math.min(H / (Math.sqrt(3) * (2 * r + 1)), w / (3 * r + 2)) }; };
  const goose = (i, w) => {                                                        // three in each upper corner; u = one stitch
    const u = Math.round(Math.min(9, w * .0195) * dpr) / dpr, k = i < 3 ? i : 5 - i, x = 5 + u * (k === 1 ? 10 : 3), y = 5 + u * (k === 2 ? 10.4 : 3); return [i < 3 ? x : w - x, y, u]; };
  const drift = (w, h) => {                                                        // the falling feather, swaying less and less
    const { cx, cy } = place(w, h), [x, y] = goose(fall.goose, w), p = clamp((now - fall.t) / FALL), e = soft(p), sway = p * TAU * 1.5;
    return { x: (x - cx) * (1 - e) + Math.sin(sway) * (1 - p) * w * .12, y: (y - cy) * (1 - p), a: Math.cos(sway) * .7 * (1 - p), z: mix(.3, 1, e) }; };

  /* around the origin, under the snow: lighter places where the flake can grow, and the mirror lines; s = side of a hexagon */
  const patch = (list, size = .93) => { const p = new Path2D(); for (const c of list) copies(c, (q, r) => hexagon(p, X(q), Y(q, r), size)); return p; };
  const ground = (g, s) => {
    g.save(); g.scale(s, s); if (!fall) { g.fillStyle = C.light; g.fill(light); }
    if (!fall && !touched && !reduced) { g.globalAlpha = Math.sin(Math.PI * clamp(now % 2 / 1.2)); g.fillStyle = T.L; g.fill(patch([rim[Math.floor(now / 2) * 5 % rim.length]])); }      // before the first tap, six of them wave
    g.restore(); if (!mirror) return; g.save(); g.strokeStyle = C.gold; g.globalAlpha = .8; g.lineWidth = 1.5; g.setLineDash([5, 5]); g.beginPath();
    for (let k = 0; k < 6; k++) { const a = k * TAU / 12, l = s * (k % 2 ? 1.73 : 1.5) * (R + .4), x = l * Math.cos(a), y = l * Math.sin(a); g.moveTo(-x, -y); g.lineTo(x, y); } g.stroke(); g.restore();
  };
  /* over the snow: the flake; d = where the feather is while it falls */
  const paint = (g, s, d) => {
    // first all felt, then all thread; while the flake opens, the copies fan out from the one feather
    const turn = reduced ? 0 : TAU / 6 * (land(clamp((now - spin) / .8)) - 1), age = f => reduced ? 1 : clamp((now - f.t) / OPEN);
    const sew = fn => { for (const k of d ? [0] : FAN) for (const [c, f] of on) { g.save(); if (d) { g.translate(d.x, d.y); g.rotate(d.a); g.scale(d.z, d.z); } g.rotate(turn + k * land(age(f)) * TAU / 6); g.scale(s, s); fn(f, see.level.get(c)); g.restore(); } };
    if (mirror && !d) { g.save(); g.rotate(turn); g.scale(s, s); g.fillStyle = C.deep; g.fill(patch([...on.keys()].filter(c => see.level.has(c) && age(on.get(c)) === 1), 1.01)); g.restore(); }      // no mirror line shows through the seams
    sew((f, v) => { if (v === undefined) { g.globalAlpha = .5; g.translate(0, reduced ? 0 : .09 * Math.sin(now * 3)); } g.drawImage(v % 2 ? tiles.white : tiles.ice, X(f.at[0]) - 1.05, Y(...f.at) - 1.05, 2.1, 2.1); });
    g.save(); g.rotate(turn); g.drawImage(tiles.gold, -1.05 * s, -1.05 * s, 2.1 * s, 2.1 * s); g.restore(); g.lineCap = 'round';
    sew(f => { g.strokeStyle = C.blue; g.lineWidth = .08; g.stroke(f.hem); g.strokeStyle = T.B; g.lineWidth = .14; g.stroke(f.vein); if (!d) { g.globalAlpha = reduced ? 1 : clamp((now - f.t - OPEN * .8) / .3); g.stroke(f.tie); } });
    if (d || !see.holes.length) return;
    const e = s * .32; g.strokeStyle = C.orange; g.lineWidth = Math.max(2, s * .17); g.beginPath();      // a cross in every hole
    for (const c of see.holes) copies(c, (q, r) => { const x = s * X(q), y = s * Y(q, r); g.moveTo(x - e, y - e); g.lineTo(x + e, y + e); g.moveTo(x + e, y - e); g.lineTo(x - e, y + e); }); g.stroke();
  };

  const pic = canvas(w => Math.min(w, 520), (g, w, h) => {
    const { strip, cx, cy, unit } = place(w, h), full = unit(R), s = full * view, key = `${w} ${h} ${R}`, layer = (c, fn) => paper(w * dpr, h * dpr, g => { g.scale(dpr, dpr); g.translate(cx, cy); fn(g); }, c);
    if (tiles.key !== key) {
      const S = full * dpr; rest = false; tiles = { key, white: felt(T.W, S), ice: felt(T.I, S), gold: felt(T.Y, S) };
      quilt = layer(quilt, g => { g.fillStyle = C.felt; g.beginPath(); for (let q = -R; q <= R; q++) for (let r = Math.max(-R, -R - q); r <= Math.min(R, R - q); r++) hexagon(g, full * X(q), full * Y(q, r), full * .93); g.fill(); });
    }
    const put = (img, x, y, z, a = 0) => { g.save(); g.translate(x, y); g.rotate(a); g.drawImage(img, -z / 2, -z / 2, z, z); g.restore(); };
    g.fillStyle = C.deep; g.fillRect(0, 0, w, h); g.drawImage(quilt, cx * (1 - view), cy * (1 - view), w * view, h * view); g.save(); g.translate(cx, cy); ground(g, s); g.restore();
    for (const f of snow) {                                                        // earlier flakes fall as snow: the near ones larger, brighter and faster
      const p = f.from ? soft(clamp((now - f.t) / 1.1)) : 1, o = f.from ?? { x: 0, y: 0, z: 0 }; g.globalAlpha = mix(1, f.z / 120, p);
      put(p < 1 && f.big || f.img, mix(o.x, f.x * w, p), mix(o.y, f.y * h, p), mix(o.z, f.z, p), f.a); }
    g.globalAlpha = 1;
    if (now > busy && view === 1 && !see.loose.length) { if (!rest) { still = layer(still, g => paint(g, s)); rest = true; } g.drawImage(still, 0, 0, w, h); }      // at rest one picture is enough
    else { rest = false; g.save(); g.translate(cx, cy); paint(g, s, fall && drift(w, h)); g.restore(); }
    for (const k of crumbs) { const t = now - k.t; put(tiles[k.felt], cx + k.x + k.u * t, cy + k.y + 60 * t + 220 * t * t, 2.1 * s * clamp(1 - t / .9), k.w * t); }
    // six geese; the plucked one hops
    const u = goose(0, w)[2]; if (gander.u !== u) gander = { u, img: Stitch.sprite(6, Math.round(u * dpr)) };
    for (let i = 0; i < 6; i++) { const [x, y] = goose(i, w), t = clamp((now - hop[i]) / .6); g.save(); g.translate(x, y - Math.abs(Math.sin(t * TAU)) * u * 1.4); if (i < 3) g.scale(-1, 1); g.drawImage(gander.img, -3 * u, -3 * u, 6 * u, 6 * u); g.restore(); }
    // the shelf: flakes of this size found so far; a dot for each empty place; a gold line under all of them when none is missing
    const mine = [...found[want]?.entries() ?? []], total = +info.all(want), late = Math.max(0, mine.length - SHELF), room = w / SHELF, z = Math.min(room, strip) - 3, y = h - strip / 2;
    g.fillStyle = C.felt; g.fillRect(0, h - strip, w, strip);
    for (let i = 0; i < Math.min(SHELF, total); i++) {
      const x = room * (i + .5), it = mine[late + i], mark = it && it[0] === here;
      if (it) put(it[1].img, x, y, z * (mark && !reduced ? 2.2 - 1.2 * soft(clamp((now - news) / .5)) : 1)); else { g.fillStyle = C.light; g.beginPath(); hexagon(g, x, y, 4); g.fill(); }
      g.fillStyle = C.gold; if (mine.length === total && total > 1) g.fillRect(room * i, h - 3, room, 3); else if (mark) g.fillRect(x - z * .3, h - 3, z * .6, 3); }
  }, 'A honeycomb with a snowflake of felt tiles in the middle, and six stitched geese in the corners');

  /* words */
  const b = t => el('b', {}, t), say = el('p', { class: 'say', 'aria-live': 'polite' }), tally = el('span', { style: 'flex:1 1 0;line-height:1.2' });
  const speak = (...words) => {                                                    // the line may grow once, but the picture below never jumps back and forth
    say.replaceChildren(...words); if (wide !== root.clientWidth) { wide = root.clientWidth; tall = 0; say.style.minHeight = wide > 335 ? '2.9em' : '4.35em'; }
    if (say.offsetHeight > tall) say.style.minHeight = (tall = say.offsetHeight) + 'px'; };
  const count = () => { const k = found[want]?.size ?? 0, all = info.all(want); tally.textContent = on.size > info.top ? '' : all > 1e6 ? `${k} found` : `${k} of ${fmt(all)} found`; };
  const tell = twins => {                                                          // twins: its mirror image was added a moment ago
    const n = on.size, sum = 6 * n + 1, all = info.all(n), ok = !see.loose.length && !see.holes.length; here = '';
    if (!n) speak('One tile alone. Tap a light hexagon beside it, and six tiles come at once.');
    else if (see.loose.length) speak(b('Not in one piece. '), `${6 * see.loose.length} tiles float free. Join them to the rest, or tap them away.`);
    else if (!ok) speak(b('It has holes. '), `Fill the ${6 * see.holes.length} places marked with a cross, and it is a snowflake.`);
    if (n && ok) {
      const mine = found[n] ||= new Map(), list = [...on.keys()], old = mine.has(here = name(list)); if (!old) mine.set(here, { list, img: mini(list) }); news = now;
      const best = info.perfect(n), again = 'You have found this one before.', lead = b(twins ? `With its mirror image: ${sum} tiles. ` : `${n} × 6 + 1 = ${sum} tiles. `);
      if (all === undefined) speak(lead, 'That is beyond my count.');
      else if (+all === 1) speak(lead, 'The only snowflake of this size.');
      else if (!old && mine.size === +all) { feast(mine); speak(b(all > 2 ? `You have all ${all}! ` : 'You have both! '), `There is no other snowflake with ${sum} tiles. With ${sum + 6} there are ${fmt(info.all(n + 1))}.`); }
      else if (twins) speak(lead, old ? again : `One of ${fmt(best)} perfect snowflakes of this size.`);
      else if (n > 12) speak('One of ', b(fmt(see.perfect ? best : all)), `${see.perfect ? ' perfect' : ''} snowflakes of ${sum} tiles. `, old ? again : 'That count is new.');      // the large numbers take the stage
      else speak(lead, `One of ${fmt(all)} snowflakes${old ? '. ' + again : +all === +best ? ', and both are perfect.' : see.perfect ? `, and one of ${fmt(best)} perfect ones.`
        : n > info.printed ? '. That count is new.' : '. In a mirror it whirls the other way.'}`);
      if (see.perfect && !mirror && !old && n > 3) cheer();              // perfect by luck: the geese are pleased
    }
    count();
  };

  /* changing the flake */
  const thread = () => { for (const [c, f] of on) {                                // hem = running stitch along the outside, vein = thread to the hexagons nearer to the middle, tie = the same across to the next feather
    const [q, r] = f.at, x = X(q), y = Y(q, r), v = see.level.get(c); f.vein = new Path2D(); f.tie = new Path2D(); f.hem = new Path2D();
    DIR.forEach(([a, e], d) => {
      const o = six(q + a, r + e), at = on.get(o)?.at, [p, w] = [CORNER[d], CORNER[d + 1]], dot = t => [x + .76 * mix(p[0], w[0], t), y + .76 * mix(p[1], w[1], t)];
      if (o && !at) for (const t of [.12, .58]) { f.hem.moveTo(...dot(t)); f.hem.lineTo(...dot(t + .3)); }
      if (v !== undefined && see.level.get(o) === v - 1) { const l = !o || at[0] === q + a && at[1] === r + e ? f.vein : f.tie; l.moveTo(x, y); l.lineTo(X(q + a), Y(q + a, r + e)); }
    }); } };
  const settle = fit => {
    see = look(on); thread(); rest = false; busy = now + 1.7; if (on.size) size.set((want = Math.min(info.top, on.size)) - 1); if (on.size > want) size.querySelector('output').textContent = 6 * on.size + 1;
    const r = Math.max(4, see.far + 1, fit ? 0 : R), { unit } = place(pic.w, pic.h); if (r !== R) { view = pic.w && !reduced ? view * unit(R) / unit(r) : 1; R = r; }      // the picture zooms softly
    light = patch(rim = see.rim.filter(c => RING[c] <= R)); };
  // one feather: one hexagon from every six, all hanging together, held as upright as possible
  const feather = list => {
    const out = new Map(), line = [[0, -1]]; for (const [q, r] of line) { const c = six(q, r); if (!list.includes(c) || out.has(c)) continue; out.set(c, { at: [q, r], t: now }); for (const [a, e] of DIR) line.push([q + a, r + e]); }
    const all = [...out.values()], turn = () => { for (const f of all) f.at = [-f.at[1], f.at[0] + f.at[1]]; }, high = DIR.map(() => { turn(); return all.reduce((v, f) => v - Y(...f.at), 0); });
    for (let k = high.indexOf(Math.max(...high)); k >= 0; k--) turn(); return out; };
  const free = f => { if (f.big) f.big.width = 0; f.big = null; };                 // phones have little room for pictures
  const flurry = (img, from, big) => { snow.push({ img, big, x: rand(), y: .4 + rand() * .4, z: 22 + rand() * 24, a: 0, w: (rand() - .5) * .5, p: rand() * 9, t: now, from: reduced ? null : from }); if (snow.length > 16) free(snow.shift()); };
  const letGo = () => {                                                            // the old flake becomes snow; on its way it still shows its felt and thread
    if (!on.size || !pic.w) return; const { cx, cy, unit } = place(pic.w, pic.h), s = unit(R) * view, d = fall ? drift(pic.w, pic.h) : { x: 0, y: 0, z: 1 }, list = [...on.keys()], z = 2 * s * (reach(list) + 1), D = Math.min(600, z * dpr);
    flurry(mini(list), { x: cx + d.x, y: cy + d.y, z: z * d.z }, reduced || fall ? null : paper(D, D, g => { g.translate(D / 2, D / 2); g.scale(D / z, D / z); if (rest) g.drawImage(still, -cx, -cy, pic.w, pic.h); else paint(g, s); })); };
  const cheer = () => { hop = hop.map((_, i) => now + .1 * i); };
  const feast = mine => { cheer(); [...mine.values()].slice(-SHELF).forEach(({ img }, i) => flurry(img, { x: (i + .5) * pic.w / SHELF, y: pic.h, z: 40 })); };
  const unfold = () => { fall = null; busy = now + 1.7; const lag = Math.min(.03, .7 / Math.max(...see.level.values())); for (const [c, f] of on) f.t = now + lag * see.level.get(c); tell(); };      // the tips follow a little later than the middle
  const waft = (t, from, jump) => { fall = { t, goose: from }; here = ''; count();
    if (jump && want > 1) speak(b(fmt(mirror ? info.perfect(want) : info.all(want))), `${mirror ? ' perfect' : ''} snowflakes have ${6 * want + 1} tiles. Here comes one.`);
    else speak(b(`A feather of ${want} ${want > 1 ? 'tiles' : 'tile'}. `), 'Six turned copies around the gold middle make a snowflake.'); };
  const pluck = (from = plucks++ % 6, jump) => {
    touched = true; letGo(); fall = null; on = feather(random(want, mirror)); settle(true); hop[from] = now; if (reduced) { tell(); pic.redraw(); return; }
    waft(now, from, jump); };
  const poke = (q, r) => {
    const c = six(q, r), add = !on.has(c), s = place(pic.w, pic.h).unit(R); touched = true; if (fall) unfold();
    if (!c) { spin = now; busy = Math.max(busy, now + 1); rest = false; speak(b('A sixth of a turn, '), 'and it looks the same.'); return; } if (!(RING[c] <= R && RING[c] < RINGS)) return;
    for (const o of new Set([c, mirror ? MIRROR[c] : c])) {
      if (add && !on.has(o)) { let at, near = 1e9; copies(o, (a, e) => { const d = Math.hypot(X(a - q), Y(a - q, e - r)); if (d < near) { near = d; at = [a, e]; } }); on.set(o, { at, t: now }); }
      if (!add && on.delete(o) && !reduced) copies(o, (a, e) => crumbs.push({ x: s * X(a), y: s * Y(a, e), u: (rand() - .5) * 60, w: (rand() - .5) * 8, t: now, felt: see.level.get(o) % 2 ? 'white' : 'ice' })); }
    settle(false); tell(); pic.redraw(); };
  pic.el.addEventListener('click', ev => {
    const [px, py] = pic.at(ev), { strip, cx, cy, unit } = place(pic.w, pic.h), s = unit(R) * view;
    for (let i = 0; i < 6; i++) { const [x, y, u] = goose(i, pic.w); if (Math.max(Math.abs(px - x), Math.abs(py - y)) < 3 * u) { pluck(i); return; } }
    if (py > pic.h - strip) {                                                      // a flake on the shelf comes back
      const mine = [...found[want]?.values() ?? []], it = mine[Math.max(0, mine.length - SHELF) + Math.floor(px / pic.w * SHELF)]; if (it) { touched = true; letGo(); on = feather(it.list); settle(true); unfold(); pic.redraw(); } return; }
    const q = (px - cx) / s / 1.5, r = (py - cy) / s / Math.sqrt(3) - q / 2; let best, near = 1;
    for (const a of [Math.floor(q), Math.ceil(q)]) for (const e of [Math.floor(r), Math.ceil(r)]) { const d = Math.hypot(X(a - q), Y(a - q, e - r)); if (d < near) { near = d; best = [a, e]; } } if (best) poke(...best); });

  /* controls */
  const size = stepper('Size', sizes, want - 1, n => {                              // one six at a time at first, four at a time from 73 tiles on
    want = n < 13 ? n : n > want ? Math.min(info.top, 4 * Math.ceil(n / 4)) : 4 * Math.floor(n / 4); size.set(want - 1); pluck(undefined, true); }, n => 6 * n + 1); size.append(tally);
  const twin = button('Mirror', () => {                                            // holding a mirror to the flake adds its mirror image, and fills the holes that this may close
    mirror = !mirror; twin.setAttribute('aria-pressed', mirror); touched = true; if (fall) unfold(); const n = on.size;
    if (mirror) for (const [c, f] of [...on]) if (!on.has(MIRROR[c])) on.set(MIRROR[c], { at: [-f.at[0], f.at[0] + f.at[1]], t: now });
    const { loose, holes } = look(on); if (on.size > n && !loose.length) for (const c of holes) on.set(c, { at: AT[c], t: now + .3 });
    settle(false); if (on.size > n) tell(true); else if (mirror) speak(b('Mirror on. '), 'One tap may bring twelve tiles now, and every snowflake is perfect.'); else speak(b('Mirror off. '), 'Six at a time again, and feathers may whirl.');
    pic.redraw(); }, 'alt'); twin.setAttribute('aria-pressed', 'false');
  root.append(say, pic.el, btns(button('Pluck a feather', () => pluck(), 'gold'), twin, button('Clear', () => { touched = true; letGo(); fall = null; on = new Map(); settle(true); tell(); pic.redraw(); }, 'alt')), size,
    el('p', { class: 'dim' }, 'Tap a hexagon to add or take away six tiles, or the gold middle for a sixth of a turn. A flake that looks the same in a mirror is perfect. Can you find all 4 with 19 tiles?'));

  /* start: snow from the samples in the data. At first sight a goose drops a feather by itself: one of the prettiest flakes with 43 tiles, later others */
  const early = info.flakes.filter(f => f.n > 3 && f.n < 13), pretty = early.filter(f => f.perfect && f.n > 6), any = list => list[Math.floor(rand() * list.length)].list;
  for (let i = 0; i < 10 && early.length; i++) { flurry(mini(any(early))); Object.assign(snow[i], { y: rand(), a: rand() * 6 }); }
  on = feather(found[7] && pretty.length ? any(pretty) : [1, 2, 4, 7, 11, 12, 15]); settle(true); if (reduced) tell(); else waft(1e9, 1);
  const io = new IntersectionObserver(([e]) => {
    seen = e.isIntersecting; if (fall?.t === 1e9 && (e.intersectionRatio >= .7 || e.intersectionRect.height > innerHeight * .6)) hop[1] = fall.t = now;      // most of the picture is in view, or most of a low screen is filled
  }, { threshold: [0, .3, .5, .7] }); io.observe(pic.el);
  const stop = reduced ? null : loop((t, dt) => {
    if (!seen || !pic.w) return; now += dt; view = Math.abs(view - 1) < .004 ? 1 : view + (1 - view) * Math.min(1, dt * 9); crumbs = crumbs.filter(k => now - k.t < .9);
    for (const f of snow) { f.a += f.w * dt; if (f.from && now - f.t < 1.1) continue; free(f); f.y += f.z * .36 * dt / pic.h; f.x += Math.sin(now * .6 + f.p) * 6 * dt / pic.w; if (f.y > 1.08) { f.y = -.08; f.x = rand(); } }
    if (fall && now - fall.t >= FALL) unfold(); if (rand() < dt / 7) hop[Math.floor(rand() * 6)] = now; pic.redraw();
  });
  return () => { stop?.(); io.disconnect(); pic.stop(); snow.forEach(free); for (const c of [still, quilt, pic.el]) if (c) c.width = 0; };
};

/* ---- the check ---- */
// The fast way, as the page tells it: one sixth of a flake on a paper cone, laid tile by tile, ring after ring. Of all that lies there only the rim is
// remembered, and for every rim how many patches of each size share it. cells = the tiles of the rim as bits; the lowest is covered next, the highest
// is the newest. ties = how they hang together further in: put a fence between every filled tile and an empty one beside it on the rim. Behind the
// rim these fences run on and meet in pairs. One bit for each fence: 1 if its partner comes later on the rim, 0 if it came before.
const ones = v => { v -= v >> 1 & 0x55555555; v = (v & 0x33333333) + (v >> 2 & 0x33333333); return Math.imul(v + (v >> 4) & 0x0f0f0f0f, 0x01010101) >> 24; };
const longer = (a, n) => { if (a.length >= n) return a; const b = new a.constructor(Math.max(n, 2 * a.length)); b.set(a); return b; };
const cone = async (N, breathe) => {                                               // how many patches of 1 ... N tiles (N up to 30, then a rim fits into 31 bits); a flake and its mirror image count as two here
  const total = Array(N + 1).fill(0), widest = new Int32Array(40), stack = new Int32Array(40); total[0] = total[1] = 1;
  const layer = () => ({ n: 0, cells: new Int32Array(64), ties: new Int32Array(64), low: new Int32Array(64), at: new Int32Array(65), many: new Float64Array(1024) });      // many[at[s]] ... = the patches with rim s and size low[s], low[s] + 1, ...
  let was = layer(), now = layer(), hash = []; was.n = was.cells[0] = was.low[0] = was.many[0] = 1; was.at[1] = N;                       // ring 1: its one tile is there
  // How many tiles are missing at least? Of all gaps on the rim that hang together further in, all but the widest must be bridged. A gap of g tiles takes g + 1, or g beside the newest tile.
  const missing = (c, b, k) => {
    const fence = c ^ (c >> 1 | (c & 1) << k - 1), fresh = c >> k - 1 & 1; let run = 0, f = 0, up = 0, w = 0, sum = 0, air = 1; widest[0] = 0;
    if (!(c & 1)) while (run < k && !(c >> k - 1 - run & 1)) run++;                 // the first gap may begin at the other end of the rim
    for (let i = 0, stop = k - run; i < stop; i++) {
      if (!(c >> i & 1)) run++; if (!(fence >> i & 1)) continue;
      if (!(c >> i & 1)) { const g = run > i && fresh ? run : run + 1; sum += g; if (g > widest[f]) widest[f] = g; run = 0; }
      if (b >> w++ & 1) { stack[up++] = f; f = air++; widest[f] = 0; } else f = stack[--up]; }
    while (air) sum -= widest[--air]; return sum; };
  // Lay tile j of ring k, empty (x = 0) or filled (x = 1), on the rims a ... z.
  const lay = (k, j, a, z) => {
    const { cells: C, ties: B, low: L, at: A, many: M } = was, { cells, ties, low, at } = now, T = j > 1 ? k : k - 1, mask = hash.length - 1; let { n, many } = now, used = at[n];
    for (let s = a; s < z; s++) {
      const c = C[s], b = B[s], end = A[s + 1]; let from = A[s], size = L[s]; while (from < end && !M[from]) { from++; size++; } if (from === end) continue;
      const under = c & 1, left = c >> T - 1 & 1, right = T > 1 ? c >> 1 & 1 : under, m = ones(c ^ (c >> 1 | under << T - 1));       // the tiles it touches; under is covered now, except by the first tile of a ring
      for (let x = 0; x < 2; x++) {
        const d = j > 1 ? c >> 1 | x << T - 1 : c | x << T; let e = b, p = 0, deep = 1;
        if (j === 1 || under === right) { if (left === under && x !== under) e |= 1 << m; }       // two new fences, partners
        else {
          while (deep) deep += b >> ++p & 1 ? 1 : -1;                                // p = the partner of the first fence
          if (left === under || x === under) e = b >> 1 | 1 << p - 1;                // the first fence goes on as the last one
          else if (p === m - 1) continue;                                            // first and last are partners: this would close a hole, or lose a piece
          else { let r = m - 1; deep = 1; while (deep) deep += b >> --r & 1 ? -1 : 1; e = (b | 1 << p) >> 1 & ~(1 << r - 1) & (1 << m - 2) - 1; }      // first and last meet, so their partners become partners
        }
        let h = Math.imul(d, 0x9E3779B1) ^ Math.imul(e, 0x85EBCA6B), t; h = (h ^ h >>> 15) & mask;                       // look the new rim up
        while ((t = hash[h]) && (cells[t - 1] !== d || ties[t - 1] !== e)) h = h + 1 & mask;
        if (!t) {                                                                    // a rim we have not seen: at least one tile in each ring behind it, at most N in the end
          const least = ones(d) + k - 2, room = Math.max(0, N + 1 - missing(d, e, k) - least); hash[h] = t = ++n; cells[t - 1] = d; ties[t - 1] = e; low[t - 1] = least;
          if (used + room > many.length) many = longer(many, used + room); many.fill(0, used, used += room); at[t] = used; }
        const skip = Math.max(0, low[t - 1] - size - x); for (let i = from + skip, o = at[t - 1] + size + x + skip - low[t - 1]; i < end && o < at[t]; i++, o++) many[o] += M[i];
      } }
    now.n = n; now.many = many; };
  for (let k = 2; k <= N; k++) for (let j = 1; j <= k; j++) {
    const most = 2 * was.n, slots = 2 ** Math.ceil(Math.log2(2 * most)); if (hash.length === slots) hash.fill(0); else hash = new Int32Array(slots); now.n = 0; for (const key of ['cells', 'ties', 'low', 'at']) now[key] = longer(now[key], most + 1);
    for (let s = 0; s < was.n; s += 2048) { lay(k, j, s, Math.min(was.n, s + 2048)); await breathe(); }
    [was, now] = [now, was]; const { n, low, at, many } = was;
    if (j === k) for (let s = 0; s < n; s++) if (at[s + 1] - at[s] === N + 1 - low[s]) for (let i = at[s]; i < at[s + 1]; i++) total[low[s] + i - at[s]] += many[i];      // the ring is full; where nothing is missing the patch is in one piece
  }
  return total;
};

Checks['06'] = async (data, say, kit) => {
  const { wait, fmt } = kit, info = read(data), start = performance.now(), secs = () => (performance.now() - start) / 1000; let rest = start;
  const breathe = async () => { if (performance.now() - rest > 40) { await wait(0); rest = performance.now(); } };
  const run = async g => { for (;;) { const x = g.next(); if (x.done) return x.value; await breathe(); } };
  // Compare counts for sizes a ... z with the table; text = what to say if they agree.
  const compare = async (all, perfect, a, z, text) => {
    for (let n = a; n <= z; n++) if (String(all[n]) !== String(info.all(n)) || String(perfect[n]) !== String(info.perfect(n)))
      return say(`${6 * n + 1} tiles: this device counts ${fmt(all[n])} snowflakes, ${fmt(perfect[n])} of them perfect. My table says ${fmt(info.all(n))} and ${fmt(info.perfect(n))}.`, false);
    return say(text, true); };
  // 1. The simple way: start with one six, add another in every possible place, keep one of each kind, and only then look for holes.
  let crowd = new Map([['1', [1]]]); const simple = [1], fine = [1];               // all of each size, and the perfect ones
  for (let n = 1; n < PRINTED.length; n++) {
    let good = 0, best = 0; const next = new Map();
    for (const list of crowd.values()) {
      const see = look(new Set(list)); if (!see.holes.length) { good++; best += see.perfect; }
      if (n + 1 < PRINTED.length) for (const c of list) around(c, o => { if (o > 0 && !list.includes(o)) next.set(name([...list, o]), [...list, o]); });
      await breathe();
    }
    simple.push(good); fine.push(best); crowd = next;
  }
  if (simple.join() !== PRINTED.join()) await say(`Built piece by piece: ${simple.join(', ')}. The published numbers are ${PRINTED.join(', ')}.`, false);
  else await compare(simple, fine, 0, 9, `Built piece by piece: ${simple.join(', ')} snowflakes with 1, 7, 13, … 55 tiles. These are the ten published numbers, and my table begins with them.`);
  // 2. Every flake once, up to 73 tiles. A flake and its mirror image come up as two, a perfect one only once, so: (count + perfect ones) / 2.
  const half = (count, perfect) => count.map((v, n) => (v + perfect[n]) / 2);
  let perfect = await run(census(12, true)), all = half(await run(census(12, false)), perfect);
  await compare(all, perfect, 0, 12, `Visited one by one: ${fmt(all[10])} snowflakes with 61 tiles, ${fmt(all[11])} with 67 and ${fmt(all[12])} with 73. These numbers are new, and my table has the same.`);
  // 3. The fast way, two sizes further each time, as far as this device gets in about ten seconds. (All numbers here stay below 2^53, so they are exact.)
  let N = 20, took = 0;
  for (; N < 27 && (!took || secs() + took * (N > 22 ? 3.3 : 2.5) < 10); N += 2) {       // each round takes about three times as long as the one before
    const t = secs(); perfect = await run(census(N, true)); all = half(await cone(N, breathe), perfect); took = secs() - t;
    await compare(all, perfect, 0, N, N === 20 ? `Counted on the paper cone: the same ${N - 7} numbers again, and all the others up to 121 tiles, where there are ${fmt(all[N])} snowflakes. My table has the same.`
      : `${6 * N - 5} and ${6 * N + 1} tiles: ${fmt(all[N - 1])} and ${fmt(all[N])} snowflakes, as in my table.`);
  }
  // 4. The table and the pictures.
  await say(`Every snowflake is perfect or differs from its mirror image. ${info.adds === info.top + 1 ? 'In all' : 'Only in ' + info.adds + ' of'} ${info.top + 1} rows of my table, up to ${6 * info.top + 1} tiles, the two kinds add up to the total.`, info.adds === info.top + 1);
  const names = new Set(); let bad = 0, best = 0;
  for (const f of info.flakes) { const set = new Set(f.list), see = look(set); names.add(name(f.list)); best += see.perfect; if (set.size !== f.n || see.loose.length || see.holes.length || see.perfect !== f.perfect) bad++; await breathe(); }
  const twice = info.flakes.length - names.size;
  await say(bad || twice ? `Of ${info.flakes.length} example snowflakes ${bad} are wrong, and ${twice} appear twice.`
    : `${info.flakes.length} example snowflakes, ${best} of them perfect: each has the right size, is in one piece and has no hole, and no two are the same.`, !bad && !twice);
  await say(`Not repeated here: the counts from ${6 * N - 5} to ${6 * info.top + 1} tiles, and so the big number above. Two different programs on a larger computer agree on every digit of them.`);
};
}
