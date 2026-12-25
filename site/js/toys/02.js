// Two turtle doves: one hat, n couples, one present each.
// People are numbered 0, 1, 2, ... A draw is a list s: person a gives to person s[a]. mate[a] is a's partner, or -1 for somebody who came alone.
{
/* ---------- the data: only these lines know how data.json is laid out ---------- */
const read = data => { const h = data.headline_numbers; return {
  fair: new Map(data.couples.map(r => [+r.n, [BigInt(r.legal), BigInt(r.legal_mirror_rule)]])),        // number of couples -> fair draws with 2 rules, with 3 rules
  mixed: data.mixed.rows.map(([n, s, two, three]) => [n, s, BigInt(two), BigInt(three)]),               // n couples and s people who come alone -> the same two numbers
  huge: [Math.exp(2), h.limit.one_in, h.limit_mirror_rule.one_in],                                      // ever bigger parties: one fair draw in ... (e x e for rule 1 is old: OEIS A000316)
  worst: h.unluckiest_party.couples }; };

/* ---------- the hat ---------- */
// a whole number below k, each one equally likely, from the phone's own source of chance
const pool = new Uint32Array(512); let left = 0;
const pick = k => { for (;;) { if (!left) { crypto.getRandomValues(pool); left = pool.length; } const r = pool[--left]; if (r < 4294967296 - 4294967296 % k) return r % k; } };
const shuffle = N => { const s = Array.from({ length: N }, (_, i) => i); for (let i = N - 1; i > 0; i--) { const j = pick(i + 1), t = s[i]; s[i] = s[j]; s[j] = t; } return s; };
// everything that is wrong with a draw, as [rule, person, other person]; an empty list means: fair
const faults = (s, mate, rules) => {
  const out = [];
  for (let a = 0; a < s.length; a++) {
    const b = s[a], m = mate[a];
    if (b === a || b === m) out.push([1, a, b]);                                                                   // drew themselves or their partner
    else if (rules > 1 && a < b && s[b] === a) out.push([2, a, b]);                                                // two people drew each other
    if (rules > 2 && a < m && b !== a && b !== m && mate[b] >= 0 && s[m] === mate[b]) out.push([3, a, m]);         // a couple gives both presents to one couple
  }
  return out;
};
const couples = n => Array.from({ length: 2 * n }, (_, a) => a ^ 1);
const fact = n => { let f = 1n; for (let i = 2n; i <= n; i++) f *= i; return f; };
// With rule 1 alone this is an old puzzle about two packs of cards (OEIS A000316): add and take away the draws with 0, 1, 2, ... wrong names.
const oneRule = n => { let r = [1n]; for (let k = 0; k < n; k++) r = [...r, 0n, 0n].map((v, i) => v + 4n * (r[i - 1] ?? 0n) + 2n * (r[i - 2] ?? 0n)); return r.reduce((t, v, k) => t + (k % 2 ? -v : v) * fact(2 * n - k), 0n); };

/* ---------- stitched pictures and names ---------- */
const NAMES = 'Ada Ben Cleo Dan Eve Finn Gus Hal Ivy Jo Kit Lou Max Nell Otto Pip Quin Rosa Sam Tess'.split(' ');
const DOVE = ['......WWW.', '......WKWO', 'W....WWWW.', 'WWWWWWWWW.', '.WIIIIWWW.', '..WIIWWW..', '...WWWW...', '....O.O...'];
const HAT = ['......WW...', '.....RWW...', '....RRR....', '...RRRRR...', '..RRRRRRR..', '.RRRRRRRRR.', 'WWWWWWWWWWW', 'WWWWWWWWWWW'];
const HEART = ['RR.RR', 'RRRRR', '.RRR.', '..R..'], GIFT = ['.Y.Y.', 'RRYRR', 'YYYYY', 'RRYRR', 'RRYRR'];
const flip = rows => rows.map(r => [...r].reverse().join('')), clamp = (v, a, b) => Math.max(a, Math.min(b, v)), ease = t => t * t * (3 - 2 * t);
const FONT = '"Schibsted Grotesk", system-ui, sans-serif';

/* ---------- where everybody sits: 2n seats round an oval, partners side by side ---------- */
const layout = (w, H, n) => {
  const N = 2 * n, cap = Math.min(w / 82, H / 62), cx = w / 2, cy = H / 2, bend = n > 6 ? .8 : 1; let u = cap, f, bw, bh, path, L;          // u = one stitch, f = letter size, bw x bh = dove with name
  for (let round = 0; round < 6; round++) {                                                                                // the way round is measured in doves: one step is a dove's width or its height with the name
    f = clamp(u * 3.1, 12, 16); bw = 10 * u; bh = 8 * u + f * 1.15; path = []; L = 0;
    const out = v => Math.sign(v) * Math.abs(v) ** bend;                                                                   // big parties sit on a squarer oval, there is more room in the corners
    for (let i = 0; i <= 720; i++) { const t = i * Math.PI / 360 - Math.PI / 2, x = (w / 2 - bw / 2 - 12) * out(Math.cos(t)), y = (H / 2 - bh / 2 - 8) * out(Math.sin(t)); if (i) L += Math.max(Math.abs(x - path[i - 1][0]) / Math.max(11 * u, 2.5 * f), Math.abs(y - path[i - 1][1]) / (bh + 2)); path.push([x, y, L]); }
    if (round < 5) u = Math.min(cap, u * L / N / 1.1);
  }
  const near = Math.min(1.2, L / N * .94) / 2 / L, seats = Array.from({ length: N }, (_, a) => { const d = (((a >> 1) / n + (a & 1 ? near : -near) + 1) % 1) * L, [x, y] = path.find(p => p[2] >= d); return { x: cx + x, y: cy + y }; });
  seats.forEach((q, a) => {                                                                                            // look at your partner, or at the hat; arrows leave and land on the hat side
    const m = seats[a ^ 1], beside = Math.abs(m.x - q.x) > 6 * u, r = Math.hypot(cx - q.x, cy - q.y); q.left = (beside ? m.x : cx) < q.x; q.beside = beside;
    q.ex = (cx - q.x) / r; q.ey = (cy - q.y) / r; const t = Math.min((bw / 2 + 3) / Math.abs(q.ex), (bh / 2 + 3) / Math.abs(q.ey)); q.px = q.x + q.ex * t; q.py = q.y + q.ey * t;
  });
  const touches = (q, x, y) => (Math.abs(x - q.x) < 5.8 * u && Math.abs(y - q.y + f * .58) < 4.8 * u) || (Math.abs(x - q.x) < f * 1.2 + 1.7 * u && Math.abs(y - q.y - 4 * u) < f * .5 + u);
  const hearts = Array.from({ length: n }, (_, k) => {                                                                // as close to the middle of the couple as it can sit without touching a bird or a name
    const p = seats[2 * k], q = seats[2 * k + 1], x = (p.x + q.x) / 2, y = (p.y + q.y) / 2 - f * .5; let best = [x, y], least = 1e9;
    for (let i = -11; i <= 11; i++) for (let j = -11; j <= 11; j++) { const X = x + i * u, Y = y + j * u, inside = i * (x - cx) + j * (y - cy) < -1, d = Math.hypot(i, j) + (inside ? 5 : 0);
      if (d < least && X > 1.6 * u && X < w - 1.6 * u && Y > 1.3 * u && Y < H - 1.3 * u - 6 && !seats.some(s => touches(s, X, Y))) { least = d; best = [X, Y]; } }
    return best;
  });
  return { w, H, n, u, f, bw, bh, cx, cy, seats, hearts };
};
// Every dove has one thread going out and one coming in, a little apart: the one that bends more to the right starts on the right. 1 = the thread going out does.
const sides = (lay, s) => s.map((to, a) => { const q = lay.seats[a], bend = o => (o.x - q.x) * -q.ey + (o.y - q.y) * q.ex; return bend(lay.seats[to]) >= bend(lay.seats[s.indexOf(a)]) ? 1 : -1; });
// a running stitch from giver a to receiver b that swings round the hat: short threads, the last two are the arrow head
const sew = (lay, a, b, side) => {
  const { seats, cx, cy, u, H } = lay, P = seats[a], Q = seats[b], gap = Math.max(3, u * .9), big = Math.max(1, u / 3.6);
  const i = a === b ? 7 * big : side[a] * gap, j = a === b ? -i : -side[b] * gap, p0 = [P.px - P.ey * i, P.py + P.ex * i], p3 = [Q.px - Q.ey * j, Q.py + Q.ex * j], c = a === b ? 44 * big : b === (a ^ 1) ? 40 * big : clamp(Math.hypot(P.x - Q.x, P.y - Q.y) * .42, 16, 200);
  const c1 = [p0[0] + P.ex * c, p0[1] + P.ey * c], c2 = [p3[0] + Q.ex * c, p3[1] + Q.ey * c];
  if (a === b) { const v = 30 * big; c1[0] -= P.ey * v; c1[1] += P.ex * v; c2[0] += P.ey * v; c2[1] -= P.ex * v; }
  else { const dx = p3[0] - p0[0], dy = p3[1] - p0[1], l = Math.hypot(dx, dy) || 1, ox = -dy / l, oy = dx / l, [mx, my] = [cx, cy].map((o, k) => (p0[k] + 3 * c1[k] + 3 * c2[k] + p3[k]) / 8 - o), d = mx * ox + my * oy, r = H * .13;
    const push = ((Math.hypot(mx, my) < r * 1.4 && Math.abs(d) < r ? (d > -4 ? r : -r) - d : 0) + 7) / .75; for (const q of [c1, c2]) { q[0] += ox * push; q[1] += oy * push; } }
  const pts = Array.from({ length: 61 }, (_, k) => { const t = k / 60, v = 1 - t; return [0, 1].map(x => v * v * v * p0[x] + 3 * v * v * t * c1[x] + 3 * v * t * t * c2[x] + t * t * t * p3[x]); }), len = [0];
  for (let k = 1; k < 61; k++) len.push(len[k - 1] + Math.hypot(pts[k][0] - pts[k - 1][0], pts[k][1] - pts[k - 1][1]));
  const walk = d => { let k = 1; while (k < 60 && len[k] < d) k++; const f = clamp((d - len[k - 1]) / (len[k] - len[k - 1] || 1), 0, 1); return [0, 1].map(x => pts[k - 1][x] + (pts[k][x] - pts[k - 1][x]) * f); };
  const all = len[60], m = Math.max(2, Math.round(all / Math.max(9, u * 2.3))), step = all / m, threads = Array.from({ length: m }, (_, k) => [walk((k + (k ? .36 : 0)) * step), walk((k + 1) * step)]);
  const back = walk(all - 7), turn = Math.atan2(p3[1] - back[1], p3[0] - back[0]), z = Math.max(7, u * 2); for (const q of [2.55, -2.55]) threads.push([p3, [p3[0] + z * Math.cos(turn + q), p3[1] + z * Math.sin(turn + q)]]);
  return { threads, all, at: f => walk(all * f) };
};

let party = null; const names = [...NAMES];   // a real draw and its names live here, in the memory of this page and nowhere else

Toys['02'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, choice, canvas, loop, fmt, reduced } = kit, facts = read(data), now = () => performance.now(), b = t => el('b', {}, t);
  const birds = [{}, { W: C.pink, I: C.orange }].map(c => [Stitch.sprite(DOVE, 12, c), Stitch.sprite(flip(DOVE), 12, c)]), heart = Stitch.sprite(HEART, 10, { R: C.red }), santa = Stitch.sprite(HAT, 12, { R: C.red }), gift = Stitch.sprite(GIFT, 8, { R: C.red });
  let n = 5, rules = 2, s = null, bad = null, chosen = -1, born = -1e9, shaking = false, label = '', hop = null, lay = null, arrows = [], wrong = [], crosses = [], needle = 50, gold = 20, stop = null, until = 0;
  const say = el('p', { class: 'say', 'aria-live': 'polite', style: 'text-wrap:pretty;min-height:clamp(1.45em,calc((560px - 100vw)*99),2.9em)' }), tell = (...t) => say.replaceChildren(...t);

  /* ---------- counting ---------- */
  const tally = {}; let behind = [0, 0];                                                                             // behind: tries already made but not yet shown in the story
  const seen = () => { const [h, f] = tally[n + '/' + rules] || [0, 0]; return [h - behind[0], f - behind[1]]; }, add = (h, f) => { const v = tally[n + '/' + rules] ||= [0, 0]; v[0] += h; v[1] += f; };
  const count = () => rules === 1 ? oneRule(n) : facts.fair.get(n)[rules - 2], odds = () => { const c = count(); return c ? Number(fact(2 * n) * 100000n / c) / 100000 : Infinity; };

  /* ---------- the picture ---------- */
  const write = (g, t, x, y, size, colour, align = 'center', edge = false) => { g.font = `700 ${size}px ${FONT}`; g.textAlign = align; if (edge) { g.strokeStyle = C.felt; g.lineWidth = 5; g.strokeText(t, x, y); } g.fillStyle = colour; g.fillText(t, x, y); };
  const thread = (g, arrow, part, colour, width) => { const m = Math.round(arrow.threads.length * part); if (!m) return; g.beginPath(); for (const [p, q] of arrow.threads.slice(0, m)) { g.moveTo(p[0], p[1]); g.lineTo(q[0], q[1]); } g.lineWidth = width; g.strokeStyle = colour; g.stroke(); };
  const place = () => { if (!ring.w) return; const H = ring.h - 66; if (lay?.w !== ring.w || lay.H !== H || lay.n !== n) lay = layout(ring.w, H, n); const side = s && sides(lay, s); arrows = s ? s.map((to, a) => sew(lay, a, to, side)) : [];
    wrong = bad ? (bad[0] === 1 ? [bad[1]] : [bad[1], bad[2]]) : []; crosses = []; const { u, cx, cy } = lay, z = Math.min(u, 5), v = Math.max(5, u * 1.3), mid = bad?.[0] > 1 ? .36 : .5;
    for (const a of wrong) {                                                                                         // cross out the wrong arrows near the middle, but clear of the hat, its number and each other
      const spots = Array.from({ length: 41 }, (_, i) => arrows[a].at(mid + (i % 2 ? -1 : 1) * Math.ceil(i / 2) * .02));
      const room = ([x, y]) => Math.min(Math.max(Math.abs(x - cx) - 6 * z - v, cy - 5 * z - v - y, y - cy - 4 * z - 19 - v), ...crosses.map(c => Math.hypot(c[0] - x, c[1] - y) - 3 * v));
      crosses.push(spots.find(p => room(p) > 0) || spots.sort((p, q) => room(q) - room(p))[0]);
    } };
  const ring = canvas(w => Math.min(w * .95, 480), (g, w, h) => {
    if (lay?.w !== w || lay.H !== h - 66 || lay.n !== n) place();
    const { H, u, f, bw, bh, cx, cy, seats, hearts } = lay, t = (now() - born) / 1000, beat = hop ? clamp((now() - hop.t) / 520, 0, 1) : 1; g.imageSmoothingQuality = 'high'; g.lineCap = g.lineJoin = 'round';
    g.strokeStyle = C.light; g.lineWidth = 7 * u; g.beginPath(); for (let a = 0; a < 2 * n; a += 2) { g.moveTo(seats[a].x, seats[a].y); g.lineTo(seats[a + 1].x, seats[a + 1].y); } g.stroke();
    hearts.forEach(([x, y], k) => { const z = u * (hop?.k === k || (s && !bad && !reduced && t > .5 && t < 1.6) ? 1 + .5 * Math.sin(Math.PI * (hop?.k === k ? beat : clamp((t - .5) / 1.1, 0, 1))) : 1); g.drawImage(heart, x - z * 1.5, y - z * 1.2, z * 3, z * 2.4); });
    const hot = a => wrong.includes(a) || (chosen >= 0 && (a === chosen || s[a] === chosen)), quiet = chosen >= 0 || bad;
    for (const top of [false, true]) arrows.forEach((r, a) => {
      if (hot(a) !== top) return; const p = bad || reduced ? 1 : ease(clamp((t - a * .06) / .6, 0, 1)); g.globalAlpha = quiet && !top ? .2 : 1;
      if (top) thread(g, r, p, C.deep, Math.max(8, u * 1.8)); thread(g, r, p, bad && top ? C.red : top ? C.gold : a & 1 ? C.pink : C.white, top ? Math.max(4, u * .95) : Math.max(1.8, u * .55)); g.globalAlpha = 1;
      const fly = a === chosen && !reduced ? ease(clamp((now() - hop.t) / 800, 0, 1)) : p; if (!bad && fly > 0 && fly < 1) { const [x, y] = r.at(fly), z = u * 3.6; g.drawImage(gift, x - z / 2, y - z / 2, z, z); }
    });
    const z = Math.min(u, 5); g.save(); g.translate(cx, cy + 4 * z); g.rotate(shaking && !reduced ? Math.sin(now() / 60) * .2 : 0); g.drawImage(santa, -5.5 * z, -8 * z, 11 * z, 8 * z); g.restore(); if (label) write(g, label, cx, cy + 4 * z + 15, 13, C.white, 'center', true);
    const v = Math.max(5, u * 1.3); for (const [x, y] of crosses) { g.beginPath(); g.moveTo(x - v, y - v); g.lineTo(x + v, y + v); g.moveTo(x + v, y - v); g.lineTo(x - v, y + v); g.strokeStyle = C.deep; g.lineWidth = v * 1.3; g.stroke(); g.strokeStyle = C.white; g.lineWidth = v * .6; g.stroke(); }
    seats.forEach((q, a) => {
      const from = s ? s.indexOf(a) : -1, land = reduced || bad || !s ? 0 : clamp((t - from * .06 - .55) / .34, 0, 1);
      const up = u * (2.4 * Math.sin(land * Math.PI) + (hop?.k === a >> 1 ? 1.5 * Math.abs(Math.sin(beat * 2 * Math.PI)) : 0) + (shaking && !reduced ? .7 * Math.abs(Math.sin(now() / 170 + a * 2.4)) : 0));
      g.drawImage(birds[a & 1][+q.left], q.x - 5 * u, q.y - bh / 2 - up, 10 * u, 8 * u); write(g, NAMES[a], q.x, q.y - bh / 2 + 8 * u + f * .95, f, a === chosen ? C.gold : C.white, 'center', true);
    });
    // the measuring tape: the red pin is what we have seen, the gold mark is what the counting says
    const X = v => 12 + (w - 24) * clamp(Math.log(v / 3) / Math.log(50 / 3), 0, 1), y = H + 24, [hats, fair] = seen(), want = odds(), far = facts.huge[rules - 1];
    write(g, hats ? `${fmt(fair)} of ${fmt(hats)} ${hats > 1 ? 'tries' : 'try'} fair${fair ? ': 1 in ' + (hats / fair).toFixed(fair > 9 ? 1 : 0) : ''}` : 'How often is a draw fair?', 0, H + 9, 14, C.white, 'left');
    g.fillStyle = C.white; g.fillRect(0, y, w, 19); g.strokeStyle = C.ink; g.lineWidth = 1; g.beginPath(); for (let v = 3; v <= 50; v++) { const x = Math.round(X(v)) + .5; g.moveTo(x, y); g.lineTo(x, y + (v % 5 ? 3 : 5)); } g.stroke();
    for (const v of [5, 10, 20, 30, 40]) write(g, v === 5 ? '1 in 5' : v, X(v), y + 16, 12, C.ink);
    g.font = `700 13px ${FONT}`; const marks = [[X(far), C.pink, 'huge party 1 in ' + far.toFixed(1)], [X(gold), C.gold, 'this party ' + (want < 1e9 ? '1 in ' + want.toFixed(1) : 'never')]].map(m => [...m, g.measureText(m[2]).width]); if (want < far - .3) marks.reverse();
    const from = Math.min(w - marks[1][3], Math.max(marks[1][0] - 5, marks[0][3] + 10)); marks.forEach(([x, colour, words, wide], i) => { g.fillStyle = colour; g.beginPath(); g.moveTo(x, y + 17); g.lineTo(x + 5, y + 26); g.lineTo(x - 5, y + 26); g.fill(); write(g, words, i ? from : Math.max(0, Math.min(x + 5, from - 10) - wide), y + 39, 13, colour, 'left'); });
    if (hats) { const x = X(needle); g.strokeStyle = g.fillStyle = C.red; g.lineWidth = 2.5; g.beginPath(); g.moveTo(x, y + 19); g.lineTo(x, y - 5); g.stroke(); g.beginPath(); g.arc(x, y - 7, 5.5, 0, 7); g.fill(); }
  }, 'Stitched doves in a ring, two for each couple, around a red hat. A stitched arrow runs from every giver to the dove that gets the present. Below, a measuring tape shows how often a draw is fair. The left and right arrow keys go from dove to dove.');
  const wake = ms => { until = Math.max(until, now() + ms); stop ||= loop(() => { const [h, f] = seen(); needle += ((f ? h / f : 50) - needle) * .25; gold += (Math.min(60, odds()) - gold) * .2; if (ring.w) ring.redraw(); if (now() > until) { stop(); stop = null; } }); };
  const show = (hat, fault = null) => { s = hat; bad = fault; chosen = -1; born = now(); place(); wake(s && !fault ? s.length * 60 + 1200 : 400); };

  /* ---------- playing ---------- */
  let turn = 0, draws = 0, telling = false, skip = false, hurry = null, more = 0;                                              // every new action takes a new turn, and older ones stop by themselves
  const pause = ms => skip ? null : new Promise(r => { const t = setTimeout(r, ms); hurry = () => { clearTimeout(t); r(); }; }), frame = () => new Promise(requestAnimationFrame);
  const calm = () => { turn++; telling = false; more = 0; behind = [0, 0]; shaking = false; drawIt.textContent = 'Draw'; hurry?.(); };
  const unluckiest = () => rules > 1 ? facts.worst : 3;                                                               // with rule 1 alone it is three couples, an old result (OEIS A000316)
  const record = () => rules > 2 ? 'No number from 3 up has worse luck.' : 'No number of couples has worse luck.';    // with three rules two couples are worse off still: nothing works at all
  const never = () => tell(b('No draw can be fair.'), ' Each couple has to give both presents to the other one.');
  const why = (hat, [rule, a, c]) => rule === 1 ? (a === c ? `${NAMES[a]} drew the name ${NAMES[a]}.` : `${NAMES[a]} drew ${NAMES[c]}, and they are a couple.`) : rule === 2 ? `${NAMES[a]} and ${NAMES[c]} drew each other.` : `both presents from ${NAMES[a]} and ${NAMES[c]} go to ${NAMES[hat[a]]} and ${NAMES[hat[c]]}.`;
  const draw = async () => {
    if (telling) { skip = true; hurry?.(); return; }
    calm(); const me = turn, first = [], most = draws++ ? 2 : 3, possible = count() > 0n; let hat, wrong, k = 0; telling = shaking = true; skip = false; drawIt.textContent = 'Skip';
    do { hat = shuffle(2 * n); wrong = faults(hat, couples(n), rules); k++; if (wrong.length && first.length < most) first.push([hat, wrong[pick(wrong.length)]]); } while (wrong.length && (possible || k < 3));
    add(k, possible ? 1 : 0); behind = [k, possible ? 1 : 0];
    for (const [i, [h, fault]] of first.entries()) { if (skip) break; behind[0]--; label = 'try ' + (i + 1); show(h, fault); tell(`Try ${i + 1}: `, why(h, fault)); wake(1700); await pause(most > 2 ? 1500 : 1100); if (me !== turn) return; }
    if (!possible) { calm(); label = ''; show(null); return never(); }
    show(null); for (let i = first.length + 1; i < k && !skip; i++) { behind[0]--; label = 'try ' + i; wake(300); await pause(Math.min(70, 900 / k)); if (me !== turn) return; }
    calm(); label = 'try ' + fmt(k); show(hat); tell(b(k === 1 ? 'Fair at the very first try!' : `Try ${fmt(k)} is fair.`), k === 1 ? ` Only 1 in ${Math.round(odds())} is that lucky.` : ' Tap a dove to follow its gifts.');
  };
  const many = async () => {
    if (more) { more += 10000; return; }
    calm(); const me = turn, mate = couples(n); let last = null; more = 10000; shaking = true; show(null); tell('The red pin shows what the tries say, the gold mark what counting says.');
    while (more > 0) { const k = reduced ? more : Math.min(more, Math.max(80, more / 40 | 0)); let fair = 0; for (let i = 0; i < k; i++) { const h = shuffle(2 * n); if (!faults(h, mate, rules).length) { fair++; last = h; } }
      add(k, fair); more -= k; label = fmt(seen()[0]); wake(200); await frame(); if (me !== turn) return; }
    calm(); label = ''; show(last); if (!last) return never(); const [h, f] = seen(), off = Math.abs(h / f / odds() - 1);
    tell(b(off < .01 ? 'Right on the mark. ' : off < .03 ? 'Very close. ' : 'Not far off. '), n === unluckiest() ? record() : 'Which number of couples has the worst luck?');
  };
  const fresh = (hello, before) => {                                                                                   // before: how many tries the party took that was here until now
    calm(); label = ''; let h = null; if (count()) do h = shuffle(2 * n); while (faults(h, couples(n), rules).length); show(h);
    if (hello) tell('Five couples drew names for presents. This draw was fair. Will the next one be?'); else if (!h) never(); else tell(`Of ${fmt(fact(2 * n))} possible draws `, b(fmt(count())), ' are fair. ', n === unluckiest() ? b(record()) : !before || n > 8 ? '' : odds() > before ? 'Worse luck.' : 'Better luck.');
  };
  const choose = a => { chosen = a; born = -1e9; if (a >= 0) { hop = { k: a >> 1, t: now() }; wake(900); tell(b(NAMES[a]), ' gives to ', b(NAMES[s[a]]), ` and gets a present from ${NAMES[s.indexOf(a)]}.`); } else tell('Tap a dove to follow its gifts.'); ring.redraw(); };
  ring.el.addEventListener('click', e => {
    const [x, y] = ring.at(e), { seats, cx, cy, u, H } = lay; if (y > H) return; if (telling || Math.hypot(x - cx, y - cy) < u * 6) return draw(); if (!s) return;
    const d = seats.map(q => Math.hypot(q.x - x, q.y - y)), a = d.indexOf(Math.min(...d)); choose(d[a] < 9 * u && a !== chosen ? a : -1);
  });
  ring.el.tabIndex = 0; ring.el.addEventListener('keydown', e => { const d = { ArrowRight: 1, ArrowLeft: -1 }[e.key]; if (!d || !s || telling || more) return; e.preventDefault(); choose((chosen + d + 2 * n + (chosen < 0 && d < 0)) % (2 * n)); });
  let visible = true; const eye = new IntersectionObserver(e => { visible = e[0].isIntersecting; }); eye.observe(ring.el);
  const idle = setInterval(() => { if (!visible || document.hidden || shaking || chosen >= 0 || bad || reduced || !ring.w) return; hop = { k: Math.random() * n | 0, t: now() }; wake(600); }, 2600);

  /* ---------- for real: names in, phone round ---------- */
  const form = el('div', { style: 'display:grid;gap:8px' }), desk = el('div', { style: 'display:grid;gap:10px;grid-template-columns:repeat(2,minmax(0,1fr))' });
  const icon = (sprite, w) => { const c = el('canvas', { width: sprite.width, height: sprite.height, 'aria-hidden': 'true', style: `width:${w}px;flex:none` }); c.getContext('2d').drawImage(sprite, 0, 0); return c; };
  const field = a => { const i = el('input', { type: 'text', maxlength: 20, value: names[a], autocomplete: 'off', autocapitalize: 'words', spellcheck: 'false', enterkeyhint: 'next', 'aria-label': `Couple ${(a >> 1) + 1}, ${a & 1 ? 'second' : 'first'} name`, oninput: () => { names[a] = i.value; }, onfocus: () => i.select(),
    onkeydown: e => { if (e.key !== 'Enter') return; const all = [...form.querySelectorAll('input')], next = all[all.indexOf(i) + 1]; next ? next.focus() : i.blur(); } }); return i; };
  const drawForm = () => form.replaceChildren(...Array.from({ length: n }, (_, k) => el('div', { style: 'display:grid;grid-template-columns:1fr 22px 1fr;gap:8px;align-items:center' }, field(2 * k), icon(heart, 22), field(2 * k + 1))));
  const intoHat = () => {
    const lines = Array.from({ length: n }, (_, k) => [names[2 * k], names[2 * k + 1]].map(t => t.trim()).filter(Boolean)), pairs = lines.filter(l => l.length === 2).flat();      // couples first, so that partners share a row when the phone goes round
    const people = [...pairs, ...lines.filter(l => l.length === 1).flat()], mate = people.map((_, a) => a < pairs.length ? a ^ 1 : -1);
    const twice = people.find((t, i) => people.some((o, j) => j > i && o.toLowerCase() === t.toLowerCase())); if (twice) return tell(`There are two called ${twice}. Add a letter, so that everyone knows who is meant.`);
    if (people.length < 3) return tell('At least three people, please, or there is nothing to guess.');
    // shuffle until fair, as in the game; even the unluckiest party finds 1 fair draw in 34, so 5,000 misses in a row mean that there is none
    const find = r => { for (let k = 1; k <= 5000; k++) { const hat = shuffle(people.length); if (!faults(hat, mate, r).length) return { hat, k }; } }, luck = find(rules), fewer = luck ? 0 : [2, 1].find(r => r < rules && find(r));
    if (!luck) return tell(b('No draw can be fair'), ` for this party with ${rules} rule${rules > 1 ? 's' : ''}. Add somebody${fewer ? ` or choose ${fewer} rule${fewer > 1 ? 's' : ''}` : ''}.`);
    party = { people, mate, ...luck, looks: people.map(() => 0) }; go('mix');
  };
  const dove = (a, w) => { const right = +(party.mate[a] === a - 1); return icon(birds[right][right], w); };
  const move = (e, frames, duration, iterations) => { if (!reduced) e.animate?.(frames.map(transform => ({ transform })), { duration, iterations, easing: 'ease-in-out' }); return e; };
  const drawDesk = () => {
    const { people, looks, k } = party, done = looks.every(Boolean);
    desk.replaceChildren(...people.map((t, a) => el('button', { type: 'button', class: 'alt', style: 'display:flex;gap:8px;align-items:center;text-align:left;min-height:62px;padding:8px', onclick: () => go('ask', a) }, dove(a, 30),
      el('span', { style: 'overflow-wrap:anywhere' }, t, el('span', { style: `display:block;font-size:15px;font-weight:400;color:${looks[a] ? C.gold : C.dim}` }, !looks[a] ? 'not yet' : looks[a] === 1 ? 'has looked' : `looked ${looks[a]} times`)))));
    tell(...(done ? [b('Everyone has looked.'), ' Happy wrapping!'] : looks.some(Boolean) ? ['Pass the phone on. The next one taps their own name.'] : [b(`Try ${k} was fair.`), ' Pass the phone around. Everyone taps their own name, alone.']));
  };
  const card = el('div', { style: 'display:grid;gap:12px;justify-items:center;text-align:center;padding:26px 14px;background:' + C.deep });
  const bar = el('div', { class: 'btns' }), small = el('p', { class: 'dim' }), slim = x => { x.style.paddingInline = '12px'; return x; };
  const drawIt = slim(button('Draw', draw, 'gold')); drawIt.style.minWidth = '66px';
  const size = stepper('Couples', [2, 3, 4, 5, 6, 7, 8, 9, 10], 3, v => { const before = odds(); n = v; mode === 'play' ? fresh(false, before) : (calm(), drawForm()); });
  const LAW = ['Nobody draws themselves or their partner.', 'No two people draw each other.', 'No couple gives both gifts to one couple.'], law = el('p', { class: 'dim' });
  const drawLaw = () => law.replaceChildren(...LAW.map((t, i) => el('span', { style: `display:block;color:${i < rules ? C.white : C.dim}` }, `${i + 1}. ${t}`)));
  const ruleBtns = choice(['1 rule', '2 rules', '3 rules'], 1, i => { rules = i + 1; drawLaw(); if (mode === 'play') fresh(); else calm(); }); ruleBtns.querySelectorAll('button').forEach(slim); ruleBtns.prepend(el('span', {}, 'Fair with'));
  let mode = 'play', sure = false;
  const go = (to, a) => {
    calm(); mode = to; sure = false; ring.el.hidden = to !== 'play'; form.hidden = to !== 'names'; desk.hidden = to !== 'pass'; card.hidden = !['mix', 'ask', 'tell'].includes(to); size.hidden = ruleBtns.hidden = law.hidden = to !== 'play' && to !== 'names'; small.hidden = to !== 'names' && to !== 'pass';
    const back = () => button('Back to the doves', () => { go('play'); fresh(); }, 'alt'); small.textContent = to === 'names' ? 'Leave one side empty for somebody who comes alone. The names never leave this device.' : 'Nothing is stored or sent. If this page is closed or reloaded, the draw is gone.';
    if (to === 'play') bar.replaceChildren(drawIt, slim(button('10,000 tries', many)), slim(button(party ? 'Your party' : 'Use it for real', () => go(party ? 'pass' : 'names'), 'alt')));
    if (to === 'names') { drawForm(); tell('Who is coming? Couples share a line.'); bar.replaceChildren(button('Into the hat', intoHat, 'gold'), back()); }
    if (to === 'mix') { const me = turn; tell('Names in, shake, look, and again until the draw is fair.'); card.replaceChildren(move(icon(santa, 150), ['rotate(0)', 'rotate(-14deg)', 'rotate(14deg)', 'rotate(0)'], 260, 5)); bar.replaceChildren(); setTimeout(() => { if (me === turn) go('pass'); }, reduced ? 300 : 1300); }
    if (to === 'pass') { drawDesk(); const again = button('Start again', () => { if (!sure && party.looks.some(Boolean)) { sure = true; again.textContent = 'Yes, start again'; tell('Somebody has looked already. With a new draw everyone has to look again. Sure?'); return; } party = null; go('names'); }, 'alt'); bar.replaceChildren(again, back()); }
    if (to === 'ask') { const t = party.people[a]; tell(party.looks[a] ? `${t} has looked before. Is this really ${t}?` : `Only ${t} should see the screen now.`); const me = button(`I am ${t}. Show me`, () => go('tell', a), 'gold'); me.style.textWrap = 'balance'; card.replaceChildren(dove(a, 130), me); bar.replaceChildren(button('That is not me', () => go('pass'), 'alt')); me.focus({ preventScroll: true }); }
    if (to === 'tell') { party.looks[a]++; const r = party.hat[a], m = party.mate[r]; tell(`${party.people[a]}, keep it a secret.`); card.replaceChildren(move(dove(r, 130), ['translateY(0)', 'translateY(-16px)', 'translateY(0)'], 380, 2), el('p', {}, 'You give a present to'), el('p', { style: `font-weight:800;font-size:34px;line-height:1.1;color:${C.gold};overflow-wrap:anywhere` }, party.people[r]), el('p', {}, m >= 0 ? `who comes with ${party.people[m]}` : 'who comes alone'), button('Hide it', () => go('pass'), 'gold')); bar.replaceChildren(); }
  };
  const cover = () => { if (document.hidden && (mode === 'tell' || mode === 'ask')) go('pass'); }; document.addEventListener('visibilitychange', cover);
  root.append(say, ring.el, form, desk, card, bar, size, ruleBtns, law, small);
  drawLaw(); go('play'); fresh(true); document.fonts?.ready.then(() => ring.redraw());
  return () => { calm(); stop?.(); stop = null; clearInterval(idle); eye.disconnect(); ring.stop(); document.removeEventListener('visibilitychange', cover); };
};

