// node test_sampler.js : checks sampler.js against full enumeration and tests fairness with a chi-square count.
const S = require("./sampler.js");
const assert = require("assert");
function* perms(a, k = 0) {
  if (k === a.length) { yield a; return; }
  for (let i = k; i < a.length; i++) { [a[k], a[i]] = [a[i], a[k]]; yield* perms(a, k + 1); [a[k], a[i]] = [a[i], a[k]]; }
}
// 1. count() equals brute force for every party of at most 8 people
for (let n = 0; n <= 4; n++) for (let s = 0; 2 * n + s <= 8; s++) {
  let c2 = 0n, c3 = 0n;
  for (const p of perms([...Array(2 * n + s).keys()])) { if (S.isLegal(p, n, false)) c2++; if (S.isLegal(p, n, true)) c3++; }
  assert.strictEqual(S.count(n, s, false), c2); assert.strictEqual(S.count(n, s, true), c3);
}
console.log("PASS count() = brute force for all parties of up to 8 people");
// 1b. countHouseholds() equals brute force for every way to split up to 7 people into households
function* parts(n, top) { if (!n) yield []; for (let k = Math.min(n, top); k; k--) for (const r of parts(n - k, k)) yield [k, ...r]; }
let np = 0;
for (let n = 1; n <= 7; n++) for (const sizes of parts(n, n)) {
  const home = sizes.flatMap((k, h) => Array(k).fill(h)); let c = 0n; np++;
  for (const p of perms([...home.keys()])) if (p.every((j, i) => home[j] !== home[i] && p[j] !== i)) c++;
  assert.strictEqual(S.countHouseholds(sizes), c);
}
assert.strictEqual(S.countHouseholds([2, 2, 2, 2, 1]), S.count(4, 1, false));
console.log(`PASS countHouseholds() = brute force for all ${np} household patterns of up to 7 people`);
// 2. OEIS values
const A = [0n, 2n, 48n, 2652n, 251328n, 34213080n, 6362490816n], B = [0n, 0n, 32n, 1200n, 126720n, 17862400n, 3403153920n];
A.forEach((v, i) => assert.strictEqual(S.count(i + 1, 0, false), v)); B.forEach((v, i) => assert.strictEqual(S.count(i + 1, 0, true), v));
console.log("PASS count() = the 7 + 7 values printed in the OEIS");
// 2b. patternKey(): list every legal draw for up to 5 couples and count the different patterns
function* legalDraws(n, m, d = [], used = 0) {
  const i = d.length;
  if (i === 2 * n) { yield d; return; }
  for (let j = 0; j < 2 * n; j++) {
    if (used >> j & 1 || j === i || j === (i ^ 1) || (j < i && d[j] === i) || (m && i & 1 && d[i - 1] === (j ^ 1))) continue;
    d.push(j); yield* legalDraws(n, m, d, used | 1 << j); d.pop();
  }
}
for (const [m, want] of [[false, [0, 1, 4, 14, 87]], [true, [0, 0, 2, 6, 42]]]) want.forEach((w, i) => {
  const keys = new Set(); let c = 0n;
  for (const d of legalDraws(i + 1, m)) { c++; keys.add(S.patternKey(d, i + 1)); }
  assert.strictEqual(c, S.count(i + 1, 0, m)); assert.strictEqual(keys.size, w);
});
console.log("PASS patternKey(): 0, 1, 4, 14, 87 patterns for 1..5 couples; 0, 0, 2, 6, 42 with the mirror rule");
for (const [n, list] of Object.entries(require("../data.json").patterns.gallery)) for (const g of list) assert.strictEqual(S.patternKey(g.draw, +n), g.key);
console.log("PASS patternKey() gives the keys stored in data.json");
// 3. fairness: 3 couples, both rule sets
for (const [n, s, m] of [[2, 0, false], [3, 0, false], [3, 0, true], [2, 2, true]]) {
  const L = Number(S.count(n, s, m)), T = 700 * L, seen = new Map(); let tries = 0;
  for (let i = 0; i < T; i++) { const r = S.draw(n, s, m); tries += r.tries; const k = r.draw.join(); seen.set(k, (seen.get(k) || 0) + 1); }
  let chi = 0; for (const v of seen.values()) chi += (v - 700) ** 2 / 700;
  const df = L - 1, z = (chi - df) / Math.sqrt(2 * df);
  assert(seen.size === L && Math.abs(z) < 5);
  console.log(`PASS ${n} couples + ${s} singles, mirror rule ${m}: all ${L} legal draws seen, chi2=${chi.toFixed(1)} on ${df} d.f., tries/draw=${(tries / T).toFixed(2)} (theory ${S.averageTries(n, s, m).toFixed(2)})`);
}
{ const sizes = [3, 2, 1], L = Number(S.countHouseholds(sizes)), T = 1000 * L, seen = new Map();
  for (let i = 0; i < T; i++) { const k = S.drawHouseholds(sizes).draw.join(); seen.set(k, (seen.get(k) || 0) + 1); }
  let chi = 0; for (const v of seen.values()) chi += (v - 1000) ** 2 / 1000;
  assert(seen.size === L && Math.abs(chi - L + 1) / Math.sqrt(2 * (L - 1)) < 5);
  console.log(`PASS households ${sizes}: all ${L} legal draws seen, chi2=${chi.toFixed(1)} on ${L - 1} d.f.`); }
// 4. speed at 15 couples
let t = Date.now(), k = 0; for (let i = 0; i < 500; i++) k += S.draw(15, 0, true).tries;
console.log(`15 couples, mirror rule: ${(k / 500).toFixed(2)} tries per draw on average (theory ${S.averageTries(15, 0, true).toFixed(2)}), ${((Date.now() - t) / 500).toFixed(2)} ms per draw`);
console.log("impossible parties:", [[1, 0], [0, 2], [1, 1], [2, 0], [2, 1]].map(([n, s]) => `${n}c+${s}s:${S.draw(n, s, true) === null}`).join(" "));
