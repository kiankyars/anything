// The box of 45 primes: a tap lights the bricks that multiply to the first hen of another trio. Every hen shown comes from data.json.
Figs['03'] = (fig, data, kit) => {
  const r = data.geometric.ratio1093, svg = fig.querySelector('svg'), [sum, who] = svg.querySelectorAll(':scope > text'), hen = svg.querySelector('.hen'), [more, last] = fig.querySelectorAll('button');
  const bricks = [...svg.querySelectorAll('.bricks g')].map(e => ({ e, p: BigInt(e.textContent) })), told = kit.el('span', { 'aria-live': 'polite', style: 'position:absolute;width:1px;height:1px;overflow:hidden;clip-path:inset(50%)' });
  const small = r.w_up_to_1e12.map(BigInt), dice = r.random_examples_prime_indices.map(ix => ix.reduce((w, i) => w * BigInt(r.allowed_primes[i]), 1n)), end = BigInt(r.largest_w);
  const first = 'first hen of the smallest trio'; let taps = 0, timers = []; svg.style.overflow = 'visible';   // room for the hop
  const show = (w, text) => {
    timers.forEach(clearTimeout); timers = []; const lit = bricks.filter(b => w % b.p === 0n), digits = String(w).length;
    // a ripple through the box, row by row; then the hen hops
    bricks.forEach(({ e, p }, i) => { const turn = () => e.classList.toggle('on', w % p === 0n); if (kit.reduced) turn(); else timers.push(setTimeout(turn, i * 10)); });
    if (!kit.reduced) timers.push(setTimeout(() => hen.animate?.([{ transform: 'none' }, { transform: 'translateY(-2px)' }, { transform: 'none' }], { duration: 260, easing: 'ease-out' }), 420));
    sum.style.fontSize = '20px'; sum.textContent = `${lit.map(b => kit.fmt(b.p)).join(' × ')} = ${kit.fmt(w)}`; if (sum.getComputedTextLength() > 286) sum.style.fontSize = '17px';
    if (lit.length > 4 || sum.getComputedTextLength() > 286) { sum.style.fontSize = '20px'; sum.textContent = `${lit.length} bricks, ${digits} digits`; }
    who.textContent = text; last.setAttribute('aria-pressed', w === end); told.textContent = `${sum.textContent}, ${text}`; svg.setAttribute('aria-label', `The box with 45 bricks. Gold: ${lit.length} of them. ${told.textContent}.`);
  };
  // in turn: the next smallest first hen, and one that was picked by dice from all trios
  more.onclick = () => { const k = taps++ >> 1, j = (k + 1) % small.length; if (taps % 2) show(small[j], j ? `first hen of trio number ${j + 1}` : first); else show(dice[k % dice.length], 'first hen of a trio picked by dice'); };
  last.onclick = () => last.getAttribute('aria-pressed') === 'true' ? show(small[0], first) : show(end, 'first hen of the last trio. Six do not fit.');
  last.setAttribute('aria-pressed', 'false'); fig.append(told);
  return () => timers.forEach(clearTimeout);
};
