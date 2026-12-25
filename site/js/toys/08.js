// Eight maids a-milking: pour from jug to jug until the milk stands at the gold lines. A pour stops only when one jug is empty or the other is full.
{
// The only place that knows the layout of data.json. A puzzle: caps = sizes in pints; start, goal = pints in every jug; best = pours of a shortest way.
// hardest[n] = pours of the hardest puzzle that n pints allow, over all jugs in the world (big jug full, the others empty).
const read = data => ({ puzzles: data.ladder.map(q => ({ caps: q.caps, start: q.start, goal: q.goal, best: q.pours, way: q.solution })), hardest: data.hardest });

const pour = (s, caps, a, b) => { const m = a === b ? 0 : Math.min(s[a], caps[b] - s[b]); if (!m) return null; const t = [...s]; t[a] -= m; t[b] += m; return t; };
// One number for an arrangement. Jugs of one size that all began empty are alike, so swapping their milk changes nothing.
const code = (s, p) => {
  const t = [...s]; for (let i = 1; i < t.length; i++) for (let j = i; j && t[j] > t[j - 1] && p.caps[j] === p.caps[j - 1] && p.start[j] === p.start[j - 1]; j--) [t[j], t[j - 1]] = [t[j - 1], t[j]];
  return t.reduce((n, x, i) => n * (p.caps[i] + 1) + x, 0);
};
// Everything one pour away from s, then two pours away, and so on, until the goal turns up: so the way found is a shortest one.
const search = async (p, s, wait, alive = () => true) => {
  const goal = code(p.goal, p), list = [s], from = [0], how = [null], seen = new Set([code(s, p)]), n = s.length; let rest = performance.now();
  for (let h = 0; h < list.length; h++) {
    if (code(list[h], p) === goal) { const way = []; for (let i = h; i; i = from[i]) way.unshift(how[i]); return { way, seen: list.length }; }
    for (let a = 0; a < n; a++) for (let b = 0; b < n; b++) { const t = pour(list[h], p.caps, a, b); if (!t) continue; const c = code(t, p); if (!seen.has(c)) { seen.add(c); list.push(t); from.push(h); how.push([a, b]); } }
    if (h % 32 === 31 && performance.now() - rest > 12) { await wait(0); if (!alive()) return null; rest = performance.now(); }
  }
  return { way: null, seen: list.length };
};

Toys['08'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, reduced } = kit, { puzzles, hardest } = read(data), lights = puzzles.map(() => 0);        // lights: 0 = not solved, 1 = solved, 2 = solved in the best possible number
  let at = 0, p, s, goal, past, best = 0, hints = 0, watched = false, won = false, ticket = 0;                                      // the game
  let up = -1, tip = null, act = null, drag = null, queue = [], pause = 0, stop = null, clock = 0, fresh = true;                    // what is moving
  let shown = [], lift = [], face = [], jolt = [], hop = [], bits = [], spots = [], pads = [], laid = '';                           // what is drawn, jug by jug
  const mix = (a, b, t) => a + (b - a) * t, clamp = t => Math.max(0, Math.min(1, t)), ease = t => t * t * (3 - 2 * t), many = (n, w) => `${n} ${w}${n === 1 ? '' : 's'}`, jugOf = i => `${p.caps[i]}\u2060-\u2060pint jug`;
  const FONT = 'Schibsted Grotesk, sans-serif', cream = Stitch.sprite(['W'], 16), wood = Stitch.sprite(['N'], 16), gems = [C.light, C.white, C.gold, C.red].map(c => Stitch.sprite(['X'], 24, { X: c }));
  { const g = cream.getContext('2d'); g.fillStyle = 'rgba(255,250,245,.6)'; g.fillRect(0, 0, 16, 16); }                            // wool, not linen: lighter gaps between the stitches

  /* ---------- the picture ---------- */
  const arrange = (w, h) => {                                       // one shelf, or two when the jugs would get too thin
    const k = p.caps.length, cols = k < 5 || k * 76 <= w ? k : Math.ceil(k / 2), rows = Math.ceil(k / cols), sky = rows > 1 ? 18 : 0, rh = (h - sky) / rows, cw = (w - 12) / cols, big = Math.max(...p.caps), roof = rows > 1 ? 84 : 152;
    const W = Math.min(96, (cw - 6) / 1.42, (rh - roof) * .75), H = Math.min(rh - roof, W * 2 + 70);                               // the area of milk is true to scale: one pint has the same area in every jug
    spots = p.caps.map((c, i) => { const r = i / cols | 0, here = r < rows - 1 ? cols : k - cols * r; return { x: w / 2 + (i - r * cols - (here - 1) / 2) * cw, y: sky + (r + 1) * rh - 42, W: W * (c / big) ** .33, H: H * (c / big) ** .67, r, cw }; });
    pads.forEach((b, i) => { const q = spots[i]; b.style.left = (q.x - cw / 2) / w * 100 + '%'; b.style.width = cw / w * 100 + '%'; b.style.top = q.r * (sky + rh) / h * 100 + '%'; b.style.height = (q.r ? rh : rh + sky) / h * 100 + '%'; });
    laid = w + ' ' + at;
  };
  // how far a jug has to lean until the milk reaches its lip (q = part of the jug that is full)
  const lean = (J, q) => q >= .5 ? Math.atan2(2 * J.H * (1 - q), J.W) : Math.atan2(J.H, 2 * J.W * q);
  const pose = i => {                                               // where the pouring corner of jug i is now, how far it leans, which way it faces (1 = spout on the right), how full it is
    const J = spots[i], q = shown[i] / p.caps[i], o = drag?.i === i ? drag : { x: 0, y: 0 }, shake = jolt[i] > 0 ? Math.sin(jolt[i] * 40) * jolt[i] * .28 : 0;
    const x0 = J.x + J.W * .05 * face[i] + o.x, y0 = J.y - J.H + o.y - lift[i] * 20 - Math.sin(Math.max(0, Math.min(1, hop[i])) * Math.PI) * 16 + (i === up && !reduced ? Math.sin(clock * 5) * 2.5 : 0);
    if (act?.a !== i) return { J, x: x0 + face[i] * J.W / 2, y: y0, th: shake, f: face[i], q };
    const T = spots[act.b], going = act.t < act.A, e = ease(act.t < act.A + act.B ? clamp(act.t / act.A) : 1 - clamp((act.t - act.A - act.B) / act.C)), f = going ? mix(face[i], act.dir, e) : act.dir;
    return { J, x: mix(x0 + (going ? act.x : 0), T.x - act.dir * (T.W / 2 - 5 + J.W / 2), e) + f * J.W / 2, y: mix(y0 + (going ? act.y : 0), T.y - T.H - 11, e) - Math.sin(Math.PI * e) * 12, th: act.dir * (lean(J, q) + .05) * e, f, q };
  };
  const milk = (J, th, f, q) => {                                   // the part of a leaning jug below a level surface: found by halving until the amount is right
    const { W, H } = J, r = Math.min(9, W * .2), box = [[-W / 2, -H], [W / 2, -H], [W / 2, -r], [W / 2 - r * .3, -r * .3], [W / 2 - r, 0], [r - W / 2, 0], [r * .3 - W / 2, -r * .3], [-W / 2, -r]];
    const d = box.map(([x, y]) => (x - W / 2) * f * Math.sin(th) + (y + H) * Math.cos(th));
    const cut = D => box.flatMap((a, i) => { const j = (i + 1) % box.length, b = box[j], u = d[i] - D, v = d[j] - D, out = u >= 0 ? [a] : []; if (u * v < 0) out.push([mix(a[0], b[0], u / (u - v)), mix(a[1], b[1], u / (u - v))]); return out; });
    const area = P => P.reduce((n, a, i) => { const b = P[(i + 1) % P.length]; return n + a[0] * b[1] - b[0] * a[1]; }, 0) / 2, need = q * area(box);
    let lo = Math.min(...d), hi = Math.max(...d); for (let i = 0; i < 16; i++) { const m = (lo + hi) / 2; area(cut(m)) > need ? lo = m : hi = m; }
    return cut(lo);
  };
  const jug = (g, i, stream) => {
    const { J, x, y, th, f, q } = pose(i), { W, H } = J, c = p.caps[i], r = Math.min(9, W * .2), pint = H / c, hot = i === up || act?.a === i || tip?.[0] === i;
    const stand = () => { g.save(); g.translate(x, y); g.rotate(th); g.scale(f, 1); g.translate(-W / 2, H); };                      // from here the jug stands on (0, 0) with its spout on the right
    const shell = () => { g.beginPath(); g.moveTo(-W / 2, -H); g.lineTo(-W / 2, -r); g.quadraticCurveTo(-W / 2, 0, r - W / 2, 0); g.lineTo(W / 2 - r, 0); g.quadraticCurveTo(W / 2, 0, W / 2, -r); g.lineTo(W / 2, -H); };
    stand(); g.strokeStyle = C.gold; g.lineWidth = Math.max(3.5, W * .07); g.lineCap = 'round'; g.beginPath(); g.moveTo(-W / 2, -H * .88); g.bezierCurveTo(-W * .84, -H * .9, -W * .84, -H * .34, -W / 2, -H * .34); g.stroke();
    shell(); g.fillStyle = 'rgba(205,230,239,.14)'; g.fill();
    if (q > .001) {
      const rows = Math.max(1, Math.round(pint / 7)), cols = Math.max(3, Math.round(W / 7)); g.beginPath(); milk(J, th, f, q).forEach(([a, b], k) => k ? g.lineTo(a, b) : g.moveTo(a, b)); g.closePath();
      g.save(); g.translate(-W / 2, 0); g.scale(W / cols / 16, pint / rows / 16); g.fillStyle = g.createPattern(cream, 'repeat'); g.fill(); g.restore();      // whole rows of stitches for every pint
    }
    const step = [1, 2, 5, 10, 20, 50].find(k => k * pint >= 8.5) || 100; g.lineWidth = 2; g.strokeStyle = C.blue; g.lineCap = 'butt';
    for (let k = step; k < c; k += step) { g.beginPath(); g.moveTo(W / 2, -k * pint); g.lineTo(W / 2 - Math.min(12, W * .22), -k * pint); g.stroke(); }
    if (goal[i]) { g.strokeStyle = C.gold; g.lineWidth = 3; g.setLineDash([6, 4]); g.beginPath(); g.moveTo(-W / 2 - 5, -goal[i] * pint); g.lineTo(W / 2 + 5, -goal[i] * pint); g.stroke(); g.setLineDash([]); }
    if (stream) { g.restore(); stream(); stand(); }
    shell(); g.strokeStyle = hot ? C.gold : C.ice; g.lineWidth = hot ? 3.5 : 2.5; g.lineJoin = 'round'; g.stroke();
    g.fillStyle = C.gold; g.beginPath(); g.moveTo(-W / 2 - 3, -H - 3); g.lineTo(W / 2 + W * .13, -H - 5); g.quadraticCurveTo(W / 2 + 2, -H + 2, W / 2 + 1, -H + W * .16); g.lineTo(W / 2 - 1, -H + 3); g.lineTo(-W / 2 - 3, -H + 3); g.closePath(); g.fill();
    g.fillRect(r - W / 2, -1.5, W - 2 * r, 3); g.restore();
  };
  const font = (g, size, weight) => { g.font = `${weight} ${size}px ${FONT}`; }, line = g => { g.lineCap = 'round'; g.lineJoin = 'round'; };
  const arrow = (g, x, y) => { g.fillStyle = C.gold; g.beginPath(); g.moveTo(x - 9, y - 12); g.lineTo(x + 9, y - 12); g.lineTo(x, y); g.fill(); g.fillRect(x - 3, y - 22, 6, 11); };
  const stream = g => {                                             // milk on its way from lip to surface, like a thread of wool
    if (act.t < act.A || act.t > act.A + act.B) return; const P = pose(act.a), T = spots[act.b], v = (act.t - act.A) / act.B, k = Math.min(1, v * 9, (1 - v) * 9), e = P.J.W * .1;
    const x = P.x + Math.cos(P.th) * e * P.f, y = P.y + Math.sin(P.th) * e * P.f + 2, Y = T.y - T.H * shown[act.b] / p.caps[act.b] + 2;
    line(g); for (const [c, wide, dash] of [[C.white, 7, []], ['#d9cfc6', 2, [5, 7]]]) { g.strokeStyle = c; g.lineWidth = wide * k; g.setLineDash(dash); g.lineDashOffset = -clock * 160; g.beginPath(); g.moveTo(x, y); g.quadraticCurveTo(x + act.dir * 5, y + 6, x + act.dir * 6, Math.max(y + 7, Y)); g.stroke(); }
    g.setLineDash([]); g.lineDashOffset = 0;
  };
  const floor = canvas(w => w < 480 ? 372 : 384, (g, w, h) => {
    if (laid !== w + ' ' + at) arrange(w, h);
    const bob = reduced ? 0 : Math.sin(clock * 5) * 3, N = puzzles.length, sag = x => 6 + 7 * Math.sin(Math.PI * (x / w * 4 % 1));   // a string of lights: one for every puzzle
    line(g); g.strokeStyle = C.light; g.lineWidth = 2; g.beginPath(); for (let x = 0; x <= w; x += 4) g.lineTo(x, sag(x)); g.stroke();
    lights.forEach((v, i) => { const x = (i + .5) * w / N, d = i === at ? 16 : 11, y = sag(x) + 2; if (v) g.drawImage(gems[v], x - d / 2, y, d, d); else { g.fillStyle = C.deep; g.fillRect(x - d / 2, y, d, d); g.strokeStyle = i === at ? C.ice : '#3b8a72'; g.strokeRect(x - d / 2 + 1, y + 1, d - 2, d - 2); } });
    for (let r = 0; r <= spots.at(-1).r; r++) { g.save(); g.translate(0, spots.find(q => q.r === r).y + 1); g.scale(.5, .5); g.fillStyle = g.createPattern(wood, 'repeat'); g.fillRect(0, 0, w * 2, 16); g.restore(); }
    g.textAlign = 'left'; g.textBaseline = 'alphabetic';
    spots.forEach((J, i) => {                                       // under the shelf: the pints now and the goal
      const now = Math.round(shown[i]), ok = s[i] === goal[i] && !act, y = J.y + 33, t = 'goal ' + goal[i]; font(g, 22, 700); const a = g.measureText(now).width; font(g, 15, 600); const b = ok ? 15 : g.measureText(t).width, x = J.x - (a + b + 6) / 2;
      font(g, 22, 700); g.fillStyle = ok ? C.gold : C.white; g.fillText(now, x, y);
      if (ok) { line(g); g.strokeStyle = C.gold; g.lineWidth = 3.5; g.beginPath(); g.moveTo(x + a + 8, y - 7); g.lineTo(x + a + 13, y - 2); g.lineTo(x + a + 22, y - 14); g.stroke(); } else { font(g, 15, 600); g.fillStyle = C.gold; g.fillText(t, x + a + 6, y); }
    });
    const front = act ? act.a : up; spots.forEach((_, i) => { if (i !== front) jug(g, i, act?.b === i ? () => stream(g) : null); }); if (front >= 0) jug(g, front);
    g.textAlign = 'center'; g.fillStyle = C.dim; spots.forEach((J, i) => { if (act && (i === act.a || i === act.b) || drag?.i === i) return; font(g, J.cw < 90 ? 14 : 15, 600); g.fillText('holds ' + p.caps[i], J.x, pose(i).y - 11); });
    if (tip) { const A = pose(tip[0]), B = pose(tip[1]), x = A.J.x, X = B.J.x, y = A.y - 28, Y = B.y - 26, m = Math.max(2, Math.min(y, Y) - 50); line(g); g.strokeStyle = C.gold; g.lineWidth = 4; g.setLineDash([1, 9]); g.lineDashOffset = -clock * 26; g.beginPath(); g.moveTo(x, y); g.bezierCurveTo(x, m, X, m, X, Y); g.stroke(); g.setLineDash([]); g.lineDashOffset = 0; arrow(g, X, B.y + 17); }
    else if (up >= 0) spots.forEach((J, i) => { if (i !== up && s[i] < p.caps[i]) arrow(g, J.x, pose(i).y + 17 + bob); });
    else if (fresh && !act) { const i = s.indexOf(Math.max(...s)); arrow(g, spots[i].x, pose(i).y - 28 + bob); }
    for (const b of bits) { g.save(); g.translate(b.x, b.y); g.rotate(b.a); g.globalAlpha = clamp(b.life * 3); g.drawImage(gems[b.c], -5, -5, 10, 10); g.restore(); }
  });

  /* ---------- time ---------- */
  const glide = (v, to, dt, speed = 14) => Math.abs(to - v) < .004 ? to : mix(to, v, Math.exp(-dt * speed));
  const tick = (_, dt) => {
    clock += dt; let busy = up >= 0 || tip || queue.length || fresh || drag;
    if (act) { act.t += dt; const v = clamp((act.t - act.A) / act.B); shown[act.a] = act.from[act.a] - act.m * v; shown[act.b] = act.from[act.b] + act.m * v; busy = true;
      if (sound && v > 0 && v < 1 && clock > glug) { glug = clock + .07 + Math.random() * .04; sound.pluck(170 + 420 * shown[act.b] / p.caps[act.b] + Math.random() * 30, sound.now, .13, .12); }
      if (act.t >= act.A + act.B + act.C) land(); }
    else if (queue.length && (pause -= dt) <= 0) { pause = reduced ? 1 : .16; begin(...queue.shift()); }
    if (drag && !drag.held) { drag.x = glide(drag.x, 0, dt); drag.y = glide(drag.y, 0, dt); if (!drag.x && !drag.y) drag = null; }
    s.forEach((x, i) => {
      const high = i === up ? 1 : 0; if (act?.a !== i && act?.b !== i) shown[i] = reduced ? x : glide(shown[i], x, dt); lift[i] = glide(lift[i], high, dt, 18); jolt[i] = Math.max(0, jolt[i] - dt); hop[i] = Math.min(1, hop[i] + dt * 2.6);
      if (shown[i] !== x || lift[i] !== high || jolt[i] || hop[i] < 1) busy = true;
    });
    for (const b of bits) { b.x += b.u * dt; b.y += b.v * dt; b.v += 420 * dt; b.a += b.w * dt; b.life -= dt; } bits = bits.filter(b => b.life > 0); if (bits.length) busy = true;
    floor.redraw(); if (!busy) rest();
  };
  const rest = () => { stop?.(); stop = null; };
  const wake = () => { if (!reduced || queue.length) stop ||= loop(tick); else { shown = [...s]; lift = s.map((_, i) => i === up ? 1 : 0); jolt.fill(0); hop.fill(1); if (!drag?.held) drag = null; floor.redraw(); } };

  /* ---------- the game ---------- */
  const SHOW = 'Watch the maids do it, in as few pours as can be.', RULE = 'A pour goes on until one jug is empty or the other is full. The blue marks are for you: the milk never stops at a mark.', dim = el('p', { class: 'dim' });
  const count = el('b'), words = el('span', { style: 'display:block' }), say = el('p', { class: 'say', 'aria-live': 'polite', style: 'min-height:4.35em' }, count, words), cow = Stitch.sprite(8, 16), hush = el('span');
  cow.setAttribute('aria-hidden', 'true'); cow.style.cssText = 'width:52px;height:52px';
  const sway = (frames, ms) => { if (!reduced) cow.animate(frames.map(transform => ({ transform })), { duration: ms, easing: 'ease-in-out' }); };
  const nod = () => sway(['none', 'translateY(-14px) rotate(-6deg)', 'none', 'translateY(-14px) rotate(6deg)', 'none'], 700), no = i => { jolt[i] = .42; sound?.drum(70, sound.now, .3); sway(['none', 'rotate(-9deg)', 'rotate(9deg)', 'rotate(-6deg)', 'none'], 420); };
  // Sound is off until somebody taps the cow. Then you hear the milk: the fuller a jug, the shorter the air above the milk and the higher the note.
  let sound = null, glug = 0, quiet = null;
  const moo = () => {
    const { ctx, now: t } = sound, o = ctx.createOscillator(), f = ctx.createBiquadFilter(), a = ctx.createGain(); o.type = 'sawtooth'; f.type = 'lowpass';
    for (const [param, ...points] of [[o.frequency, [0, 145], [.3, 200], [1.1, 160]], [f.frequency, [0, 240], [.35, 850], [1.1, 320]], [a.gain, [0, 0], [.1, .22], [.8, .2], [1.15, 0]]]) points.forEach(([s, v], i) => i ? param.linearRampToValueAtTime(v, t + s) : param.setValueAtTime(v, t));
    o.connect(f).connect(a).connect(ctx.out); o.start(t); o.stop(t + 1.2); quiet = () => a.disconnect();
  };
  const bell = button('', () => { nod(); quiet?.(); sound = sound ? null : kit.sound(); if (sound) { moo(); words.textContent = 'Moo! No sound? Check the silent switch.'; } name(); }, 'alt');
  const name = () => { hush.textContent = sound ? 'Hush' : 'Moo'; bell.setAttribute('aria-label', sound ? 'Hush: turn the sound off' : 'Moo: turn the sound on'); };
  bell.style.cssText = 'padding:6px 0 7px;display:grid;justify-items:center;gap:5px'; bell.append(cow, hush); name();
  const tell = t => {
    const n = past.length, last = at === puzzles.length - 1; count.textContent = won ? `Done in ${many(n, 'pour')}!` : `${many(n, 'pour')}, best possible ${best}.`; words.textContent = t;
    undo.disabled = !n; again.disabled = !n && up < 0; gold.textContent = won && !last ? 'Next puzzle' : 'Hint'; gold.disabled = won && last; watch.textContent = queue.length ? 'Stop' : 'Show me';
    pads.forEach((b, i) => { b.setAttribute('aria-label', `Jug ${i + 1}: holds ${p.caps[i]}, has ${s[i]}, goal ${goal[i]}`); b.setAttribute('aria-pressed', i === up); });
  };
  const begin = (a, b) => {                                         // pour from a into b
    const t = pour(s, p.caps, a, b), m = t[b] - s[b], A = spots[a], B = spots[b], room = d => d > 0 ? B.x - B.W / 2 : floor.w - B.x - B.W / 2, o = drag?.i === a ? drag : { x: 0, y: 0 };
    let dir = Math.sign(B.x - A.x) || (B.x > floor.w / 2 ? 1 : -1); if (room(dir) < A.H * Math.sin(lean(A, t[a] / p.caps[a])) * .85 && room(-dir) > room(dir)) dir = -dir;      // tip it from the side with more room
    past.push(s); act = { a, b, m, dir, from: s, x: o.x, y: o.y, t: 0, A: .3, B: .3 + .5 * Math.min(1, m / Math.max(...p.caps) * 1.4), C: .26 }; if (queue.length > 10) for (const k of 'ABC') act[k] *= .65; s = t; up = -1; tip = drag = null; ticket++; fresh = false; tell(watched ? SHOW : 'Pouring.'); if (reduced) land(); wake();
  };
  const land = () => {                                              // the pour is over
    const { a, b, dir } = act; act = null; shown[a] = s[a]; shown[b] = s[b]; face[a] = dir; lift[a] = 0;
    if (code(s, p) !== code(p.goal, p)) return tell(queue.length ? SHOW : `The pour stopped because the ${s[a] ? jugOf(b) + ' is full' : jugOf(a) + ' is empty'}.`);
    won = true; goal = [...s]; const n = past.length, top = n === best; if (watched) return tell('That was one best way. Tap Restart and try it yourself.');
    lights[at] = Math.max(lights[at], top && !hints ? 2 : 1);
    tell(lights.every(v => v === 2) ? 'All the lights are gold. Eight maids take a bow!' : !top ? `Well poured! Do it in ${best} and your light turns gold.` : hints ? 'The best possible! Do it without hints for a gold light.' : 'Nobody can ever do it in fewer. A gold light for you!');
    nod(); if (sound) [523, 659, 784, 1047].forEach((f, i) => sound.bell(f, sound.now + i * .09, .13)); if (!reduced) spots.forEach((J, i) => { hop[i] = -i * .28; for (let k = 0; k < Math.ceil(24 / spots.length); k++) { const r = Math.random; bits.push({ x: J.x + (r() - .5) * J.W, y: J.y - J.H, u: (r() - .5) * 170, v: -170 - r() * 170, a: r() * 6, w: (r() - .5) * 9, c: 1 + (r() * 3 | 0), life: 1 + r() * .6 }); } });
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
  const pad = i => { const b = button('', () => { if (!swept) tap(i); }); b.style.cssText = 'position:absolute;background:none;padding:0;border-radius:3px;touch-action:pan-y pinch-zoom'; return b; };      // the whole column above and below a jug belongs to it
  const load = i => {
    queue = []; act = drag = tip = null; ticket++; up = -1; const same = p === puzzles[i]; at = i; p = puzzles[i]; s = [...p.start]; goal = [...p.goal]; past = []; hints = 0; watched = won = false; bits = []; best = p.best;
    if (!same) { shown = s.map(() => 0); face = s.map(() => 1); pads = s.map((_, i) => pad(i)); stage.replaceChildren(floor.el, ...pads); laid = ''; } lift = s.map(() => 0); jolt = s.map(() => 0); hop = s.map(() => 1);
    dim.textContent = RULE + (goal.some((x, i) => i && x !== goal[i - 1] && p.caps[i] === p.caps[i - 1] && p.start[i] === p.start[i - 1]) ? ' Empty jugs of one size are alike and may swap places.' : '');
    tell(best === hardest[s.reduce((a, b) => a + b)] ? `No puzzle with ${s.reduce((a, b) => a + b)} pints is harder than this one, whatever the jugs.` : 'Bring the milk to the gold lines. Tap a jug to lift it.'); if (floor.w) floor.redraw(); wake();
  };
  const ask = async then => { halt(); const my = ticket, r = await search(p, s, kit.wait, () => my === ticket); if (r && my === ticket) { up = -1; fresh = false; r.way ? then(r.way) : tell('From here the goal is out of reach. Undo a pour.'); wake(); } };
  const hint = () => ask(way => { hints++; tip = way[0]; tell(`Pour the ${jugOf(tip[0])} into the ${jugOf(tip[1])}${way.length === 1 ? ', and you are done.' : `, then ${many(way.length - 1, 'more pour')}.`}`); });
  const gold = button('Hint', () => { if (won) { pick.set(at + 1); load(at + 1); } else hint(); }, 'gold');
  const undo = button('Undo', () => { halt(); if (!past.length) return; s = past.pop(); won = false; goal = [...p.goal]; up = -1; tip = null; bits = []; tell('One pour back.'); wake(); }, 'alt');
  const watch = button('Show me', () => { if (halt()) return wake(); if (won) load(at); ask(way => { watched = true; tip = null; queue = way; pause = .2; tell(SHOW); }); }, 'alt');
  const again = button('Restart', () => load(at), 'alt'), pick = stepper('Puzzle', puzzles.map((_, i) => i), 0, load, i => `${i + 1} of ${puzzles.length}`); pick.append(again);
  const stage = el('div', { style: 'position:relative;margin-inline:-16px' });

  // a jug can also be dragged onto another one; the page still scrolls up and down
  let grab = -1, gx = 0, gy = 0, swept = false;
  stage.addEventListener('pointerdown', e => { grab = pads.indexOf(e.target); gx = e.clientX; gy = e.clientY; swept = false; });
  stage.addEventListener('pointermove', e => {
    if (grab < 0) return; const x = e.clientX - gx, y = e.clientY - gy; if (!swept) { if (Math.abs(x) < 12 || Math.abs(x) < Math.abs(y)) return; swept = true; stage.setPointerCapture(e.pointerId); if (up !== grab) { up = -1; tap(grab); } }
    if (up !== grab) { grab = -1; return; } drag = { i: grab, x, y, held: true }; wake();
  });
  const drop = e => { if (drag) { drag.held = false; const j = e.type === 'pointerup' ? pads.indexOf(document.elementFromPoint(e.clientX, e.clientY)) : -1; if (up === grab && j >= 0 && j !== grab) tap(j); else wake(); } grab = -1; setTimeout(() => { swept = false; }); };
  stage.addEventListener('pointerup', drop); stage.addEventListener('pointercancel', drop);

  root.append(el('div', { style: 'display:grid;grid-template-columns:64px minmax(0,1fr);gap:14px;align-items:center' }, bell, say), stage, btns(gold, undo, watch), pick,
    dim);
  load(0);
  return () => { ticket++; queue = []; rest(); quiet?.(); sound = null; floor.stop(); };
};

// The hardest puzzle with n pints and ANY jugs of low..n pints next to a big jug that holds all the milk and starts full. A case = an arrangement together with
// the jugs needed to get there (for every size, how many held milk at the same time). A case is dropped if the same arrangement was reached before, in as few
// pours, with none of the jugs it lacks. So the cases that first turn up at pour d need exactly d pours, and the last pour with a new case is the answer.
const search_all = async (n, low, wait) => {
  const size = [0], milk = [0], kind = {}; for (let c = low; c <= n; c++) for (let x = 1; x <= c; x++) { kind[c * 16 + x] = size.length; size.push(c); milk.push(x); }      // the kinds of "jug with milk in it"
  const ids = new Map([[0, 0]]), jugs = [[]], pours = [null], needs = [[0, 0]], G = 0x80808080 | 0;
  const next = s => {                                               // all arrangements one pour away from s: number, size of a jug that was empty until now, how many of that size hold milk
    const out = []; let left = n; for (const q of s) left -= milk[q];
    const put = (i, j, a, b, c) => {                                // take out jugs i and j, put in kinds a and b
      const t = s.filter((_, k) => k !== i && k !== j); for (const q of [a, b]) if (q) { let k = t.push(q) - 1; while (k && t[k - 1] > q) { t[k] = t[k - 1]; k--; } t[k] = q; }
      let key = 0, many = 0; for (const q of t) { key = key * 64 + q; if (size[q] === c) many++; }
      let id = ids.get(key); if (id === undefined) { ids.set(key, id = jugs.length); jugs.push(t); pours.push(null); needs.push([]); } out.push(id, c, many);
    };
    if (left) for (let c = low; c <= n; c++) put(-1, -1, kind[c * 16 + Math.min(left, c)], 0, c);
    s.forEach((q, i) => { if (i && q === s[i - 1]) return; const c = size[q], x = milk[q]; put(i, -1, 0, 0, 0); if (left && x < c) put(i, -1, q + Math.min(left, c - x), 0, 0);
      for (let d = low; d <= n; d++) if (d !== c) { const m = Math.min(x, d); put(i, -1, x - m && q - m, kind[d * 16 + m], d); }
      s.forEach((r, j) => { const m = Math.min(x, size[r] - milk[r]); if (j !== i && m) put(i, j, x - m && q - m, r + m, 0); }); });
    return out;
  };
  let front = [0, 0, 0], d = -1, cases = 0, rest = performance.now();
  while (front.length) {
    const then = []; d++; cases += front.length / 3;
    for (let f = 0; f < front.length; f += 3) {
      const s = front[f], P = pours[s] ||= next(jugs[s]);
      for (let k = 0; k < P.length; k += 3) {
        let a = front[f + 1], b = front[f + 2]; const c = P[k + 1]; if (c) { const e = 8 * (c - 1 & 3); if (c < 5) { if ((a >> e & 15) < P[k + 2]) a += 1 << e; } else if ((b >> e & 15) < P[k + 2]) b += 1 << e; }      // jugs of 1..4 pints are counted in a, 5..8 in b
        const L = needs[P[k]], x = a | G, y = b | G; let i = 0; while (i < L.length && ((x - L[i]) & (y - L[i + 1]) & G) !== G) i += 2;      // is there an older case that needs no jug more?
        if (i === L.length) { L.push(a, b); then.push(P[k], a, b); }
      }
      if (f % 150 === 0 && performance.now() - rest > 14) { await wait(0); rest = performance.now(); }
    }
    front = then;
  }
  return { pours: d, cases, arrangements: jugs.length };
};

Checks['08'] = async (data, say, kit) => {
  const { puzzles, hardest } = read(data), f = kit.fmt; let looked = 0, wrong = 0;
  for (const p of puzzles) {
    let s = p.start; for (const [a, b] of p.way) s = s && pour(s, p.caps, a, b);                       // replay the listed way by the rules
    const r = await search(p, p.start, kit.wait); looked += r.seen; if (!s || code(s, p) !== code(p.goal, p) || p.way.length !== p.best || r.way?.length !== p.best) wrong++;
  }
  await say(`The ${puzzles.length} puzzles: every listed way follows the rules and reaches the goal, and a search through ${f(looked)} arrangements finds nothing shorter.`, !wrong);
  for (let n = 3; n <= 8; n++) {
    const r = await search_all(n, n < 8 ? 1 : 2, kit.wait);
    await say(`${n} pints and any jugs at all: ${f(r.cases)} cases tried here, the hardest needs ${r.pours} pours.${n < 8 ? '' : ' (Jugs of 1 pint are left out: with one of them you can go pint by pint, at most 15 pours.)'}`, r.pours === hardest[n]);
  }
  const more = Object.keys(hardest).filter(n => n > 8); await say(more.length ? `Not repeated here: ${more.join(', ')} pints. That took a computer much longer.` : 'More than 8 pints are not tried here.');
};
}