/* ---------- the check ---------- */
// Go through every possible draw of one party, judged by the same lines of code that judge the draws in the game: [all, fair with two rules, fair with three rules].
const tryAll = async (mate, breathe) => {
  const N = mate.length, s = mate.map((_, a) => a), swap = (i, j) => { const t = s[i]; s[i] = s[j]; s[j] = t; }; let all = 0, two = 0, three = 0;
  const go = k => { if (k === N) { all++; const f = faults(s, mate, 3); if (!f.length) three++; if (f.every(x => x[0] === 3)) two++; return; } for (let i = k; i < N; i++) { swap(k, i); go(k + 1); swap(k, i); } };
  for (let i = 0; i < N; i++) { swap(0, i); for (let j = 1; j < N; j++) { swap(1, j); go(2); swap(1, j); await breathe(); } swap(0, i); }
  return [all, two, three];
};
// Another way to count, couple by couple. Every couple gives two presents and gets two. Go through all patterns of "which couple gives to which"; couples that have not
// been met yet are interchangeable, so one of them stands for all. Then count the ways to share out the jobs inside the couples without a swap.
const byCouples = async (n, breathe) => {
  const room = Array(n).fill(2), A = Array(n).fill(-1), B = Array(n).fill(-1), jobs = [], near = Array(n), next = Array(n), done = Array(n), F = [0, 1, 1]; while (F.length < 14) F.push(F.at(-1) + F.at(-2));
  let two = 0, three = 0, patterns = 0; const gives = (x, y) => A[x] === y || B[x] === y;
  const leaf = times => {
    let hats = 4 ** n * times, twice = false;                                                                        // in every couple: 2 ways to share out giving, 2 ways to share out getting
    for (let x = 0; x < n; x++) { const y = A[x], z = B[x]; near[x] = next[x] = -1; done[x] = false;
      if (y === z) { twice = true; hats /= gives(y, x) && !(A[y] === B[y] && y < x) ? 4 : 2; }                         // both presents to one couple: half as many ways; if something comes back, half of them hold a swap
      else { if (A[y] !== B[y] && gives(y, x)) near[x] = y; if (A[z] !== B[z] && gives(z, x)) near[x] < 0 ? near[x] = z : next[x] = z; } }
    // couples that give to each other form chains and rings; a swap happens when in two couples next to each other one person does both jobs, so those ways are left out (Fibonacci numbers)
    for (const ring of [false, true]) for (let x = 0; x < n; x++) if (!done[x] && near[x] >= 0 && (ring || next[x] < 0)) { let m = 0, at = x;
      while (at >= 0) { done[at] = true; m++; at = near[at] >= 0 && !done[near[at]] ? near[at] : next[at] >= 0 && !done[next[at]] ? next[at] : -1; } hats *= (ring ? F[m - 1] + F[m + 1] : F[m + 2]) / 2 ** m; }
    patterns++; two += hats; if (!twice) three += hats;
  };
  const go = (x, met, times, cut) => {
    if (x === cut) { jobs.push([room.slice(), A.slice(), B.slice(), met, times]); return; } if (x === n) return leaf(times); if (met === x) met++; const fresh = n - met;
    for (let y = 0; y <= Math.min(met, n - 1); y++) if (y !== x && room[y]) for (let z = y; z < Math.min(n, y === met ? met + 2 : met + 1); z++) { if (z === x || room[z] < (z === y ? 2 : 1)) continue;
      room[y]--; room[z]--; A[x] = y; B[x] = z; go(x + 1, Math.max(met, z + 1), times * (z < met ? 1 : y < met || y === z ? fresh : fresh * (fresh - 1) / 2), cut); room[y]++; room[z]++; }
  };
  go(0, 0, 1, 3); for (const [r, a, b, met, times] of jobs) { r.forEach((v, i) => { room[i] = v; A[i] = a[i]; B[i] = b[i]; }); go(3, met, times, -1); await breathe(); }
  return [two, three, patterns];
};
// The step-by-step rule: each number from the few before it and a helper list e. A term [i, k, c] means c * n(n-1)...(k factors) * list[n-i].
const STEPS = [[[[0, 1, -4], [1, 2, -4], [1, 1, 2], [2, 2, 8]], [[1, 2, 4], [1, 1, 2], [2, 2, 12], [3, 3, 16]], [[0, 0, 1], [1, 1, -2], [2, 2, -12], [3, 3, -16]]],
  [[[0, 1, -4], [1, 2, -4], [0, 0, 4], [1, 1, 8], [2, 2, -8], [3, 3, -24]], [[1, 2, 4], [1, 1, 2], [2, 2, 32], [3, 3, 64], [3, 4, -32], [4, 4, -48], [5, 5, -64], [5, 6, 64], [6, 6, 448], [7, 7, 384], [8, 8, -768]], [[0, 0, 1], [1, 1, -6], [2, 2, -12], [3, 3, 16], [5, 5, -96]]]];
