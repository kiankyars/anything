/* Secret Santa for couples (and single guests): exact counts and an exactly fair draw.
 * Plain JavaScript, no dependencies; works in a web page (window.SecretSanta) and in Node (require).
 *
 * People are numbered 0 .. 2n+s-1.  Couple c is {2c, 2c+1}; the last s people are single.
 * draw[i] = j means "person i gives to person j".
 *
 * Rules: 1 nobody draws themselves or their partner;
 *        2 no swaps: if A draws B then B does not draw A;
 *        3 (optional) no mirror couples: if A draws B then A's partner does not draw B's partner.
 *
 * Why draw() is fair: every shuffle is equally likely on every try and we keep the first legal one,
 * so each of the L legal draws has the same chance, (1/N!) / (L/N!) = 1/L.
 *
 * Main calls:  count(couples, singles, mirrorRule) -> BigInt;   averageTries(couples, singles, mirrorRule);
 *              draw(couples, singles, mirrorRule, {onTry: (draw, problems, tryNumber) => ...}) -> {draw, tries} or null.
 *              patternKey(draw, couples) -> text; equal texts <=> same pattern (names and partners exchanged at will).
 * Bonus for bigger households (rules 1 and 2 only):  countHouseholds([4, 2, 2, 1]),  drawHouseholds([4, 2, 2, 1]).
 */
