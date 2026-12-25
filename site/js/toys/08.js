// Eight maids a-milking: pour from jug to jug until the milk stands at the gold lines. A pour stops only when one jug is empty or the other is full.
{
// The only place that knows the layout of data.json. A puzzle: caps = sizes in pints; start, goal = pints in every jug; best = pours of a shortest way.
const read = data => {
  const puzzle = q => ({ name: q.name, note: q.note, pints: q.pints, caps: q.capacities, start: q.start, goal: q.goal, best: q.best, way: q.solution });
  return {
    puzzles: data.ladder.map(puzzle),
    claim: data.headline,                                                              // pints, hardest, jugs_needed, hardest_single_amount
    records: data.any_number_of_jugs.map(puzzle),                                      // the hardest puzzle for every number of pints, whatever the jugs
    goals: data.eight_maids_all_goals.map(puzzle),                                     // four goals that are equally hard with the eight jugs
    more: data.more_milk_lower_bounds.map(puzzle),                                     // hard puzzles with more milk; for 11 pints two programs found nothing harder
    eight: data.eight_pints_by_number_of_jugs.map(q => [q.jugs, q.hardest]),           // 8 pints: number of jugs, pours of the hardest puzzle
    single: Object.fromEntries(data.hardest_single_amount.map(q => [q.n, q.pours])),   // pours that are always enough to get one amount into any jug
    four: n => data.table_by_number_of_jugs[4][n - 1],                                 // n pints and four jugs: pours of the hardest puzzle
  };
};

const pour = (s, caps, a, b) => { const m = a === b ? 0 : Math.min(s[a], caps[b] - s[b]); if (!m) return null; const t = [...s]; t[a] -= m; t[b] += m; return t; };
// One number for an arrangement. Jugs of one size that all began empty are alike, so swapping their milk changes nothing.
const sorted = [], alike = (p, i, j) => p.caps[i] === p.caps[j] && p.start[i] === p.start[j];
const code = (s, p) => {
  let key = 0;
  for (let i = 0; i < s.length; i++) { let j = i; for (; j && sorted[j - 1] < s[i] && alike(p, i, j - 1); j--) sorted[j] = sorted[j - 1]; sorted[j] = s[i]; }
  for (let i = 0; i < s.length; i++) key = key * (p.caps[i] + 1) + sorted[i];
  return key;
};
// Everything one pour away from s, then two pours away, and so on, until the goal turns up: so the way found is a shortest one.
const search = async (p, s, wait, alive = () => true) => {
  const goal = code(p.goal, p), list = [s], from = [0], how = [null], seen = new Set([code(s, p)]), n = s.length, twin = []; let rest = performance.now();
  for (let h = 0; h < list.length; h++) {
    if (code(list[h], p) === goal) { const way = []; for (let i = h; i; i = from[i]) way.unshift(how[i]); return { way, seen: list.length }; }
    const s = list[h]; for (let i = 0; i < n; i++) { twin[i] = i; for (let j = 0; j < i; j++) if (s[j] === s[i] && alike(p, i, j)) { twin[i] = j; break; } }
    for (let a = 0; a < n; a++) if (s[a] && twin[a] === a) for (let b = 0; b < n; b++) {        // of jugs that are alike and hold the same, one is enough
      const t = twin[b] === b || twin[b] === a ? pour(s, p.caps, a, b) : null; if (!t) continue;
      const c = code(t, p); if (!seen.has(c)) { seen.add(c); list.push(t); from.push(h); how.push([a, b]); }
    }
    if (h % 32 === 31 && performance.now() - rest > 12) { await wait(0); if (!alive()) return null; rest = performance.now(); }
  }
  return { way: null, seen: list.length };
};

const MAID = ['P..WWW..P', 'P.WWWWW.P', 'P.NPPPN.P', 'B.PKPKP.B', 'BB.PRP.BB', '.BBBWBBB.', '..BWWWB..', '..BWWWB..', '.BBWWWBB.', '.BBWWWBB.'];
const lights = [], place = { at: 0 };                               // kept while the page is open: 0 = not solved, 1 = solved, 2 = solved in the best possible number

Toys['08'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, reduced } = kit, { puzzles, claim } = read(data); puzzles.forEach((_, i) => { lights[i] ||= 0; });
  let at = 0, p, s, goal, past, best = 0, hints = 0, watched = false, won = false, ticket = 0;                                      // the game
  let up = -1, tip = null, act = null, drag = null, queue = [], pause = 0, stop = null, clock = 0, idle = 0, party = 9, fresh = true;                    // what is moving
  let shown = [], lift = [], face = [], jolt = [], hop = [], bits = [], spots = [], pads = [], laid = '';                           // what is drawn, jug by jug
  const mix = (a, b, t) => a + (b - a) * t, clamp = t => Math.max(0, Math.min(1, t)), ease = t => t * t * (3 - 2 * t),
    many = (n, w) => `${n} ${w}${n === 1 ? '' : 's'}`, jugOf = i => `${p.caps[i]}\u2060-\u2060pint jug`;
  const FONT = 'Schibsted Grotesk, sans-serif', cream = Stitch.sprite(['W'], 16), wood = Stitch.sprite(['N'], 16), maid = Stitch.sprite(MAID, 12, { B: C.blue }),
    gems = [C.light, C.white, C.gold, C.red].map(c => Stitch.sprite(['X'], 24, { X: c }));
  { const g = cream.getContext('2d'); g.fillStyle = 'rgba(255,250,245,.6)'; g.fillRect(0, 0, 16, 16); }                            // wool, not linen: lighter gaps between the stitches

  /* ---------- the picture ---------- */
  const arrange = (w, h) => {                                       // one shelf, or two when the jugs would get too thin
    const k = p.caps.length, cols = k < 5 || k * 76 <= w ? k : Math.ceil(k / 2), rows = Math.ceil(k / cols),
      sky = rows > 1 ? 18 : 0, rh = (h - sky) / rows, cw = (w - 12) / cols, big = Math.max(...p.caps), roof = rows > 1 ? 84 : 152;
    const W = Math.min(96, (cw - 6) / 1.42, (rh - roof) * .75), H = Math.min(rh - roof, W * 2 + 70);      // the area of milk is true to scale: one pint has the same area in every jug
    spots = p.caps.map((c, i) => {
      const r = i / cols | 0, here = r < rows - 1 ? cols : k - cols * r;
      return { x: w / 2 + (i - r * cols - (here - 1) / 2) * cw, y: sky + (r + 1) * rh - 42, W: W * (c / big) ** .33, H: H * (c / big) ** .67, r, cw };
    });
    pads.forEach((b, i) => {
      const q = spots[i]; b.style.left = (q.x - cw / 2) / w * 100 + '%'; b.style.width = cw / w * 100 + '%'; b.style.top = q.r * (sky + rh) / h * 100 + '%'; b.style.height = (q.r ? rh : rh + sky) / h * 100 + '%';
    });
    laid = w + ' ' + at;
  };
  // how far a jug has to lean until the milk reaches its lip (q = part of the jug that is full)
  const lean = (J, q) => q >= .5 ? Math.atan2(2 * J.H * (1 - q), J.W) : Math.atan2(J.H, 2 * J.W * q);
  const pose = i => {                                               // where the pouring corner of jug i is now, how far it leans, which way it faces (1 = spout on the right), how full it is
    const J = spots[i], q = shown[i] / p.caps[i], o = drag?.i === i ? drag : { x: 0, y: 0 }, shake = jolt[i] > 0 ? Math.sin(jolt[i] * 40) * jolt[i] * .28 : 0;
    const x0 = J.x + J.W * .05 * face[i] + o.x, y0 = J.y - J.H + o.y - lift[i] * (spots.at(-1).r ? 11 : 20) - Math.sin(Math.max(0, Math.min(1, hop[i])) * Math.PI) * 16 + (i === up && !reduced ? Math.sin(clock * 5) * 2.5 : 0);
    if (act?.a !== i) return { J, x: x0 + face[i] * J.W / 2, y: y0, th: shake, f: face[i], q };
    const T = spots[act.b], going = act.t < act.A, e = ease(act.t < act.A + act.B ? clamp(act.t / act.A) : 1 - clamp((act.t - act.A - act.B) / act.C)), f = going ? mix(face[i], act.dir, e) : act.dir;
    return {
      J, f, q, th: act.dir * (lean(J, q) + .05) * e, x: mix(x0 + (going ? act.x : 0), T.x - act.dir * (T.W / 2 - 5 + J.W / 2), e) + f * J.W / 2,
      y: mix(y0 + (going ? act.y : 0), T.y - T.H - 11, e) - Math.sin(Math.PI * e) * 12,
    };
  };
  const milk = (J, th, f, q) => {                                   // the part of a leaning jug below a level surface: found by halving until the amount is right
    const { W, H } = J, r = Math.min(9, W * .2), box = [[-W / 2, -H], [W / 2, -H], [W / 2, -r], [W / 2 - r * .3, -r * .3], [W / 2 - r, 0], [r - W / 2, 0], [r * .3 - W / 2, -r * .3], [-W / 2, -r]];
    const d = box.map(([x, y]) => (x - W / 2) * f * Math.sin(th) + (y + H) * Math.cos(th));
    const cut = D => box.flatMap((a, i) => {                        // what is left of the jug below depth D
      const j = (i + 1) % box.length, b = box[j], u = d[i] - D, v = d[j] - D, out = u >= 0 ? [a] : [];
      if (u * v < 0) out.push([mix(a[0], b[0], u / (u - v)), mix(a[1], b[1], u / (u - v))]); return out;
    });
    if (!th) return cut((1 - q) * H); const area = P => P.reduce((n, a, i) => { const b = P[(i + 1) % P.length]; return n + a[0] * b[1] - b[0] * a[1]; }, 0) / 2, need = q * area(box);
    let lo = Math.min(...d), hi = Math.max(...d); for (let i = 0; i < 16; i++) { const m = (lo + hi) / 2; area(cut(m)) > need ? lo = m : hi = m; }
    return cut(lo);
  };
  const jug = (g, i, stream) => {
    const { J, x, y, th, f, q } = pose(i), { W, H } = J, c = p.caps[i], r = Math.min(9, W * .2), pint = H / c, hot = i === up || act?.a === i || tip?.[0] === i;
    const stand = () => { g.save(); g.translate(x, y); g.rotate(th); g.scale(f, 1); g.translate(-W / 2, H); };      // from here the jug stands on (0, 0) with its spout on the right
    const shell = () => {
      g.beginPath(); g.moveTo(-W / 2, -H); g.lineTo(-W / 2, -r); g.quadraticCurveTo(-W / 2, 0, r - W / 2, 0);
      g.lineTo(W / 2 - r, 0); g.quadraticCurveTo(W / 2, 0, W / 2, -r); g.lineTo(W / 2, -H);
    };
    stand(); g.strokeStyle = C.gold; g.lineWidth = Math.max(3.5, W * .07); g.lineCap = 'butt'; g.beginPath(); g.moveTo(-W / 2, -H * .88);
    g.bezierCurveTo(-W * .84, -H * .9, -W * .84, -H * .34, -W / 2, -H * .34); g.stroke();
    shell(); g.fillStyle = 'rgba(205,230,239,.14)'; g.fill();
    if (q > .001) {
      const rows = Math.max(1, Math.round(pint / 7)), cols = Math.max(3, Math.round(W / 7)); g.beginPath(); milk(J, th, f, q).forEach(([a, b], k) => k ? g.lineTo(a, b) : g.moveTo(a, b));
      g.closePath();
      // whole rows of stitches for every pint
      g.save(); g.translate(-W / 2, 0); g.scale(W / cols / 16, pint / rows / 16); g.fillStyle = g.createPattern(cream, 'repeat'); g.fill(); g.restore();
    }
    const step = [1, 2, 5, 10, 20, 50].find(k => k * pint >= 8.5) || 100; g.lineWidth = 2; g.strokeStyle = C.blue; g.lineCap = 'butt';
    for (let k = step; k < c; k += step) if (k !== goal[i]) { g.beginPath(); g.moveTo(W / 2, -k * pint); g.lineTo(W / 2 - Math.min(12, W * .22), -k * pint); g.stroke(); }
    if (goal[i]) {
      const y = -Math.min(goal[i] * pint, H - 8); g.strokeStyle = C.gold; g.lineWidth = 3; g.setLineDash([6, 4]); g.beginPath(); g.moveTo(-W / 2 - 5, y); g.lineTo(W / 2 + 5, y); g.stroke(); g.setLineDash([]);
    }
    if (stream) { g.restore(); stream(); stand(); }
    shell(); g.strokeStyle = hot ? C.gold : C.ice; g.lineWidth = hot ? 3.5 : 2.5; g.lineJoin = 'round'; g.stroke();
    g.fillStyle = C.gold; g.beginPath(); g.moveTo(-W / 2 - 3, -H - 3); g.lineTo(W / 2 + W * .13, -H - 5); g.quadraticCurveTo(W / 2 + 2, -H + 2, W / 2 + 1, -H + W * .16);
    g.lineTo(W / 2 - 1, -H + 3); g.lineTo(-W / 2 - 3, -H + 3); g.closePath(); g.fill();
    g.fillRect(r - W / 2, -1.5, W - 2 * r, 3); g.restore();
  };
  const font = (g, size, weight) => { g.font = `${weight} ${size}px ${FONT}`; }, line = g => { g.lineCap = 'round'; g.lineJoin = 'round'; };
  const arrow = (g, x, y) => { g.fillStyle = C.gold; g.beginPath(); g.moveTo(x - 9, y - 12); g.lineTo(x + 9, y - 12); g.lineTo(x, y); g.fill(); g.fillRect(x - 3, y - 22, 6, 11); };
  const stream = g => {                                             // milk on its way from lip to surface, like a thread of wool
    if (act.t < act.A || act.t > act.A + act.B) return; const P = pose(act.a), T = spots[act.b], v = (act.t - act.A) / act.B, k = Math.min(1, v * 9, (1 - v) * 9), e = P.J.W * .1;
    const x = P.x + Math.cos(P.th) * e * P.f, y = P.y + Math.sin(P.th) * e * P.f + 2, Y = T.y - T.H * shown[act.b] / p.caps[act.b] + 2;
    line(g);
    for (const [c, wide, dash] of [[C.white, 7, []], ['rgba(35,26,36,.16)', 2, [5, 7]]]) {
      g.strokeStyle = c; g.lineWidth = wide * k; g.setLineDash(dash); g.lineDashOffset = -clock * 160;
      g.beginPath(); g.moveTo(x, y); g.quadraticCurveTo(x + act.dir * 5, y + 6, x + act.dir * 6, Math.max(y + 7, Y)); g.stroke();
    }
    g.setLineDash([]); g.lineDashOffset = 0;
  };
  const floor = canvas(w => w < 480 ? 372 : 384, (g, w, h) => {
    if (laid !== w + ' ' + at) arrange(w, h);
    const bob = reduced ? 0 : Math.sin(clock * 5) * 3, N = puzzles.length, sag = x => 6 + 7 * Math.sin(Math.PI * (x / w * 4 % 1));   // a string of lights: one for every puzzle
    line(g); g.strokeStyle = C.light; g.lineWidth = 2; g.beginPath(); for (let x = 0; x <= w; x += 4) g.lineTo(x, sag(x)); g.stroke();
    lights.forEach((v, i) => {
      const x = (i + .5) * w / N, d = i === at ? 16 : 11, y = sag(x) + 2; if (v) { g.drawImage(gems[v], x - d / 2, y, d, d); return; }
      g.fillStyle = C.deep; g.fillRect(x - d / 2, y, d, d); g.strokeStyle = i === at ? C.ice : C.line; g.strokeRect(x - d / 2 + 1, y + 1, d - 2, d - 2);
    });
    for (let r = 0; r <= spots.at(-1).r; r++) {                     // the shelves
      g.save(); g.translate(0, spots.find(q => q.r === r).y + 1); g.scale(.5, .5); g.fillStyle = g.createPattern(wood, 'repeat'); g.fillRect(0, 0, w * 2, 16); g.restore();
    }
    g.textAlign = 'left'; g.textBaseline = 'alphabetic';
    spots.forEach((J, i) => {                                       // under the shelf: the pints now and the goal
      const now = Math.round(shown[i]), ok = s[i] === goal[i] && !act, t = 'goal ' + goal[i], y = J.y + 33; font(g, 22, 700); let a = g.measureText(now).width; font(g, 15, 600);
      let b = ok ? 15 : g.measureText(t).width;
      const k = Math.min(1, (J.cw - 6) / (a + b + 6)), x = J.x - (a + b + 6) * k / 2; font(g, 22 * k, 700); g.fillStyle = ok ? C.gold : C.white; g.fillText(now, x, y); a *= k;
      if (ok) { line(g); g.strokeStyle = C.gold; g.lineWidth = 3.5; g.beginPath(); g.moveTo(x + a + 8, y - 7); g.lineTo(x + a + 13, y - 2); g.lineTo(x + a + 22, y - 14); g.stroke(); }
      else { font(g, 15 * k, 600); g.fillStyle = C.gold; g.fillText(t, x + a + 6 * k, y); }
    });
    if (won && party < 3.4) {                                       // eight maids look out from behind the jugs: all on one shelf, or four on each
      const rows = spots.at(-1).r + 1, cols = 8 / rows;
      for (let i = 0; i < 8; i++) {
        const up = reduced ? 1 : ease(clamp((party - i * .06) / .3)) * ease(clamp((3.3 - party) / .3)), jump = reduced ? 0 : Math.abs(Math.sin(party * 5 + i * .8)) * 9;
        const y = spots.find(q => q.r === (i / cols | 0)).y, x = spots.length === 8 ? spots[i].x : (i % cols + .5) * w / cols;
        g.save(); g.beginPath(); g.rect(0, y - 60, w, 60); g.clip(); g.drawImage(maid, x - 20, y - up * (44 + jump), 40, 44.4); g.restore();
      }
    }
    const front = act ? act.a : up, order = spots.map((_, i) => i).filter(i => i !== front); if (front >= 0) order.push(front); g.textAlign = 'center';
    for (const i of order) {
      const J = spots[i]; jug(g, i, act?.b === i ? () => stream(g) : null);
      if (act?.a === i || act?.b === i || drag?.i === i || won && party < 3.4 && J.H < 70) continue;      // no label on a jug that moves, or where a maid looks out
      font(g, J.cw < 90 ? 14 : 15, 600); g.fillStyle = C.dim; g.fillText('holds ' + p.caps[i], J.x, pose(i).y - 11);
    }
    if (tip) {                                                      // the hint: a dotted way from jug to jug
      const A = pose(tip[0]), B = pose(tip[1]), x = A.J.x, X = B.J.x, y = A.y - 28, Y = B.y - 26, m = Math.max(2, Math.min(y, Y) - 50);
      line(g); g.strokeStyle = C.gold; g.lineWidth = 4; g.setLineDash([1, 9]); g.lineDashOffset = -clock * 26; g.beginPath(); g.moveTo(x, y); g.bezierCurveTo(x, m, X, m, X, Y); g.stroke();
      g.setLineDash([]); g.lineDashOffset = 0; arrow(g, X, B.y + 17);
    } else if (up >= 0) spots.forEach((J, i) => { if (i !== up && s[i] < p.caps[i]) arrow(g, J.x, pose(i).y + 17 + bob); });
    else if (fresh && !act && !spots.at(-1).r) arrow(g, spots[0].x, pose(0).y - 28 + bob);
    for (const b of bits) { g.save(); g.translate(b.x, b.y); g.rotate(b.a); g.globalAlpha = clamp(b.life * 3); g.drawImage(gems[b.c], -5, -5, 10, 10); g.restore(); }
  });

  /* ---------- time ---------- */
  const glide = (v, to, dt, speed = 14) => Math.abs(to - v) < .004 ? to : mix(to, v, Math.exp(-dt * speed));
  const tick = (_, dt) => {
    clock += dt; idle += dt; let busy = queue.length || drag || (up >= 0 || tip || fresh) && idle < 20;      // after 20 quiet seconds the picture rests until the next tap
    if (act) { act.t += dt; const v = clamp((act.t - act.A) / act.B); shown[act.a] = act.from[act.a] - act.m * v; shown[act.b] = act.from[act.b] + act.m * v; busy = true;
      if (sound && v > 0 && v < 1 && clock > glug) { glug = clock + .07 + Math.random() * .04; sound.pluck(170 + 420 * shown[act.b] / p.caps[act.b] + Math.random() * 30, sound.now, .13, .12); }
      if (act.t >= act.A + act.B + act.C) land(); }
    else if (queue.length && (pause -= dt) <= 0) { pause = reduced ? 1 : .16 * hurry(); begin(...queue.shift()); }
    if (drag && !drag.held) { drag.x = glide(drag.x, 0, dt); drag.y = glide(drag.y, 0, dt); if (!drag.x && !drag.y) drag = null; }
    s.forEach((x, i) => {
      const high = i === up ? 1 : 0; if (act?.a !== i && act?.b !== i) shown[i] = reduced ? x : glide(shown[i], x, dt); lift[i] = glide(lift[i], high, dt, 18);
      jolt[i] = Math.max(0, jolt[i] - dt); hop[i] = Math.min(1, hop[i] + dt * 2.6);
      if (shown[i] !== x || lift[i] !== high || jolt[i] || hop[i] < 1) busy = true;
    });
    for (const b of bits) { b.x += b.u * dt; b.y += b.v * dt; b.v += 420 * dt; b.a += b.w * dt; b.life -= dt; } bits = bits.filter(b => b.life > 0); party += dt;
    if (bits.length || won && party < 3.4) busy = true;
    floor.redraw(); if (!busy) rest();
  };
  const rest = () => { stop?.(); stop = null; };
  const wake = () => {                                              // with less motion everything jumps to where it belongs
    idle = 0; if (!reduced || queue.length) { stop ||= loop(tick); return; }
    shown = [...s]; lift = s.map((_, i) => i === up ? 1 : 0); jolt.fill(0); hop.fill(1); if (!drag?.held) drag = null; floor.redraw();
  };

  /* ---------- the game ---------- */
  const SHOW = 'Watch the maids do it, in as few pours as can be.', RULE = 'A pour ends only when one jug is empty or the other is full, never at a blue mark. ',
    star = puzzles.findIndex(p => p.pints === claim.pints && p.best === claim.hardest),
    jump = el('a', { href: location.hash, style: 'color:inherit', onclick: e => { e.preventDefault(); pick.set(star); load(star); } }, `Puzzle ${star + 1}`), dim = el('p', { class: 'dim' });
  const count = el('b'), words = el('span', { style: 'display:block' }), say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:4.35em' }, count, words),
    cow = Stitch.sprite(8, 16), hush = el('span');
  cow.setAttribute('aria-hidden', 'true'); cow.style.cssText = 'width:52px;height:52px';
  const sway = (frames, ms) => { if (!reduced) cow.animate(frames.map(transform => ({ transform })), { duration: ms, easing: 'ease-in-out' }); };
  const nod = () => sway(['none', 'translateY(-14px) rotate(-6deg)', 'none', 'translateY(-14px) rotate(6deg)', 'none'], 700);
  const no = i => { jolt[i] = .42; sound?.drum(170, sound.now, .35); sway(['none', 'rotate(-9deg)', 'rotate(9deg)', 'rotate(-6deg)', 'none'], 420); };
  // Sound is off until somebody taps the cow. Then you hear the milk: the fuller a jug, the shorter the air above the milk and the higher the note.
  let sound = null, glug = 0, quiet = null;
  const moo = () => {
    const { ctx, now: t } = sound, o = ctx.createOscillator(), f = ctx.createBiquadFilter(), a = ctx.createGain(); o.type = 'sawtooth'; f.type = 'lowpass';
    for (const [param, ...points] of [[o.frequency, [0, 145], [.3, 200], [1.1, 160]], [f.frequency, [0, 300], [.35, 1200], [1.1, 420]], [a.gain, [0, 0], [.1, .22], [.8, .2], [1.15, 0]]])
      points.forEach(([s, v], i) => i ? param.linearRampToValueAtTime(v, t + s) : param.setValueAtTime(v, t));
    o.connect(f).connect(a).connect(ctx.out); o.start(t); o.stop(t + 1.2); quiet = () => a.disconnect();
  };
  const bell = button('', () => { nod(); quiet?.(); sound = sound ? null : kit.sound(); if (sound) { moo(); words.textContent = 'Moo!'; } name(); }, 'alt');
  const name = () => { hush.textContent = sound ? 'Hush' : 'Moo'; bell.setAttribute('aria-label', sound ? 'Hush: turn the sound off' : 'Moo: turn the sound on'); };
  bell.style.cssText = 'padding:6px 0 7px;display:grid;justify-items:center;gap:5px'; bell.append(cow, hush); name();
  const tell = t => {
    const n = past.length, last = at === puzzles.length - 1; count.textContent = won ? `Done in ${many(n, 'pour')}!` : `${many(n, 'pour')}, best possible ${best}.`; words.textContent = t;
    undo.disabled = !n; again.disabled = !n && up < 0; gold.textContent = won && !last ? 'Next puzzle' : 'Hint'; gold.disabled = won && last;
    watch.textContent = queue.length ? 'Stop' : 'Show me';
    pads.forEach((b, i) => { b.setAttribute('aria-label', `Jug ${i + 1}: holds ${p.caps[i]}, has ${s[i]}, goal ${goal[i]}`); b.setAttribute('aria-pressed', i === up); });
  };
  const hurry = () => Math.max(.18, Math.min(1, 8 / queue.length));                                                                  // a long show starts fast and ends slowly
  const begin = (a, b) => {                                         // pour from a into b
    const t = pour(s, p.caps, a, b), m = t[b] - s[b], A = spots[a], B = spots[b], room = d => d > 0 ? B.x - B.W / 2 : floor.w - B.x - B.W / 2, o = drag?.i === a ? drag : { x: 0, y: 0 };
    // tip it from the side with more room
    let dir = Math.sign(B.x - A.x) || (B.x > floor.w / 2 ? 1 : -1); if (room(dir) < A.H * Math.sin(lean(A, t[a] / p.caps[a])) * .85 && room(-dir) > room(dir)) dir = -dir;
    past.push(s); act = { a, b, m, dir, from: s, x: o.x, y: o.y, t: 0, A: .3, B: .3 + .5 * Math.min(1, m / Math.max(...p.caps) * 1.4), C: .26 }; for (const k of 'ABC') act[k] *= hurry();
    s = t; up = -1; tip = drag = null; ticket++; fresh = false; tell(watched ? SHOW : 'Pouring.'); if (reduced) land(); wake();
  };
  const land = () => {                                              // the pour is over
    const { a, b, dir } = act; act = null; shown[a] = s[a]; shown[b] = s[b]; face[a] = dir; lift[a] = 0;
    if (code(s, p) !== code(p.goal, p)) return tell(queue.length ? SHOW : `The pour stopped because the ${s[a] ? jugOf(b) + ' is full' : jugOf(a) + ' is empty'}.`);
    won = true; party = 0; goal = [...s]; const n = past.length, top = n === best;
    if (watched) return tell(top ? 'That was one best way. Tap Restart and try it yourself.' : `Done, with help from the maids. The best possible is ${best}.`);
    lights[at] = Math.max(lights[at], top && !hints ? 2 : 1);
    tell(lights.every(v => v === 2) ? 'All the lights are gold. Eight maids take a bow!' : !top ? `Well poured! Do it in ${best} and your light turns gold.`
      : hints ? 'The best possible! Do it without hints for a gold light.' : 'Nobody can ever do it in fewer. A gold light for you!');
    nod(); if (sound) [523, 659, 784, 1047].forEach((f, i) => sound.pluck(f, sound.now + i * .09, .16, .7));
    if (!reduced) spots.forEach((J, i) => {                         // the jugs hop one after the other, stitches fly
      hop[i] = -i * .28; const r = Math.random;
      for (let k = 0; k < 24 / spots.length; k++) bits.push({ x: J.x + (r() - .5) * J.W, y: J.y - J.H, u: (r() - .5) * 170, v: -170 - r() * 170, a: r() * 6, w: (r() - .5) * 9, c: 1 + (r() * 3 | 0), life: 1 + r() * .6 });
    });
  };
  const halt = () => { const showing = queue.length > 0; queue = []; if (act) land(); ticket++; if (showing) tell('Your turn from here.'); return showing; };
  const tap = i => {
    if (halt()) return wake(); fresh = false; if (won) { hop[i] = 0; return wake(); }
    if (up === i) { up = -1; tell('Down again. Tap a jug to lift it.'); }
    else if (up < 0) { if (tip?.[0] !== i) tip = null; if (s[i]) { up = i; tell('Now tap the jug to pour into.'); } else { no(i); tell('That one is empty. Lift a jug with milk in it.'); } }
    else if (s[i] === p.caps[i]) { no(i); tell('That one is full to the rim. Pour into another.'); }
    else begin(up, i);
    wake();
  };
  // the whole column above and below a jug belongs to it
  const pad = i => { const b = button('', () => { if (!swept) tap(i); }); b.style.cssText = 'position:absolute;background:none;padding:0;border-radius:3px;touch-action:pan-y pinch-zoom'; return b; };
  const load = i => {
    queue = []; act = drag = tip = null; ticket++; up = -1; const same = p === puzzles[i]; at = place.at = i; p = puzzles[i]; s = [...p.start]; goal = [...p.goal]; past = []; hints = 0;
    watched = won = false; bits = []; best = p.best;
    if (!same) { shown = s.map(() => 0); face = s.map(() => 1); pads = s.map((_, i) => pad(i)); stage.replaceChildren(floor.el, ...pads); laid = ''; } lift = s.map(() => 0);
    jolt = s.map(() => 0); hop = s.map(() => 1);
    const swap = goal.some((x, i) => i && x !== goal[i - 1] && p.caps[i] === p.caps[i - 1] && p.start[i] === p.start[i - 1]);      // two jugs that are alike but have different goals
    dim.replaceChildren(...i ? [p.note] : [RULE, jump, ` is the hardest that ${claim.pints} pints can make.`]);
    tell(i ? `${p.name}.${swap ? ' Empty jugs of one size may swap goals.' : ''}` : 'Bring the milk to the gold lines. Tap a jug to lift it.'); if (floor.w) floor.redraw(); wake();
  };
  const ask = async then => {                                       // find a best way from here, unless something else happens first
    halt(); const my = ticket, r = await search(p, s, kit.wait, () => my === ticket); if (!r || my !== ticket) return;
    up = -1; fresh = false; r.way ? then(r.way) : tell('From here the goal is out of reach. Undo a pour.'); wake();
  };
  const hint = () => ask(way => {
    hints++; tip = way[0]; const [a, b] = tip, alike = tip.some(i => p.caps.filter(c => c === p.caps[i]).length > 1);
    const more = way.length - 1, wide = p.caps[a] > 9 && p.caps[b] > 9;      // two long numbers leave no room for the last word on a small phone
    tell((alike ? `Follow the dots: jug ${a + 1} into jug ${b + 1}` : `Pour the ${jugOf(a)} into the ${jugOf(b)}`) + (!more ? ', and you are done.' : wide && !alike ? `, then ${more} more.` : `, then ${many(more, 'more pour')}.`));
  });
  const gold = button('Hint', () => { if (won) { pick.set(at + 1); load(at + 1); } else hint(); }, 'gold');
  const undo = button('Undo', () => { halt(); if (!past.length) return; s = past.pop(); won = false; goal = [...p.goal]; up = -1; tip = null; bits = []; tell('One pour back.'); wake(); }, 'alt');
  const watch = button('Show me', () => { if (halt()) return wake(); if (won) load(at); ask(way => { watched = true; tip = null; queue = way; pause = .2; tell(SHOW); }); }, 'alt');
  const again = button('Restart', () => load(at), 'alt'), pick = stepper('Puzzle', puzzles.map((_, i) => i), place.at, load, i => `${i + 1} of ${puzzles.length}`); pick.append(again);
  const stage = el('div', { style: 'position:relative;margin-inline:-16px' });

  // a jug can also be dragged onto another one; the page still scrolls up and down
  let grab = -1, gx = 0, gy = 0, swept = false;
  stage.addEventListener('pointerdown', e => { grab = pads.indexOf(e.target); gx = e.clientX; gy = e.clientY; swept = false; });
  stage.addEventListener('pointermove', e => {
    if (grab < 0) return; const x = e.clientX - gx, y = e.clientY - gy;
    if (!swept) { if (Math.abs(x) < 12 || Math.abs(x) < Math.abs(y)) return; swept = true; stage.setPointerCapture(e.pointerId); if (up !== grab) { up = -1; tap(grab); } }
    if (up !== grab) { grab = -1; return; } drag = { i: grab, x, y, held: true }; wake();
  });
  const drop = e => {
    if (drag) { drag.held = false; const j = e.type === 'pointerup' ? pads.indexOf(document.elementFromPoint(e.clientX, e.clientY)) : -1; if (up === grab && j >= 0 && j !== grab) tap(j); else wake(); }
    grab = -1; setTimeout(() => { swept = false; });                // the click that follows a drag is not a tap
  };
  stage.addEventListener('pointerup', drop); stage.addEventListener('pointercancel', drop);

  root.append(el('div', { style: 'display:grid;grid-template-columns:64px minmax(0,1fr);gap:14px;align-items:center' }, bell, say), stage, btns(gold, undo, watch), pick, dim);
  load(place.at);
  return () => { ticket++; queue = []; rest(); quiet?.(); sound = null; floor.stop(); };
};

