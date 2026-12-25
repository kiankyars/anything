// Nine ladies dancing: queens that each hold hands with exactly two others.
{
const DIRS = [[0, 1], [1, 0], [1, 1], [1, -1], [0, -1], [-1, 0], [-1, -1], [-1, 1]];
// hands(n, set) -> for every lady the nearest lady she sees in each of the eight directions
const hands = (n, set) => { const out = new Map(); for (const q of set) { const r = q / n | 0, c = q % n, seen = [];
  for (const [dr, dc] of DIRS) for (let y = r + dr, x = c + dc; y >= 0 && y < n && x >= 0 && x < n; y += dr, x += dc) if (set.has(y * n + x)) { seen.push(y * n + x); break; }
  out.set(q, seen); } return out; };
// when everybody holds two hands the ladies fall into rings; each ring is listed in dancing order, clockwise
const rings = (n, h) => { const left = new Set(h.keys()), out = []; while (left.size) { const first = [...left][0], ring = []; let q = first, from = -1;
  do { ring.push(q); left.delete(q); const next = h.get(q)[0] === from ? h.get(q)[1] : h.get(q)[0]; from = q; q = next; } while (q !== first && ring.length < 999);
  let area = 0; ring.forEach((a, i) => { const b = ring[(i + 1) % ring.length]; area += (a % n) * (b / n | 0) - (b % n) * (a / n | 0); }); out.push(area < 0 ? ring.reverse() : ring); } return out; };

Toys['09'] = (root, data, kit) => {
  const { C, el, button, btns, stepper, canvas, loop, sound, reduced } = kit, sizes = Object.keys(data.dances).map(Number);
  let n = 9, set = new Set(), h = new Map(), at = -1, stop = null, phase = 0, circles = [];
  const say = el('p', { class: 'say', 'aria-live': 'polite' }), dresses = [Stitch.sprite(9, 8), Stitch.sprite(9, 8, { W: '#f3b52f', Y: '#c4122f' }), Stitch.sprite(9, 8, { W: '#e5405a', Y: '#fffaf5' })];
  const mix = (a, b, t) => a + (b - a) * t, ease = t => t * t * (3 - 2 * t);
  const floor = canvas(1, (g, w) => {
    const u = w / n, mid = q => [(q % n + .5) * u, ((q / n | 0) + .5) * u];
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) { g.fillStyle = (r + c) % 2 ? C.light : '#185d49'; g.fillRect(c * u, r * u, u + .5, u + .5); }
    const where = new Map([...set].map(q => [q, mid(q)])), t = stop ? ease(Math.min(1, phase / .72)) : 0;
    if (stop) for (const ring of circles) ring.forEach((q, i) => { const a = mid(q), b = mid(ring[(i + 1) % ring.length]); where.set(q, [mix(a[0], b[0], t), mix(a[1], b[1], t)]); });
    g.lineWidth = Math.max(3, u * .13); g.lineCap = 'round';
    for (const [q, seen] of h) for (const p of seen) if (q < p) { const [x, y] = where.get(q), [X, Y] = where.get(p), good = seen.length === 2 && h.get(p).length === 2; g.strokeStyle = good ? C.gold : 'rgba(255,250,245,.5)'; g.beginPath(); g.moveTo(x, y); g.lineTo(X, Y); g.stroke(); }
    const s = u * .94, hop = stop ? Math.sin(Math.PI * t) * u * .16 : 0;
    for (const q of [...set].sort((a, b) => a - b)) { const [x, y] = where.get(q), k = h.get(q).length; g.drawImage(dresses[k === 2 ? 1 : k > 2 ? 2 : 0], x - s / 2, y - s / 2 - hop, s, s);
      if (k !== 2) { const d = u * .19; g.fillStyle = C.ink; g.beginPath(); g.arc(x + u * .3, y - u * .3, d, 0, 7); g.fill(); g.fillStyle = C.white; g.font = `700 ${d * 1.5}px Schibsted Grotesk, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(k, x + u * .3, y - u * .29); } }
  }, 'The dance floor');
  const waltz = beat => { const s = music && sound(); if (!s) return; const chord = [[196, 247, 294], [220, 262, 330], [147, 220, 294], [196, 247, 294]][beat % 4], t = s.now + .02; s.pluck(chord[0] / 2, t, .22, .6); s.pluck(chord[1], t + .27, .1, .3); s.pluck(chord[2], t + .27, .1, .3); s.pluck(chord[1], t + .54, .1, .3); s.pluck(chord[2], t + .54, .1, .3); };
  let music = false, beat = 0;
  const rest = () => { stop?.(); stop = null; phase = 0; dance.textContent = 'Dance'; };
  const update = () => {
    h = hands(n, set); const two = [...h.values()].filter(v => v.length === 2).length, all = set.size > 0 && two === set.size; circles = all ? rings(n, h) : [];
    dance.disabled = !all; const best = 2 * n - 2, count = data.dances[n].length;
    say.replaceChildren(...(at >= 0 ? [`Dance ${at + 1} of ${count}. `, el('b', {}, `${set.size} ladies`), ` in ${circles.length === 1 ? 'one ring' : circles.length + ' rings'}, the most this floor can hold.`]
      : !set.size ? ['Tap a square to send a lady onto the floor.']
      : all ? [el('b', {}, 'Everyone holds exactly two hands. '), set.size === best ? `And ${best} ladies is the most this floor can hold!` : `${set.size} ladies dance. There is room for ${best}.`]
      : [`${set.size} ${set.size === 1 ? 'lady' : 'ladies'} on the floor, ${two} holding exactly two hands. Room for ${best}.`]));
    floor.redraw();
  };
  const showDance = i => { rest(); const list = data.dances[n]; at = (i + list.length) % list.length; set = new Set(list[at]); update(); };
  floor.el.addEventListener('click', e => { rest(); const [x, y] = floor.at(e), u = floor.w / n, q = Math.min(n - 1, y / u | 0) * n + Math.min(n - 1, x / u | 0); at = -1; set.has(q) ? set.delete(q) : set.add(q); update(); });
  const dance = button('Dance', () => { if (stop) { rest(); floor.redraw(); return; } dance.textContent = 'Stop'; phase = 0; beat = 0; waltz(0);
    stop = loop((t, dt) => { phase += dt; if (phase >= .82) { phase -= .82; beat++; waltz(beat); } floor.redraw(); }); }, 'gold');
  const tune = button('Music', () => { music = !music; tune.setAttribute('aria-pressed', music); if (music) sound(); }, 'alt'); tune.setAttribute('aria-pressed', 'false');
  const size = stepper('Floor', sizes, sizes.indexOf(n), v => { n = v; showDance(0); }, v => v + ' × ' + v); size.append(button('Clear', () => { rest(); at = -1; set = new Set(); update(); }, 'alt'));
  root.append(say, floor.el, btns(button('Next dance', () => showDance(at + 1)), dance, tune), size,
    el('p', { class: 'dim' }, 'A lady takes the hand of the first lady she sees in each direction: along the rows, the columns and the diagonals. The number shows how many hands she holds when it is not two.'));
  showDance(0);
  return () => { rest(); floor.stop(); };
};

Checks['09'] = async (data, say) => { await say('to do', true); };
}