const climb = ([forE, forA, mix], top) => { const e = [1n], a = [1n], add = (terms, list, n) => terms.reduce((t, [i, k, c]) => { if (i > n) return t; let v = BigInt(c) * list[n - i]; for (let j = 0; j < k; j++) v *= BigInt(n - j); return t + v; }, 0n);
  for (let n = 0; n < top; n++) { e.push(add(forE, e, n)); a.push(add(forA, a, n + 1) + add(mix, e, n + 1)); } return a; };

// The same rule for the chance itself, in plain decimals, as far as you like: p[n & 15] is the chance for n couples. (The helper list can stay out: after 60 couples its share is below 1 in 10^70.)
const onward = async (terms, p, from, to, breathe) => {
  const [I, K, C] = [0, 1, 2].map(j => terms.map(t => t[j])), f = [1], d = [1]; let up = true;
  for (let n = from + 1; n <= to; n++) {
    for (let k = 1; k < 9; k++) { f[k] = f[k - 1] * (n - k + 1); d[k] = d[k - 1] * (2 * n - 2 * k + 2) * (2 * n - 2 * k + 1); }
    let v = 0; for (let j = 0; j < I.length; j++) v += C[j] * f[K[j]] / d[I[j]] * p[n - I[j] & 15];
    if (v <= p[n - 1 & 15]) up = false; p[n & 15] = v; if (n % 20000 === 0) await breathe();
  }
  return [p[to & 15], up];                                                                                           // the chance at the end, and whether every extra couple helped
};
// One more guest who comes alone, two rules: how many fair draws for n couples and s single guests, for all parties up to a size. The new guest slips into an arrow or joins a ring of three.
const guests = (fair, people) => {
  const a = Array.from({ length: (people >> 1) + 1 }, (_, n) => [n ? fair.get(n)?.[0] ?? 0n : 1n]), at = (n, s) => a[n]?.[s] ?? 0n;
  for (let N = 0; N < people; N++) for (let n = 0; 2 * n <= N; n++) { const s = N - 2 * n, x = BigInt(n), y = BigInt(s);
    a[n][s + 1] = (x + y) * at(n, s) + y * (y - 1n) * at(n, s - 2) + 4n * x * y * at(n - 1, s) + 4n * x * (x - 1n) * at(n - 2, s + 2) + x * at(n - 1, s + 2); }
  return a;
};

