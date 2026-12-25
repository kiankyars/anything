// Eight maids: the bars count puzzles, and the last ones are too low to see. "Look closer" makes them all 200 times as high; the place after 17 stays empty.
Figs['08'] = (fig, data, kit) => {
  const svg = fig.querySelector('svg'), tap = fig.querySelector('button'), bars = [...svg.querySelectorAll('rect')], old = svg.querySelector('[data-old]'), far = svg.querySelector('[data-far]');
  const add = (tag, attrs, to, text = '') => { const e = document.createElementNS('http://www.w3.org/2000/svg', tag); for (const [k, v] of Object.entries(attrs)) e.setAttribute(k, v); e.textContent = text; to.append(e); return e; };
  const CLOSE = 200, W = 15, STEP = 19, base = +bars[0].getAttribute('y') + +bars[0].getAttribute('height'), most = Math.max(...bars.map(b => b.dataset.n)), full = Math.max(...bars.map(b => b.getAttribute('height')));
  const items = bars.map(b => ({ b, x: +b.getAttribute('x'), n: b.dataset.n, h: b.dataset.n / most * full })), lift = base - old.getBBox().y;     // h = height of the bar in the whole hill
  items.push({ x: items.at(-1).x + STEP, n: 0, h: 0 });               // the empty place after the last bar
  const cut = add('path', { fill: 'var(--ground)' }, svg), near = add('g', {}, svg), centre = items[8].x + W / 2;
  add('path', { fill: 'var(--ground)', d: `M${centre - 65} 54h130v28h-130z` }, near); add('text', { x: centre, y: 73, 'text-anchor': 'middle' }, near, CLOSE + ' times closer');
  const small = items.filter(i => i.h * CLOSE < base - 20); for (const i of small) i.t = add('text', { x: i.x + W / 2 + (i.n > 99 ? 4 : 0), 'text-anchor': 'middle' }, near, i.n);     // three digits are wider than a bar: away from the tall neighbour
  let at = 0, goal = 0, stop = null;                                  // at: from 0 = the whole hill to 1 = close
  const draw = () => {
    const zoom = CLOSE ** (at * at * (3 - 2 * at)); let teeth = '';
    for (const { b, x, h } of items) if (b) {
      const high = Math.min(base, h * zoom); b.setAttribute('y', base - high); b.setAttribute('height', high);
      if (h * zoom > base) teeth += `M${x} -1h${W}v1l-3.75 6l-3.75 -6l-3.75 6l-3.75 -6z`;                                                      // too high for the picture: cut off with pinking shears
    }
    cut.setAttribute('d', teeth || 'M0 0'); old.setAttribute('transform', `translate(0 ${-lift * (zoom - 1)})`); for (const i of small) i.t.setAttribute('y', base - i.h * zoom - 5);
    far.setAttribute('opacity', Math.max(0, 1 - 5 * at)); near.setAttribute('opacity', Math.max(0, 5 * at - 4)); if (at > .8 !== near.isConnected) at > .8 ? svg.append(near) : near.remove();
  };
  const halt = () => { stop?.(); stop = null; };
  tap.onclick = () => {
    goal = 1 - goal; tap.textContent = goal ? 'Step back' : 'Look closer'; halt();
    if (kit.reduced) { at = goal; draw(); return; }
    stop = kit.loop((t, dt) => { at = goal ? Math.min(1, at + dt / 1.8) : Math.max(0, at - dt / 1.2); draw(); if (at === goal) halt(); });
  };
  draw(); return halt;
};