(function (root) {
  "use strict";

  function partner(i, couples) { return i < 2 * couples ? i ^ 1 : -1; }

  // ---------- randomness: whole numbers 0..m-1, all equally likely (no modulo bias)
  function defaultRandom32() {
    var c = root.crypto || (typeof require === "function" ? require("crypto").webcrypto : null);
    if (!defaultRandom32.buf || defaultRandom32.pos >= defaultRandom32.buf.length) {
      defaultRandom32.buf = new Uint32Array(1024);
      c.getRandomValues(defaultRandom32.buf);
      defaultRandom32.pos = 0;
    }
    return defaultRandom32.buf[defaultRandom32.pos++];
  }
  function below(m, random32) {
    var limit = 4294967296 - (4294967296 % m), r;
    do { r = random32(); } while (r >= limit);
    return r % m;
  }
  // Fisher-Yates: all N! orders equally likely
  function shuffle(N, random32) {
    var a = [], i, j, t;
    for (i = 0; i < N; i++) a.push(i);
    for (i = N - 1; i > 0; i--) { j = below(i + 1, random32); t = a[i]; a[i] = a[j]; a[j] = t; }
    return a;
  }

  // ---------- which rules does a draw break?  (empty list = legal)
  function problems(draw, couples, mirrorRule) {
    var out = [], i, j, p, q;
    for (i = 0; i < draw.length; i++) {
      j = draw[i]; p = partner(i, couples);
      if (j === i) out.push({ rule: "self", people: [i] });
      else if (j === p) out.push({ rule: "partner", people: [i, j] });
      else if (draw[j] === i) { if (i < j) out.push({ rule: "swap", people: [i, j] }); }
      if (mirrorRule && p > i && j !== i && j !== p) {
        q = partner(j, couples);
        if (q >= 0 && draw[p] === q) out.push({ rule: "mirror", people: [i, p, j, q] });
      }
    }
    return out;
  }
  function isLegal(draw, couples, mirrorRule) { return problems(draw, couples, mirrorRule).length === 0; }

  // ---------- which pattern is it?  Forget the names: walk from a person to the receiver and to the partner, write down the
  // order of discovery, keep the smallest text over all starting people of each linked group.  (Up to 36 people.)
  function walk(draw, first, couples) {
    var order = [first], seen = {}, i, steps;
    seen[first] = 0;
    function visit(z) { if (z >= 0 && !(z in seen)) { seen[z] = order.length; order.push(z); } }
    for (i = 0; i < order.length; i++) { visit(draw[order[i]]); visit(partner(order[i], couples)); }
    steps = order.map(function (y) {
      var p = partner(y, couples);
      return seen[draw[y]].toString(36) + (p < 0 ? "-" : seen[p].toString(36));
    });
    return { order: order, text: steps.join("") };
  }
  function patternKey(draw, couples) {
    var done = {}, parts = [], i;
    for (i = 0; i < draw.length; i++) if (!done[i]) {
      parts.push(walk(draw, i, couples).order.map(function (x) { done[x] = true; return walk(draw, x, couples).text; }).sort()[0]);
    }
    return parts.sort().join("|");
  }

  // ---------- exact number of legal draws, as a BigInt (same formula as formula.py)
  function mul(a, b) {
    var r = new Array(a.length + b.length - 1).fill(0n), i, j;
    for (i = 0; i < a.length; i++) if (a[i]) for (j = 0; j < b.length; j++) r[i + j] += a[i] * b[j];
    return r;
  }
  function add(a, b, k) {
    var r = new Array(Math.max(a.length, b.length)).fill(0n), i;
    for (i = 0; i < a.length; i++) r[i] += a[i];
    for (i = 0; i < b.length; i++) r[i] += k * b[i];
    return r;
  }
  function binomial(n, k) {
    var r = 1n, i;
    for (i = 0; i < k; i++) r = r * BigInt(n - i) / BigInt(i + 1);
    return r;
  }
  function factorial(n) { var r = 1n, i; for (i = 2; i <= n; i++) r *= BigInt(i); return r; }
  function mirrorPolys(n) {
    var K = [[1n]], k, b, c, r;
    for (k = 0; k < n; k++) {
      b = BigInt(k); r = mul([-4n * b], K[k]);
      if (k >= 1) {
        r = add(r, K[k - 1], -4n * b * (b - 1n));
        r = add(r, mul([-2n, 8n, -4n], K[k - 1]), b);
      }
      if (k >= 2) r = add(r, mul([-16n, 32n, -4n], K[k - 2]), b * (b - 1n));
      if (k >= 3) { c = b * (b - 1n) * (b - 2n); r = add(r, mul([-24n, 32n], K[k - 3]), c); }
      K.push(r);
    }
    return K;
  }
  function count(couples, singles, mirrorRule) {
    var n = couples, s = singles || 0, k, i, m, j;
    var sub = [1n, 0n];
    while (sub.length < 2 * n + s + 3) sub.push(BigInt(sub.length - 1) * (sub[sub.length - 1] + sub[sub.length - 2]));
    var He = [[1n], [0n, 1n]];
    for (k = 1; k <= 2 * n + s; k++) He.push(add([0n].concat(He[k]), He[k - 1], -BigInt(k)));
    var K = mirrorRule ? mirrorPolys(n) : [[1n]];
    var total = [0n];
    for (k = 0; k < K.length; k++) {
      var shifted = [0n];
      for (j = K[k].length - 1; j >= 0; j--) shifted = add(mul(shifted, [1n, 1n]), [K[k][j]], 1n);
      var inner = [0n];
      for (i = 0; i <= n - k; i++) {
        inner = add(inner, new Array(i).fill(0n).concat(He[s + 2 * (n - k - i)]), binomial(n - k, i) * (-2n) ** BigInt(i));
      }
      total = add(total, mul(shifted, inner), binomial(n, k));
    }
    var sum = 0n;
    for (m = 0; m < total.length; m++) sum += total[m] * sub[m];
    return sum;
  }
  // average number of tries = N! / legal  (Infinity if no legal draw exists)
  function averageTries(couples, singles, mirrorRule) {
    var L = count(couples, singles, mirrorRule);
    if (L === 0n) return Infinity;
    return Number(factorial(2 * couples + (singles || 0)) * 1000000000n / L) / 1e9;
  }

  // ---------- the fair draw: shuffle until legal.  Returns null if the party is impossible.
  function draw(couples, singles, mirrorRule, options) {
    options = options || {};
    var random32 = options.random32 || defaultRandom32, onTry = options.onTry;
    var N = 2 * couples + (singles || 0), tries = 0, d, bad;
    if (N === 0 || count(couples, singles, mirrorRule) === 0n) return null;
    for (;;) {
      d = shuffle(N, random32); tries++;
      bad = problems(d, couples, mirrorRule);
      if (onTry) onTry(d, bad, tries);
      if (!bad.length) return { draw: d, tries: tries };
    }
  }

  // ---------- bonus: households of any size, e.g. [4, 2, 2, 1]; rules 1 (own household) and 2 (no swaps)
  function mul2(a, b) {                       // polynomials in two symbols, keys "i,j"
    var r = {}, p, q, k, x, y;
    for (p in a) for (q in b) {
      x = p.split(","); y = q.split(","); k = (+x[0] + +y[0]) + "," + (+x[1] + +y[1]);
      r[k] = (r[k] || 0n) + a[p] * b[q];
    }
    return r;
  }
  function pow2(a, m) { var r = { "0,0": 1n }; while (m-- > 0) r = mul2(r, a); return r; }
  function addTo(r, a, k) { for (var p in a) r[p] = (r[p] || 0n) + k * a[p]; }
  function householdPoly(k) {
    var out = {}, m, j, q, left, right;
    for (m = 0; m <= k; m++) {
      left = {}; right = {};
      for (j = 0; 2 * j <= m; j++)
        addTo(left, pow2({ "1,0": 1n, "0,1": -1n }, m - 2 * j), factorial(m) / (2n ** BigInt(j) * factorial(j) * factorial(m - 2 * j)));
      for (q = 0; q <= k - m; q++)
        addTo(right, pow2({ "0,1": 1n, "0,0": 1n }, k - m - q), (q % 2 ? -1n : 1n) * factorial(q) * binomial(k - m, q) ** 2n);
      addTo(out, mul2(left, right), binomial(k, m));
    }
    return out;
  }
  function countHouseholds(sizes) {
    var N = 0, total = { "0,0": 1n }, sub = [1n, 0n], He = [[1n], [0n, 1n]], k, p, x, sum = 0n;
    sizes.forEach(function (s) { N += s; total = mul2(total, householdPoly(s)); });
    while (sub.length < 2 * N + 3) sub.push(BigInt(sub.length - 1) * (sub[sub.length - 1] + sub[sub.length - 2]));
    for (k = 1; k <= N; k++) He.push(add([0n].concat(He[k]), He[k - 1], -BigInt(k)));
    for (p in total) {
      x = p.split(",");
      He[+x[0]].forEach(function (h, i) { sum += total[p] * h * sub[i + +x[1]]; });
    }
    return sum;
  }
  function drawHouseholds(sizes, options) {
    options = options || {};
    var home = [], random32 = options.random32 || defaultRandom32, tries = 0, d, i, bad;
    sizes.forEach(function (s, h) { for (var j = 0; j < s; j++) home.push(h); });
    if (!home.length || countHouseholds(sizes) === 0n) return null;
    for (;;) {
      d = shuffle(home.length, random32); tries++;
      bad = [];
      for (i = 0; i < d.length; i++) {
        if (home[d[i]] === home[i]) bad.push({ rule: d[i] === i ? "self" : "household", people: [i, d[i]] });
        else if (d[d[i]] === i && i < d[i]) bad.push({ rule: "swap", people: [i, d[i]] });
      }
      if (options.onTry) options.onTry(d, bad, tries);
      if (!bad.length) return { draw: d, tries: tries };
    }
  }

  var api = { countHouseholds: countHouseholds, drawHouseholds: drawHouseholds,
               count: count, factorial: factorial, averageTries: averageTries, partner: partner,
              problems: problems, isLegal: isLegal, shuffle: shuffle, draw: draw, patternKey: patternKey };
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  root.SecretSanta = api;
})(typeof globalThis !== "undefined" ? globalThis : this);