Checks['02'] = async (data, say, kit) => {
  const { fmt, wait } = kit, { fair, mixed, huge, worst } = read(data), top = Math.max(...fair.keys()), all = Array.from({ length: top }, (_, i) => i + 1), chance = (n, k) => Number((fair.get(n)?.[k] ?? 0n) * 10n ** 20n / fact(2 * n)) / 1e20;
  let last = performance.now(); const breathe = async () => { if (performance.now() - last > 40) { await wait(0); last = performance.now(); } };
  // the seven numbers of each kind that were known before: OEIS A367537 and A367538, Jeremy F. Alm, 2023
  const OLD = [[0, 2, 48, 2652, 251328, 34213080, 6362490816], [0, 0, 32, 1200, 126720, 17862400, 3403153920]];
  const old = OLD.every((o, k) => o.every((v, i) => fair.get(i + 1)?.[k] === BigInt(v))), agree = ok => ok ? 'The list says the same.' : 'The list says something else.', row = (list, j) => list.map(f => fmt(f[j])).join(', ').replace(/, (?=[\d,]+$)/, ' and ');
  await say(`Behind this door is a list: the number of fair draws for 1 to ${top} couples, with two rules and with three. It ${old ? 'holds' : 'does not hold'} the ${OLD[0].length + OLD[1].length} numbers that were known before (OEIS A367537 and A367538).`, old);

  // every single draw for 2 to 5 couples
  const found = []; for (let n = 2; n <= 5; n++) found.push([n, ...await tryAll(couples(n), breathe)]);
  const same = found.every(([n, , a, b]) => fair.get(n)?.[0] === BigInt(a) && fair.get(n)[1] === BigInt(b));
  await say(`Tried every possible draw for 2, 3, 4 and 5 couples, ${fmt(found.reduce((t, f) => t + f[1], 0))} in all. Fair with two rules: ${row(found, 2)}. With three: ${row(found, 3)}. ${agree(same)}`, same);

  // the first numbers beyond the old lists, counted in another way
  for (const n of [6, 7, 8, 9]) { const [a, b, p] = await byCouples(n, breathe), ok = fair.get(n)?.[0] === BigInt(a) && fair.get(n)[1] === BigInt(b);
    if (n > 7 || !ok) await say(`${n > 7 ? `A new number, ${n} couples` : `${n} couples`}, counted a second way: first which couple gives to which (${fmt(p)} patterns), then who does it. Fair with two rules: ${fmt(a)}. With three: ${fmt(b)}. ${agree(ok)}`, ok); }

  // the step-by-step rule, exactly up to the end of the list and in decimals far beyond
  const again = STEPS.map(t => climb(t, top)), steps = all.every(n => [0, 1].every(k => fair.get(n)?.[k] === again[k][n])); await wait(0);
  await say(`Worked out all ${2 * top} numbers up to ${top} couples once more, step by step, each from the ones before. The longest has ${String(again[0][top]).length} digits. ${agree(steps)}`, steps);
  const far = 2000000, end = []; for (const k of [0, 1]) { const p = []; for (let n = top - 15; n <= top; n++) p[n & 15] = chance(n, k); end.push(await onward(STEPS[k][1], p, top, far, breathe)); }
  const luck = k => all.every(n => n === worst || !fair.get(n)?.[k] || chance(n, k) > chance(worst, k)) && all.every(n => n <= worst || chance(n, k) > chance(n - 1, k)) && end[k][1];
  await say(`The same steps go on in decimals, to ${fmt(far)} couples. Where a fair draw exists, no number of couples has worse luck than ${worst}: 1 try in ${(1 / chance(worst, 0)).toFixed(2)}, or 1 in ${(1 / chance(worst, 1)).toFixed(2)} with three rules. From there on every extra couple helped.`, luck(0) && luck(1));
  // By the rule, couple number n adds less than 3/12 (three rules: 8/20) divided by (2n-1)(2n-3) to the chance. All couples after the last one together add less than `rest`.
  const rest = [1.5 / 12, 4 / 20].map(c => c / (2 * far - 1)), high = k => 1 / end[k][0], low = k => 1 / (end[k][0] + rest[k]);
  await say(`At the end it is 1 try in ${high(0).toFixed(5)}, and all the couples still to come cannot push it below ${low(0).toFixed(5)}. The limit from the proof, ${Math.exp(2.5).toFixed(6)}, lies in between. With three rules the limit ${Math.exp(3).toFixed(6)} lies between ${high(1).toFixed(5)} and ${low(1).toFixed(5)}.`,
    [Math.exp(2.5), Math.exp(3)].every((x, k) => low(k) < x && x < high(k) && Math.abs(huge[k + 1] / x - 1) < 1e-9));

  // couples together with guests who come alone
  const size = 100, a = guests(fair, size), w = [2 * worst, fair.get(worst)]; let small = true, tried = 0, parties = 0, none = true;
  for (let N = 3; N <= 8; N++) for (let n = 0; 2 * n <= N; n++) { const s = N - 2 * n, [t, two, three] = await tryAll(Array.from({ length: N }, (_, i) => i < 2 * n ? i ^ 1 : -1), breathe), row = mixed.find(r => r[0] === n && r[1] === s); tried += t;
    if (BigInt(two) !== a[n][s] || (s && !(row?.[2] === BigInt(two) && row[3] === BigInt(three)))) small = false; }
  const table = mixed.every(([n, s, two]) => two === a[n][s]);
  a.forEach((line, n) => line.forEach((v, s) => { if (!n && !s) return; parties++; if (v && (n !== worst || s) && v * fact(w[0]) <= w[1][0] * fact(2 * n + s)) none = false; }));
  await say(`Couples and single guests: tried every possible draw for every mix of 3 to 8 people, ${fmt(tried)} in all, then counted the fair draws for all ${fmt(parties)} mixes of up to ${size} people by adding one guest at a time. The ${mixed.length} mixes stored behind this door ${small && table ? 'say the same' : 'say something else'}. Where a fair draw exists, no mix has worse luck than ${worst} couples.`, small && table && none);

  // is the hat in the game itself honest? every fair draw should turn up about equally often
  const mate = couples(3), box = new Map(), each = 500, kinds = found[1][2]; for (let i = 0; i < each * kinds; i++) { let h; do h = shuffle(6); while (faults(h, mate, 2).length); const k = h.join(); box.set(k, (box.get(k) || 0) + 1); if (i % 500 === 0) await breathe(); }
  const v = [...box.values()], odd = v.reduce((t, x) => t + (x - each) ** 2 / each, 0), honest = box.size === kinds && odd < kinds + 6 * Math.sqrt(2 * kinds);  // chi-square: about `kinds` when all is well
  await say(`The hat of this game made ${fmt(each * kinds)} fair draws for 3 couples. ${honest ? 'All' : box.size + ' of'} ${kinds} possible ones turned up, each between ${Math.min(...v)} and ${Math.max(...v)} times, with ${each} expected. ${honest ? 'It plays fair.' : 'That is not fair.'}`, honest);
  await say('Not checked here: that the step to one more couple and the step to one more guest are right for parties of every size. That needs a proof, and it is written out in the notes to this door.');
};
}
