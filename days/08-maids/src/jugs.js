// jugs.js -- tiny exact solver for the browser (no dependencies). Jug 0 is the jug that starts with all the milk.
// Jugs 1.. of equal capacity are interchangeable. Fast enough for a phone: 8 jugs, 8 pints = at most a few thousand arrangements.
function pour(state, caps, from, to) {                    // returns the new state, or null if nothing would move
  const m = Math.min(state[from], caps[to] - state[to]);
  if (from === to || m <= 0) return null;
  const s = state.slice(); s[from] -= m; s[to] += m; return s;
}
function tidy(state, caps) {                              // equal jugs (not jug 0) sorted: fullest first
  const s = state.slice();
  for (let i = 2; i < s.length; i++) for (let j = i; j > 1; j--) {
    let p = j - 1; while (p > 0 && caps[p] !== caps[j]) p--;      // previous jug of the same size
    if (p > 0 && s[p] < s[j]) { const t = s[p]; s[p] = s[j]; s[j] = t; } }
  return s;
}
function explore(caps, start) {                           // fewest pours from start to every arrangement
  const first = tidy(start, caps), dist = new Map([[first.join(), 0]]), from = new Map(), queue = [first];
  for (let h = 0; h < queue.length; h++) {
    const s = queue[h], d = dist.get(s.join());
    for (let i = 0; i < caps.length; i++) if (s[i]) for (let j = 0; j < caps.length; j++) {
      const t = pour(s, caps, i, j); if (!t) continue;
      const u = tidy(t, caps), k = u.join();
      if (!dist.has(k)) { dist.set(k, d + 1); from.set(k, s.join()); queue.push(u); }
    }
  }
  return { dist, from, last: queue[queue.length - 1], count: queue.length };
}
// hardest puzzle for a given set of jugs: {best, goal, arrangements}
function hardest(caps) {
  const start = caps.map((c, i) => (i ? 0 : c)), e = explore(caps, start);
  return { best: e.dist.get(e.last.join()), goal: e.last, arrangements: e.count };
}
// pours still needed from any state, and one best next pour [from, to]  (null if the goal is out of reach from here)
function hint(caps, state, goal) {
  const g = tidy(goal, caps).join(), here = tidy(state, caps).join(), e = explore(caps, state), left = e.dist.get(g);
  if (left === undefined) return null;
  if (left === 0) return { left: 0, next: null };
  let k = g; while (e.from.get(k) !== here) k = e.from.get(k);                 // walk back to the first step
  for (let i = 0; i < caps.length; i++) for (let j = 0; j < caps.length; j++) {
    const t = pour(state, caps, i, j); if (t && tidy(t, caps).join() === k) return { left, next: [i, j] };
  }
}
if (typeof module !== "undefined") module.exports = { pour, tidy, explore, hardest, hint };
