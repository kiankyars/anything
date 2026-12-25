// Heads or tails: the four gold ladies walk along their rows and columns to the other four corners, on the floor and on the cube at the same time.
Figs['09'] = (fig, data, kit) => {
  const all = s => [...fig.querySelectorAll(s)], svg = fig.querySelector('svg'), said = svg.getAttribute('aria-label'), first = 'A, C, E and G', second = 'B, D, F and H'; let flipped = false;
  const ladies = all('use'), boxes = all('rect'), names = all('text'); // boxes and names are listed A to H, first on the floor, then on the cube
  const set = (e, style, when) => { e.style.transition = kit.reduced ? 'none' : when; Object.assign(e.style, style); };
  fig.querySelector('button').addEventListener('click', () => {
    flipped = !flipped; svg.setAttribute('aria-label', flipped ? said.replace(first, '*').replace(second, first).replace('*', second) : said);
    for (const e of ladies) set(e, { transform: flipped ? `translate(${e.dataset.by})` : 'none' }, 'transform 1s ease-in-out');
    boxes.forEach((box, i) => { const here = i % 2 === +flipped, when = here ? '.15s .8s' : '.15s .15s'; // a lady covers the box and carries its letter on her dress
      set(box, { opacity: here ? 0 : 1 }, `opacity ${when}`); set(names[i], { transform: here ? 'translateY(3px)' : 'none', fill: here ? '#2b1117' : '' }, `transform ${when}, fill ${when}`); });
  });
  return () => {};
};
