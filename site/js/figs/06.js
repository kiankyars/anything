// One slice of a snowflake, copied round a sixth of a turn at a time until the snowflake is whole.
Figs['06'] = (fig, data, kit) => {
  const { reduced, loop } = kit, button = fig.querySelector('button'), svg = fig.querySelector('svg'), label = svg.getAttribute('aria-label'), slice = fig.querySelector('.slice');
  const TURN = .5, REST = .16, ease = t => t * t * (3 - 2 * t); let stop = null, copies = [slice];     // copies[k] lies k sixths of a turn away from the slice
  const turn = (k, part) => copies[k].setAttribute('transform', `rotate(${60 * (k - 1 + (reduced ? 1 : ease(part)))})`);
  button.onclick = () => {
    if (stop) return;
    while (copies.length > 1) copies.pop().remove(); button.textContent = 'Turn the slice'; svg.setAttribute('aria-label', label);
    stop = loop(t => {
      const k = Math.min(5, 1 + Math.floor(t / (TURN + REST)));
      if (copies.length <= k) { if (k > 1) turn(k - 1, 1); copies[k] = slice.cloneNode(true); copies[k - 1].before(copies[k]); }   // it comes out from under the last one
      turn(k, Math.min(1, t / TURN - (k - 1) * (1 + REST / TURN)));
      if (t > 5 * (TURN + REST)) { stop(); stop = null; button.textContent = 'Start again'; svg.setAttribute('aria-label', 'The slice and its five turned copies make the whole snowflake, 48 green tiles around a gold one.'); }
    });
  };
  return () => stop?.();
};
