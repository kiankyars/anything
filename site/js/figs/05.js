// Crambo as five ribbons with the same braid. One button marks the thread of the next bell, the other lays the five ribbons on top of each other.
Figs['05'] = (fig, data, kit) => {
  const { reduced, loop } = kit, BELLS = [0, 1, 2, 3, 4], svg = fig.querySelector('svg'), label = svg.getAttribute('aria-label'), [next, lay] = fig.querySelectorAll('button');
  // ring Crambo: at[part][bell] = the strand of the braid that this bell takes in this part
  const block = data.five_parts.named_rings.rings.find(r => r.name === 'Crambo').block, row = [...BELLS];
  const at = BELLS.map(() => { const start = BELLS.map(b => row.indexOf(b)); for (const c of block) for (const [p, q] of data.changes[c].swaps) [row[p], row[q]] = [row[q], row[p]]; return start; });
  const parts = [...svg.querySelectorAll('.part')].map(g => ({ g, x: +g.getAttribute('transform').match(/\d+/)[0], fade: [...g.querySelectorAll('.band, .rest')], row: g.querySelector('.row'), thread: [...g.querySelectorAll('.thread')], tag: g.querySelector('.tag') }));
  const PLACE = 11, ease = t => t * t * (3 - 2 * t);                          // PLACE = from one strand to the next, as drawn in the page
  let bell = 0, together = false, stop = null, end = null;
  // t = 0: five ribbons side by side, t = 1: all on the middle one, where the five red pieces make up the whole braid
  const slide = t => parts.forEach((p, i) => { p.g.setAttribute('transform', `translate(${p.x + (parts[2].x - p.x) * t} 0)`); p.row.setAttribute('opacity', 1 - t);
    p.tag.setAttribute('transform', `translate(${PLACE * (at[i][bell] + (2 - at[i][bell]) * t)} 0)`); if (i) for (const e of p.fade) e.setAttribute('opacity', 1 - t); });
  // the thread grows downwards, part after part; t = 1: all of it is there
  const grow = t => parts.forEach((p, i) => p.thread.forEach(u => { const done = Math.max(0, Math.min(1, together ? t : t * 5 - i));
    if (done < 1) { u.setAttribute('stroke-dasharray', '1 1'); u.setAttribute('stroke-dashoffset', 1 - done); } else { u.removeAttribute('stroke-dasharray'); u.removeAttribute('stroke-dashoffset'); } }));
  const play = (seconds, draw) => { end = () => { stop?.(); stop = end = null; draw(1); }; if (reduced) return end(); draw(0); stop = loop(t => t < seconds ? draw(t / seconds) : end()); };
  const tell = () => { lay.textContent = together ? 'Take apart' : 'Lay together';
    svg.setAttribute('aria-label', together ? `The five ribbons lie on top of each other. The five pieces of the thread of bell ${bell + 1} make up the whole braid.` : label.replace('bell 1', 'bell ' + (bell + 1))); };
  next.onclick = () => { end?.(); bell = (bell + 1) % 5; tell(); parts.forEach((p, i) => { for (const u of p.thread) u.setAttribute('href', '#f05-' + at[i][bell]); p.tag.querySelector('text').textContent = bell + 1; });
    slide(together ? 1 : 0); play(together ? 1.2 : 2.6, grow); };
  lay.onclick = () => { end?.(); const to = together = !together; tell(); play(1.1, t => slide(ease(to ? t : 1 - t))); };
  return () => stop?.();
};