// The hardest puzzle with n pints and ANY jugs of 1..n pints next to the big jug that starts with all the milk (a bigger jug would act like one of n pints).
// An arrangement is the sorted list of "kinds" (size, milk) of the jugs with milk in them, written as one number; the rest of the milk is in the big jug.
// A case = an arrangement together with the jugs needed to get there: for every size, how many jugs held milk at the same time. A case is dropped if the same
// arrangement was reached before with none of the jugs it lacks. So a case that first turns up at pour d needs exactly d pours, and the last new case is the answer.
// Every now and then the search takes a rest: await rest(pour, cases so far).
const all_jugs = async (n, rest) => {
  const size = [0], milk = [0], kind = [[]]; for (let c = 1; c <= n; c++) { kind.push([0]); for (let x = 1; x <= c; x++) { kind[c].push(size.length); size.push(c); milk.push(x); } }
  const ids = new Map([[0, 0]]), keys = [0], moves = [], held = [], needs = [[0, 0]], open = key => { const s = []; for (; key; key = Math.floor(key / 64)) s.unshift(key % 64); return s; };
  let out = [], s = [];
  // the arrangement s without the jugs i and j, but with the kinds a and b, as one number of at most eight times 6 bits; many = its jugs of size c that hold milk
  const put = (i, j, a, b, c) => {
    let high = 0, low = 0, many = 0, lo = a && b ? Math.min(a, b) : a + b, hi = a && b ? Math.max(a, b) : 0;
    for (let k = 0; k <= s.length; k++) {
      const q = k === s.length ? 64 : k === i || k === j ? 0 : s[k];
      while (lo && lo <= q) { high = high << 6 | low >>> 18; low = (low & 262143) << 6 | lo; if (size[lo] === c) many++; lo = hi; hi = 0; }
      if (q && q < 64) { high = high << 6 | low >>> 18; low = (low & 262143) << 6 | q; if (size[q] === c) many++; }
    }
    const key = high * 16777216 + low; let id = ids.get(key); if (id === undefined) { id = keys.length; ids.set(key, id); keys.push(key); needs.push([]); }
    out.push(id * 256 + c * 16 + many);
  };
  const next = now => {                                             // everything one pour away
    s = now; out = []; let left = n; for (const q of s) left -= milk[q];
    if (left) for (let c = 1; c <= n; c++) put(-1, -1, kind[c][Math.min(left, c)], 0, c);                                              // from the big jug into an empty one
    for (let i = 0; i < s.length; i++) {
      const q = s[i], c = size[q], x = milk[q]; if (i && q === s[i - 1]) continue;
      put(i, -1, 0, 0, 0); if (left && x < c) put(i, -1, q + Math.min(left, c - x), 0, 0);                                             // into the big jug, or from it
      for (let d = 1; d <= n; d++) if (d !== c) { const m = Math.min(x, d); put(i, -1, x > m ? q - m : 0, kind[d][m], d); }            // into an empty jug
      for (let j = 0; j < s.length; j++) { const r = s[j], m = Math.min(x, size[r] - milk[r]); if (j !== i && m) put(i, j, x > m ? q - m : 0, r + m, 0); }      // into another jug with milk
    }
    return out;
  };
  // Needs are counted in eight fields of 8 bits: a = jugs of 1..4 pints, b = 5..8. new_need: is there no older entry in the list that asks for nothing more?
  // (Add 16 to every field and subtract: the 16 is still there exactly where the older entry asks for nothing more.)
  const G = 0x10101010, new_need = (list, a, b) => {
    const x = a | G, y = b | G; for (let i = 0; i < list.length; i += 2) if (((x - list[i]) & (y - list[i + 1]) & G) === G) return false;
    list.push(a, b); return true;
  };
  const by_jugs = [], amounts = milk.slice(0, n + 1).map(() => []), asked = (u, v) => { let k = 1; for (let e = 0; e < 32; e += 8) k += (u >> e & 15) + (v >> e & 15); return k; };
  let front = [0, 0, 0], then = [], last = front, d = 0, cases = 0, single = 0, since = performance.now();
  const visit = (id, u, v) => {                                     // one case: note what it shows, then pour once in every possible way
    if (!moves[id]) { const jugs = open(keys[id]), now = jugs.map(q => milk[q]), left = n - now.reduce((a, x) => a + x, 0); moves[id] = next(jugs); held[id] = left ? [...now, left] : now; }
    for (const x of held[id]) if (new_need(amounts[x], u, v)) single = d; by_jugs[asked(u, v)] = d; cases++;
    for (let list = moves[id], i = 0; i < list.length; i++) {
      const move = list[i], many = move & 15, c = move >> 4 & 15, e = 8 * (c - 1 & 3); let a = u, b = v;
      if (c > 4) { if ((b >> e & 15) < many) b += 1 << e; } else if (c && (a >> e & 15) < many) a += 1 << e;
      if (new_need(needs[move >> 8], a, b)) then.push(move >> 8, a, b);
    }
  };
  for (; front.length; d++) {
    then = []; for (let f = 0; f < front.length; f += 3) { visit(front[f], front[f + 1], front[f + 2]); if (f % 150 === 0 && performance.now() - since > 30) { await rest(d, cases); since = performance.now(); } }
    last = front; front = then;
  }
  d--;
  const jugs = by_jugs.indexOf(d), sets = new Set();                 // by_jugs[k] = the last pour at which a case with k jugs turned up; sets = the smallest collections that need all d pours
  for (let f = 0; f < last.length; f += 3) if (asked(last[f + 1], last[f + 2]) === jugs) sets.add([n, ...Array.from({ length: n }, (_, i) => n - i).flatMap(c => Array(last[f + (c > 4 ? 2 : 1)] >> 8 * (c - 1 & 3) & 15).fill(c))].join());
  return { pours: d, jugs, sets: [...sets], cases, arrangements: keys.length, single, by_jugs };
};

