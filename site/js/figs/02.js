// Where the 5/2 comes from: 1000 real draws for 200 couples, and a tally of what goes wrong in them.
Figs['02'] = (fig, data, { reduced, loop }) => {
  const N = 400, ALL = 1000, names = Array.from({ length: N }, (_, i) => i), svg = fig.querySelector('svg'), out = {}; let stop = null, n;
  for (const t of fig.querySelectorAll('[data-n]')) out[t.dataset.n] = t;
  // guest a gets the name names[a]; a and a ^ 1 are partners. A swap is any two guests who draw each other.
  const draw = () => {
    for (let i = N - 1; i > 0; i--) { const j = Math.floor(Math.random() * (i + 1)), t = names[i]; names[i] = names[j]; names[j] = t; }
    let own = 0, mate = 0, swap = 0; for (let a = 0; a < N; a++) { const b = names[a]; if (b === a) own++; if (b === (a ^ 1)) mate++; if (a < b && names[b] === a) swap++; }
    n.draws++; n.own += own; n.mate += mate; n.swap += swap; if (!(own + mate + swap)) n.none++;
  };
  const show = () => { out.own.textContent = n.own; out.mate.textContent = n.mate; out.swap.textContent = n.swap; out.sum.textContent = n.own + n.mate + n.swap; out.none.textContent = `${n.none} in ${n.draws}`; out.how.textContent = `accidents in ${n.draws} draw${n.draws > 1 ? 's' : ''}`; };
  const upTo = k => { while (n.draws < k) draw(); show(); };
  const end = () => { stop?.(); stop = null; svg.setAttribute('aria-label', `In ${ALL} draws, ${n.own} guests got their own name, ${n.mate} got their partner, and ${n.swap} times two guests got each other. ${n.none} draws had no accident.`); };
  fig.querySelector('button').addEventListener('click', () => {
    if (stop) return; n = { draws: 0, own: 0, mate: 0, swap: 0, none: 0 }; if (reduced) { upTo(ALL); end(); return; }
    stop = loop(t => { const p = Math.min(1, t / 2.4); upTo(Math.max(1, Math.round(ALL * p * p * (3 - 2 * p)))); if (p === 1) end(); });
  });
  return () => stop?.();
};
