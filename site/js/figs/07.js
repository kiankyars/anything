// Seven swans: the marked rows and columns vanish, and what stays closes up into the next, smaller island. Only on a tap, and it ends as it began.
{
// the only place that knows the layout of data.json: the islands with 47 and 11 lakes, rows of # land, o lake, . sea
const read = data => [2, 1].map(i => data.family.pictures[i].split('/'));
// how far t has come between a and b, from 0 to 1
const part = (t, a, b) => Math.max(0, Math.min(1, (t - a) / (b - a)));

Figs['07'] = (fig, data, kit) => {
  const svg = fig.querySelector('svg'), tap = fig.querySelector('button'), new_ = tag => document.createElementNS('http://www.w3.org/2000/svg', tag);
  // the drawing: a = 47 lakes, b = 11 lakes, c = 2 lakes; 0 = what goes, 1 = what stays, m = the marks
  const g = k => svg.querySelector(`[data-g=${k}]`), rest = {}, see = (keys, o) => { for (const k of keys.split(' ')) g(k).setAttribute('opacity', o * (rest[k] ??= +(g(k).getAttribute('opacity') || 1))); };
  const corner = k => { const b = g(k).getBBox(); return [b.x, b.y]; }, U = 12, from = [corner('a1'), corner('b1')], to = [corner('b1'), corner('c')], islands = read(data);
  const fly = new_('g'); let flying = -1, stop = null; svg.append(fly);
  const lift = k => {                                               // the squares that stay, one by one: row and column are both even
    flying = k; fly.replaceChildren(); if (k < 0) return;
    islands[k].forEach((row, y) => [...row].forEach((q, x) => {
      if (x % 2 || y % 2 || q === '.') return;
      const r = new_('rect'); r.at = [x / 2, y / 2]; r.setAttribute('width', U - 1); r.setAttribute('height', U - 1); r.setAttribute('fill', q === 'o' ? 'var(--gold)' : 'var(--felt-light)'); fly.append(r);
    }));
  };
  const draw = t => {                                               // the whole picture, t seconds after the tap
    const out = 1 - part(t, 0, .4), back = part(t, 3.9, 4.4);
    see('a0 am', Math.max(out, back)); see('a1', t < .4 ? 1 : back);
    see('b1', t < 1.4 ? out : t < 2.4 ? 1 : back); see('b0 bm', t < 1.4 ? out : Math.max(1 - part(t, 2, 2.4), back)); see('c', t < 3.4 ? out : 1);
    const k = t < 2 ? 0 : 1, s = t - 2 * k - .4, on = s >= 0 && s < 1; if (flying !== (on ? k : -1)) lift(on ? k : -1);
    const e = s * s * (3 - 2 * s); if (on) for (const r of fly.children) [0, 1].forEach(i => r.setAttribute('xy'[i], from[k][i] * (1 - e) + to[k][i] * e + U * r.at[i] * (2 - e)));
  };
  const halt = () => { stop?.(); stop = null; };
  tap.onclick = () => {
    if (kit.reduced) { const less = tap.getAttribute('aria-pressed') !== 'true'; tap.setAttribute('aria-pressed', less); see('a0 am b0 bm', less ? 0 : 1); return; }
    halt(); stop = kit.loop(t => { draw(t); if (t > 4.4) halt(); });
  };
  return halt;
};
}