// A full jug of n pints and empty ones of b, c, d pints: how many pours to the arrangement that is farthest away? An arrangement is one number: the milk in b, c, d.
const farthest = (n, b, c, d, seen, tag, queue) => {
  const N = n + 1, worth = [0, N * N, N, 1], caps = [n, b, c, d], s = [n, 0, 0, 0]; let head = 0, tail = 1, depth = -1; queue[0] = 0; seen[0] = tag;
  for (; head < tail; depth++) for (const end = tail; head < end;) {
    const now = queue[head++]; s[3] = now % N; s[2] = (now / N | 0) % N; s[1] = now / N / N | 0; s[0] = n - s[1] - s[2] - s[3];
    for (let i = 0; i < 4; i++) for (let j = 0; j < 4; j++) if (i !== j) { const m = Math.min(s[i], caps[j] - s[j]), t = now + m * (worth[j] - worth[i]); if (seen[t] !== tag) { seen[t] = tag; queue[tail++] = t; } }
  }
  return depth;
};

Checks['08'] = async (data, say, kit) => {
  const { puzzles, records, goals, more, claim, eight, single, four } = read(data), f = kit.fmt, list = (a, and = 'and') => a.join(', ').replace(/, (\d+)$/, ` ${and} $1`);
  const tell = (text, ok, other) => say(ok ? text : `${text} But the data of this page say ${other}.`, !!ok);
  // replay every listed way by the rules, then look for a shorter one; answer: which are wrong, and how many arrangements were looked at
  const solve = async all => {
    let looked = 0; const wrong = [];
    for (const [i, p] of all.entries()) {
      let s = p.start; for (const [a, b] of p.way) s = s && pour(s, p.caps, a, b);
      const r = await search(p, p.start, kit.wait); looked += r.seen; if (!s || code(s, p) !== code(p.goal, p) || p.way.length !== p.best || r.way?.length !== p.best) wrong.push(i + 1);
    }
    return [wrong, f(looked)];
  };
  // a line that counts while a search is running; it makes room for the answer
  const counter = async text => { await say(text); const li = document.querySelector('[data-key="08"] .check li:last-child'); li?.setAttribute('aria-live', 'off'); return { show: t => { if (li) li.textContent = t; }, end: () => li?.remove() }; };

  let [wrong, looked] = await solve(puzzles); const star = puzzles.findIndex(p => p.pints === claim.pints && p.best === claim.hardest) + 1;
  await tell(`The ${puzzles.length} puzzles above: ${puzzles.length - wrong.length} of ${puzzles.length} listed ways keep to the rules and reach the goal, and a search through ${looked} arrangements finds nothing shorter.`
    + (star && !wrong.includes(star) ? ` Puzzle ${star} really needs ${claim.hardest} pours.` : ''), star && !wrong.length, wrong.length ? `something else about puzzle ${list(wrong)}` : `that one of them needs ${claim.hardest} pours`);
  const extra = [...records, ...goals, ...more]; [wrong, looked] = await solve(extra);
  await tell(`More hard puzzles, with ${records[0].pints} to ${more.at(-1).pints} pints: ${extra.length - wrong.length} of ${extra.length} solved in the listed number of pours, and never in fewer (${looked} arrangements).`,
    !wrong.length, `something else about ${wrong.length} of them`);

  const n = claim.pints, small = records.filter(p => p.pints < n), top = records.find(p => p.pints === n), found = [], line = await counter('Any number of jugs of any sizes …'); let cases = 0;
  for (const p of small) {
    const r = found[p.pints] = await all_jugs(p.pints, () => kit.wait(0)); cases += r.cases;
    line.show(`Any number of jugs of any sizes, 1 to ${p.pints} pints: ${found.slice(1).map(r => r.pours).join(', ')} pours …`);
  }
  line.end();
  await tell(`Any number of jugs of any sizes: with ${list(small.map(p => p.pints))} pints the hardest puzzles need ${list(small.map(p => found[p.pints].pours))} pours. All ${f(cases)} cases were tried here.`,
    small.length === n - 1 && small.every(p => found[p.pints].pours === p.best && found[p.pints].jugs === p.caps.length), `${list(small.map(p => p.best))} pours with ${list(small.map(p => p.caps.length))} jugs`);

  const tick = await counter(`Now ${n} pints and any jugs. This takes a few seconds.`);
  const r = found[n] = await all_jugs(n, (pour, cases) => { tick.show(`Now ${n} pints and any jugs. Pour ${pour}: ${f(cases)} cases tried …`); return kit.wait(0); }); tick.end();
  await tell(`${n} pints, any number of jugs of any sizes: ${f(r.arrangements)} arrangements, or ${f(r.cases)} cases with their shopping lists. The last new ones turn up at pour ${r.pours}. So no puzzle needs more than ${r.pours} pours.`,
    r.pours === claim.hardest && r.pours === top.best, `${claim.hardest} and ${top.best} pours`);
  await tell(`Those ${r.pours} pours take at least ${r.jugs} jugs. ${r.sets.length === 1 ? 'Only one choice' : r.sets.length + ' choices'} of ${r.jugs} can force them: ${r.sets.map(s => list(s.split(','))).join('; or ')}.`,
    r.jugs === claim.jugs_needed && r.sets.length === 1 && r.sets[0] === top.caps.join(), `${claim.jugs_needed} jugs: ${list(top.caps)}`);
  const most = k => Math.max(...r.by_jugs.slice(1, k + 1)), fewer = eight.filter(([k]) => k < r.jugs), sizes = Object.keys(found);
  await tell(`With at most ${list(fewer.map(([k]) => k))} jugs the hardest puzzle for ${n} pints needs ${list(fewer.map(([k]) => most(k)))} pours.`, fewer.length === r.jugs - 2 && eight.every(([k, best]) => best === most(k)), list(eight.map(([, best]) => best)));
  await tell(`One chosen amount in some jug, if it can be done at all: with ${list(sizes)} pints at most ${list(sizes.map(n => found[n].single))} pours.`,
    sizes.every(n => found[n].single === single[n]) && r.single === claim.hardest_single_amount, `${list(sizes.map(n => single[n]))} pours, and ${claim.hardest_single_amount} for ${n} pints`);

  const tried = [], far = []; let since = performance.now();
  for (const n of [12, 24]) {
    const seen = new Int32Array((n + 1) ** 3), queue = new Int32Array((n + 1) ** 3); let sets = 0, most = 0;
    for (let b = 1; b <= n; b++) for (let c = 1; c <= b; c++) {
      for (let d = 1; d <= c; d++) most = Math.max(most, farthest(n, b, c, d, seen, ++sets, queue));
      if (performance.now() - since > 30) { await kit.wait(0); since = performance.now(); }
    }
    tried.push(f(sets)); far.push(most);
  }
  await tell(`Four jugs: all ${tried[0]} choices of sizes for 12 pints and all ${tried[1]} for 24 pints. The hardest puzzles need ${list(far)} pours.`, far[0] === four(12) && far[1] === four(24), `${four(12)} and ${four(24)}`);

  const long = [...records.filter(p => p.pints > n), more[0]], end = puzzles.at(-1);
  await say(`Not repeated here: that no puzzle with ${list(long.map(p => p.pints), 'or')} pints needs more than ${list(long.map(p => p.best), 'or')} pours, and none with ${end.pints} pints and ${end.caps.length} jugs more than ${end.best}. `
    + 'That took a longer search. The rule for much more milk is a proof on paper.');
};
}
