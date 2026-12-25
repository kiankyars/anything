// The four solutions of one puzzle. Tap a lamp and it is framed on all four boards: pressed in two of them, unless no quiet pattern touches it.
Figs['lights'] = (fig, data, kit) => {
  const svg = fig.querySelector('svg'), frames = [...svg.querySelectorAll('.f')], boards = [...svg.querySelectorAll('.b')], caption = fig.querySelector('figcaption'), rest = caption.textContent;
  const left = boards.map(b => +b.dataset.x), top = +boards[0].dataset.y, pressed = boards.map(b => parseInt(b.dataset.on, 16)), size = 15, first = +svg.dataset.lamp; let lamp = first;
  const show = i => { lamp = i; const times = pressed.filter(p => p >> i & 1).length, x = (i % 5 - first % 5) * size, y = (Math.floor(i / 5) - Math.floor(first / 5)) * size;
    frames.forEach(f => { f.style.transform = `translate(${x}px,${y}px)`; });
    caption.textContent = times === 2 ? rest : `This lamp is in no quiet pattern. It is red in ${times ? 'all four' : 'none'}.`; };
  if (!kit.reduced) frames.forEach(f => { f.style.transition = 'transform .25s'; });
  caption.style.minHeight = caption.offsetHeight + 'px'; caption.setAttribute('aria-live', 'polite'); svg.style.cursor = 'pointer';
  fig.querySelector('button').onclick = () => show((lamp + 7) % 25);   // 7 and 25 have no common factor, so every lamp gets its turn
  svg.onclick = e => { const r = svg.getBoundingClientRect(), k = 350 / r.width, x = (e.clientX - r.left) * k, y = (e.clientY - r.top) * k;
    const b = left.reduce((a, l, i) => Math.abs(l + 37.5 - x) < Math.abs(left[a] + 37.5 - x) ? i : a, 0), c = Math.floor((x - left[b]) / size), z = Math.floor((y - top) / size);
    if (z < 5) show(Math.max(0, z) * 5 + Math.min(4, Math.max(0, c))); };
};
