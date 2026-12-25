// Three French hens: Poulet numbers sit on a perch at their true places. Walk along three at a time: are the two gaps ever equal?
{
// ---- data: everything this toy reads from data.json passes through read(), so a new layout is a change here only ----
const read = d => {
  const c = d.consecutive, g = d.geometric, r1 = g.ratio1093, r3 = g.ratio3511;
  const geo = (r, u) => r.w_up_to_1e12.map(w => { const a = BigInt(w); return { hens: [a, a * u, a * u * u], u }; });
  return {
    near: c.closest_calls.map(t => ({ hens: t.triple.map(BigInt), off: t.mismatch })),   // close calls: three hens in a row whose two gaps almost agree
    limit: BigInt(c.checked_below), count: c.poulet_numbers, none: c.balanced_triples === 0,   // all hens below `limit` were looked at, and no three in a row sit evenly
    geo: [...geo(r1, 1093n), ...geo(r3, 3511n)].sort((x, y) => x.hens[0] < y.hens[0] ? -1 : 1),   // trios w, uw, u²w of hens with u = 1093 or 3511 and w below 10^12
    total: r1.total, digits: r1.largest_c_digits, largest: BigInt(r1.largest_w),   // how many trios w, 1093w, 1093²w exist; the largest w
    counts: d['poulet_count_below_10^k'],                                          // how many hens lie below 10^k (OEIS A055550)
    fac: r1['factorisation_2^1092-1'].map(([p, e]) => [BigInt(p), e]), orders: r1.orders, certs: g.pocklington_certificates };   // for the check
};
// ---- all 750 Poulet numbers below 10,000,000 (OEIS A001567; its b-file is R. G. E. Pinch's list): half of each gap, in base 36 ----
const LIST = '4q 32 16 6e 3x 4r 2g 1z 5t 3a 1o 6c ai 4o 1 4b au fu iu 52 28 5z ir 4i a0 ks d2 3 39 73 gx 1u c0 rs 8 h3 16d 58 x4 1dq au ao 7c 2o 6 la ow 5e 1qy gc 8o fr 1hl yi bo 10u 10a u8 19k 17 r7 h2 fc 2u 136 1ug oq 9o 20i 128 4m pc og fe 2u uf 3h 154 2r6 1dc z6 2bk 11s 250 ot 157 1f0 g 8w 2ji 4oi lt 195 1d6 a4 1h4 2w wg 2u0 1ki 27w 2di 5m 280 p0 10 31u 104 pw 1iy 13i 6q 1k0 d6 10c 1c0 k0 1uc 32w 3es 12c 8w 1g7 l0 2ez la 26f 46 1ei 1r z6 sk la y0 dc 1p4 1o5 1x 7vi 1d6 22c 3ka gq 2h0 d0 2kk 3pc 3lg 7yt 18j 223 11x xc 3c0 4v9 fr 1bs 397 33s 209 20 13g 21 2od 206 4xl 1rx 1zq ts fi 1fe 2m 760 g8 bd 4op 1nk 186 776 1bw 2tg 4a0 46 242 r4 25e ca 5xi 2xc 22w 28s 15u 3no 2jo 1yo 2eq 19e i2 ci 2i0 q y 1sc y3 2sl ch 17j 1pu 8m0 bi 410 5k u 2mg 3no 18l er bu uw 12g 3l0 4hf 2n 6my 59i 6se 2q4 2da 2me 96 136 25i 20i 50 7ui ri qx 8c3 6ny 4t 6tr 6h0 a26 2io 5ho 2pi 4oq tg 1mc l9 3h9 6oi l3 5x bk 3yy 3gk 3ma 5o 3r9 c3 47u xu 116 776 1r0 2k0 pu 1l6 2pf 239 46c 9j6 ju 4wk f7k 1zq ae 8v8 kt 68f 3il 1of 7ch 2w1 9au 2i 66o 7x6 18x 9h 8ap 5bo 2yq 6fp tx i9 yu 37i 40 24 4w0 1qc 1m8 2mi 2nu 5l o9 4bi 370 m9 133 50 82 13g 4n3 7qf 3s0 1vu 9dy 2s8 1tc 8zc dge 4m4 820 366 4e0 1vk 414 3d0 720 b2c 2zc q2 1i2 455 b3 1jc 2gu xu 7i 6ii 7e0 63c 1uc 479 fr 8 b54 c60 6si 2ii g0 3qx 1m9 a8u gcs 1lw 1du 1ji 4h6 4xa 3k 2ui 508 318 x2 70s 3w 12w 25s 42o 109 896 2rd 7m8 80 b00 xk 1tm 5xc 1mg ri 398 1yn 3od 55c 8wu ej0 a3y 22s 5hg el 87f ccq 1fc 4ks 1qo zi 19g 5tg 14m 28i pd2 2e4 2gu kh 3d7 qc 832 4m 83o dac 5uu 11i 96i 1k jx 3k1 6gi 2lr 4va 1rh 55f 6dl f7i 52i qg 6rk 3mi 4m6 7ec 1ii 3n9 8sc a5 3u7 ct1 azk 3do ku 5i0 6gf 1m3 8f9 3jf 82u 7m6 5zc 22e eda lc 3w9 vci 7h0 l9 322 6oy 2wg 1p4 67 9gn 57s 5zc 2io dp5 q8v 1bo 9mi ge 51y 94q jom 350 5n0 i9i 7ma 3k8 370 5xo dki 59i r20 51i 1yc 7vr izr 7d0 3m0 4gc 4xc btc 1bo 3tu 5u9 1hf jdo vu bc ae8 2os 80i 7oy bow l8r 7tl 9si ao q0 35o gwf io3 28z 48v 8ho s0 3lq 8h2 ccw hoi e1c 7pi 4xu 5uo 3ei 2ui kp0 equ 8bc 2xi arr j3 1mc 8i 37o 6q0 3f0 210 359 69 1sc k9z 3hf cf3 5s7 1bi 3n0 1x0 htc e1q me 5pk 9pk 60 zg 4fi 2ci lvi 26r 109 52i 4ti a6i fqw ivw 8yk 80k 4s4 9h9 2yj 78 diu 1y6 5xw 2c4 3pg 5o2 5u0 3j0 cpi f6c 3ro k00 9i0 2zc ez6 kwx 555 i2d ixl 8i 370 jb0 8oc 21o od6 1p9 511 1rk 7du 9di 24o 8ys 5c4 304 j0 co 30 2ea 4vs 8y4 c3o 1gi 7z3 6ef 6ui 728 xu1 p0i u8x 418 17y ago slu c6 5ww bma 35r iv9 1gc awi 6yu 9xr fez 1co 6ra 3 9yl 3io 3jo 8ss 1gw8 bm0 370 6hw d4 9zo 5fx 8po 40l 46 15ku r6 4oi 9o a9c 2fe kw4 19o ami 16c6 71f 741 bx8 m6 d4q gws 1v0 28o 28k oid 16zr 6ti 8y2 21s yo jwr f39 160 o giu b9i 8hi 30o fq0 fzl hp 71k 5nc 2gc 8lw 1kv sel rs0 1526 23u 1v3 27x o5i 8i 290 mr 6wf pui 75c rr6 57n 46p p46 5h8 c34 vq 2fa 3xq 2jq 2d2 1ni 44r 8gf 9qu 4si upa dr iyq rrx 9x3 q7r fx2 59g fa0 br6 1co 5l0 1b6 109 1cr 8ci 9u0 kpe c8m 1z6 hbc gba 72e b2c aku 6yk 4fg t1f';
const HENS = (() => { let v = 1; return LIST.split(' ').map(s => v += 2 * parseInt(s, 36)); })();

// ---- arithmetic with big whole numbers ----
const pow = (b, e, m) => { let r = 1n; for (b %= m; e > 0n; e >>= 1n, b = b * b % m) if (e & 1n) r = r * b % m; return r; };
const BASES = [2n, 3n, 5n, 7n, 11n, 13n, 17n, 19n, 23n, 29n, 31n, 37n, 41n];
const isPrime = n => {             // Miller-Rabin with these 13 bases never errs below 3.3·10^24
  if (n < 2n) return false; for (const p of BASES) if (n % p === 0n) return n === p;
  let d = n - 1n, s = 0; while (!(d & 1n)) { d >>= 1n; s++; }
  next: for (const a of BASES) { let x = pow(a, d, n); if (x === 1n || x === n - 1n) continue; for (let i = 1; i < s; i++) { x = x * x % n; if (x === n - 1n) continue next; } return false; }
  return true;
};
const gcd = (a, b) => { while (b) [a, b] = [b, a % b]; return a; };
const rho = async (n, wait) => {   // one factor of a composite n by Pollard's rho method, in slices so that the page stays smooth
  for (let c = 1n; ; c++) { let x = 2n, y = 2n, d = 1n;
    for (let k = 1; d === 1n; k++) { x = (x * x + c) % n; y = (y * y + c) % n; y = (y * y + c) % n; d = gcd(x > y ? x - y : y - x, n); if (k % 400 === 0) await wait(0); }
    if (d !== n) return d; }
};
const factor = async (n, wait) => {
  const out = []; for (let p = 2n; p < 1000n && p * p <= n; p += p > 2n ? 2n : 1n) while (n % p === 0n) { out.push(p); n /= p; }
  const split = async m => { if (m === 1n) return; if (isPrime(m)) { out.push(m); return; } const d = await rho(m, wait); await split(d); await split(m / d); };
  await split(n); return out.sort((a, b) => a < b ? -1 : 1);
};
const SUP = '⁰¹²³⁴⁵⁶⁷⁸⁹', fmt = v => Kit.fmt(String(v));
const product = fs => { const m = new Map(); for (const p of fs) m.set(p, (m.get(p) || 0) + 1); return [...m].map(([p, k]) => fmt(p) + (k > 1 ? String(k).replace(/\d/g, c => SUP[c]) : '')).join(' × '); };

// ---- pictures: an 11 x 10 stitched hen in three coats (white, ginger, blue), a gold one for the highlight, and an egg ----
const HEN = ['.......RR..', '......RRR..', 'WW...WWWW..', 'WWW..WKWWOO', 'WWW..WWWWR.', 'WWWWWWWWWR.', 'WWWIIIWWW..', '.WWWIIWWW..', '..WWWWWW...', '...O..O....'];
const COATS = [{}, { W: '#e8762d', I: '#7a4a2b', O: '#f3b52f' }, { W: '#cde6ef', I: '#2c6c9e' }, { W: '#f3b52f', I: '#e8762d', O: '#c4122f' }];
const EGG = ['.WW.', 'WWWW', 'WWWW', 'WWWW', '.WW.'];

Toys['03'] = (root, data, kit) => {
  const { C, el, button, btns, canvas, loop, wait, sound, reduced } = kit, D = read(data), H = HENS.map(BigInt), last = H.length - 3, now = () => performance.now();
  const gaps3 = (a, b, c) => [Number(b - a), Number(c - b)];
  // trios of our own list whose two gaps differ by less than in every trio before them (the same measure as in the data and on the page)
  const records = []; let evenOwn = 0; for (let i = 0, best = Infinity; i <= last; i++) { const [g1, g2] = gaps3(H[i], H[i + 1], H[i + 2]), off = Math.abs(g1 - g2); if (!off) evenOwn++; if (off < best) { best = off; records.push(i); } }
  const far = D.near.filter(t => t.hens[0] > H[last + 2]);
  // the walk: slowly through the first trios, quickly to trio 40, then to the closest call of our own list, then two close calls far along the perch
  const plan = [];
  for (let i = 1; i <= 39; i++) plan.push({ v: { i }, kind: 'slide', dur: i < 4 ? 800 : i < 10 ? 480 : i < 18 ? 260 : 110, rest: records.includes(i) ? 1300 : i < 4 ? 650 : i < 10 ? 180 : 0 });
  for (const i of records) if (i > 39) plan.push({ v: { i }, kind: 'drop', dur: 900, rest: 1300 });
  for (const t of far.slice(0, 2)) plan.push({ v: { t }, kind: 'drop', dur: 900, rest: 1300 });

  let view = { i: 0 }, anim = null, party = 0, hop = 0, bob = null, dirty = true, run = 0, job = 0, tune = false, mode = 0;   // mode 0: the perch counts by adding, 1: by multiplying
  const say = el('p', { class: 'say', 'aria-live': 'polite' }), out = el('p', { 'aria-live': 'polite' });
  const big3 = Math.max(...[...far, ...D.geo].map(t => String(t.hens[2]).length), 0) > 15, rows = big3 ? 3 : 2;
  const lg = x => { const t = String(x); return t.length + Math.log10(Number('0.' + t.slice(0, 15))); };   // log10 of a big whole number
  const stitch = w => Math.max(3, Math.min(7, Math.round(w / 72))), top = rows * 17 + 6;
  // what a view looks like at rest: which birds, the window of the number line, and the two gaps (or none)
  const poseOf = v => {
    if (v.g != null) { const t = D.geo[v.g], b = t.hens; return { birds: b.map((x, j) => ({ v: x, coat: j, row: j % 2, u: lg(x) - lg(b[0]) })), base: b[0], lo: 0, hi: lg(b[2]) - lg(b[0]), gaps: [Number(t.u), Number(t.u)], even: true, times: true }; }
    if (v.lone != null) return { birds: [{ v: v.lone, coat: 3, egg: v.egg }], base: v.lone, lo: -1, hi: 1, gaps: null, verdict: v.verdict };
    if (v.mine != null) { const b = v.birds; return { birds: b.map(x => x === v.mine ? { v: x, coat: 3, egg: v.egg } : { v: x, coat: H.indexOf(x) % 3 }), base: b[0], lo: 0, hi: Number(b[b.length - 1] - b[0]), gaps: null, verdict: v.verdict }; }
    const b = v.t ? v.t.hens : H.slice(v.i, v.i + 3), k = v.t ? 0 : v.i;
    return { birds: b.map((x, j) => ({ v: x, coat: x === v.gold ? 3 : (k + j) % 3, row: v.t ? j % 2 : (k + j) % 2 })), base: b[0], lo: 0, hi: Number(b[2] - b[0]), gaps: gaps3(...b), even: false };
  };
  const ease = t => t * t * (3 - 2 * t), mix = (a, b, t) => a + (b - a) * t;
  const frame = () => {            // the birds as they are this very moment
    const B = poseOf(view), at = p => p.birds.map(b => ({ ...b, u: b.u ?? Number(b.v - p.base), dy: 0, a: 1 }));
    if (!anim) return { ...B, birds: at(B), trio: B.gaps && at(B).map(b => b.u) };
    const t = Math.min(1, (now() - anim.t0) / anim.dur), e = ease(t), A = poseOf(anim.from);
    if (anim.kind === 'slide') {    // the camera pans along the perch: one hen walks off, the next one walks on
      const base = A.base < B.base ? A.base : B.base, sa = Number(A.base - base), sb = Number(B.base - base), seen = new Map();
      for (const b of [...A.birds, ...B.birds]) seen.set(b.v, { ...b, u: Number(b.v - base), dy: 0, a: 1 });
      return { birds: [...seen.values()], lo: mix(A.lo + sa, B.lo + sb, e), hi: mix(A.hi + sa, B.hi + sb, e), gaps: [mix(A.gaps[0], B.gaps[0], e), mix(A.gaps[1], B.gaps[1], e)], trio: B.birds.map(b => Number(b.v - base)) };
    }
    const first = t < .5, P = first ? A : B, k = first ? ease(t * 2) : 1 - ease(t * 2 - 1);   // fly up and away, then flutter down
    return { ...P, birds: at(P).map((b, j) => ({ ...b, dy: -k * (90 + 30 * j), a: 1 - k })), gaps: P.gaps && P.gaps.map(g => g * (1 - k)), shown: P.gaps, trio: P.gaps && at(P).map(b => b.u), fade: k };
  };
  let sprites = [], spriteKey = '';
  const paint = (g, w, h) => {
    const s = stitch(w), d = Math.min(3, devicePixelRatio || 1), feet = top + 10 * s, M = 6 * s + 2, F = frame(), T = now();
    if (spriteKey !== s + '/' + d) { spriteKey = s + '/' + d; sprites = COATS.map(c => Stitch.sprite(HEN, s * d, c)); sprites.egg = Stitch.sprite(EGG, s * d, { W: C.white }); sprites.gold = Stitch.sprite(EGG, s * d, { W: C.gold }); }
    for (let x = 0; x < w; x += s) Stitch.stitch(g, x, feet, s, Stitch.THREAD.N);      // the perch
    const X = u => M + (u - F.lo) / ((F.hi - F.lo) || 1) * (w - 2 * M), gold = F.gaps && F.even;
    // the two gaps, under the perch, in the same hues as the bars below
    if (F.trio) { const [a, b, c] = F.trio.map(X), y = feet + s + 7; g.globalAlpha = 1 - (F.fade || 0); g.lineWidth = 4; g.lineCap = 'butt';
      for (const [p, q, col] of [[a, b, gold ? C.gold : C.blue], [b, c, gold ? C.gold : C.orange]]) { g.strokeStyle = col; g.beginPath(); g.moveTo(p + 1, y); g.lineTo(q - 1, y); g.moveTo(p + 1, y - 5); g.lineTo(p + 1, y + 5); g.moveTo(q - 1, y - 5); g.lineTo(q - 1, y + 5); g.stroke(); }
      g.globalAlpha = 1; }
    // the birds, then their numbers in two (or three) rows so that the labels never sit on each other
    const placed = [], font = '600 13px "Schibsted Grotesk", system-ui, sans-serif'; g.font = font; g.textBaseline = 'alphabetic';
    F.birds.sort((p, q) => p.u - q.u).forEach((b, j, all) => {
      const x = X(b.u); if (x < -40 || x > w + 40) return;
      let dy = b.dy - (j ? 4 * s * Math.max(0, 1 - Math.abs(x - X(all[j - 1].u)) / (9 * s)) : 0); if (party && F.even && T - party < 4000) dy -= Math.max(0, Math.sin((T - party) / 260 - j * 1.1)) * 3 * s;
      if (bob && bob.v === b.v) dy -= Math.sin(Math.min(1, (T - bob.t0) / 380) * Math.PI) * 1.5 * s;
      if (hop && T - hop < 520 && !anim) dy -= Math.sin((T - hop) / 520 * Math.PI) * 2.5 * s;
      g.globalAlpha = b.a;
      if (b.egg) { const e = b.egg === 'prime' ? sprites.gold : sprites.egg; g.drawImage(e, x - 2 * s, feet - 5 * s + dy, 4 * s, 5 * s); }
      else g.drawImage(sprites[F.even ? 3 : b.coat], x - 5.5 * s, feet - 10 * s + dy, 11 * s, 10 * s);
      const text = fmt(b.v), tw = g.measureText(text).width, left = Math.max(2, Math.min(w - tw - 2, x - tw / 2));
      let row = b.row ?? j % 2; for (let r = 0; r < rows; r++) { const rr = (row + r) % rows; if (!placed.some(p => p.r === rr && left < p.R + 8 && left + tw + 8 > p.L)) { row = rr; break; } }
      placed.push({ r: row, L: left, R: left + tw, text, a: b.a, y: 14 + row * 17 + Math.min(0, b.dy * .3), col: b.coat === 3 || F.even ? C.gold : C.white });
      g.globalAlpha = 1;
    });
    g.lineWidth = 3; g.lineJoin = 'round'; g.strokeStyle = C.felt;     // the numbers go on top, with a thin edge of felt so that a hen never hides one
    for (const p of placed) { g.globalAlpha = p.a; g.strokeText(p.text, p.L, p.y); g.fillStyle = p.col; g.fillText(p.text, p.L, p.y); } g.globalAlpha = 1;
    if (F.verdict) { g.globalAlpha = 1 - (F.fade || 0); g.font = '700 22px "Schibsted Grotesk", system-ui, sans-serif'; g.textAlign = 'center'; g.fillStyle = F.verdict === 'Not a hen' ? C.white : C.gold; g.fillText(F.verdict, w / 2, feet + s + 52); g.textAlign = 'left'; g.globalAlpha = 1; }
    // two bars, one for each gap, side by side: equal bars mean evenly spaced hens
    if (F.gaps) { const [g1, g2] = F.gaps, top2 = feet + s + 22, bh = 17, room = w - 86, gm = Math.max(g1, g2, 1); g.font = '700 15px "Schibsted Grotesk", system-ui, sans-serif';
      [[g1, gold ? C.gold : C.blue], [g2, gold ? C.gold : C.orange]].forEach(([v, col], r) => { const y = top2 + r * (bh + 7), L = Math.max(2, v / gm * room);
        g.fillStyle = col; g.fillRect(0, y, L, bh); g.fillText((F.times ? '×' : '') + fmt(F.shown ? F.shown[r] : F.times ? v : 2 * Math.round(v / 2)), L + 8, y + bh - 3); });
      if (!gold && !anim && g1 !== g2) { const x = Math.min(g1, g2) / gm * room; g.strokeStyle = C.white; g.lineWidth = 2; g.setLineDash([3, 3]); g.beginPath(); g.moveTo(x, top2 - 4); g.lineTo(x, top2 + 2 * bh + 11); g.stroke(); g.setLineDash([]); } }
  };
  const pic = canvas(w => top + 11 * stitch(w) + 80, paint, 'Three hens on a perch at their true places on the number line. Under them, two bars compare the two gaps.');
  pic.el.style.touchAction = 'pan-y';

  // ---- moving: a slide to the next or previous trio, or a short flight to a trio far away ----
  const move = (to, kind = 'drop', dur = 900) => new Promise(done => { anim?.done(); anim = { from: view, kind, t0: now(), dur: reduced ? 1 : dur, done }; view = to; party = 0; tell(); });
  // with Sound on, the two gaps are plucked like two strings: the shorter gap gives the higher note, equal gaps give the same note
  const sing = () => { const P = poseOf(view), sn = tune && P.gaps && sound(); if (!sn) return; const [g1, g2] = P.gaps, t = sn.now + .02, f = g => Math.min(1320, 330 * Math.max(g1, g2) / g);
    if (P.even) [330, 415.3, 494, 660].forEach((q, j) => sn.bell(q, t + j * .13, .12)); else { sn.pluck(f(g1), t, .14, .45); sn.pluck(f(g2), t + .13, .14, .45); } };
  const tell = () => {
    const v = view; if (v.mine != null || v.lone != null) return; sing();
    if (v.g != null) { const t = D.geo[v.g], [a, b, c] = t.hens.map(fmt); say.replaceChildren(el('b', {}, 'Evenly spaced, by multiplying! '), `${a}\u00a0×\u00a0${t.u} =\u00a0${b}, and ×\u00a0${t.u} again =\u00a0${c}.`,
      v.g === 0 && D.total ? ` There are exactly ${fmt(D.total)} trios like this with ${t.u}${D.digits ? `; the biggest has ${D.digits} digits` : ''}.` : ''); return; }
    const [g1, g2] = poseOf(v).gaps, diff = Math.abs(g1 - g2), no = v.t ? 0 : v.i + 1, rec = v.t ? true : records.includes(v.i) && v.i > 0;
    const lead = no ? `Trio ${fmt(no)}: gaps ` : 'Gaps ';
    say.replaceChildren(...(g1 === g2 ? [el('b', {}, 'Evenly spaced!'), ` ${lead}${fmt(g1)} and ${fmt(g2)}.`]
      : [`${lead}${fmt(g1)} and ${fmt(g2)}, `, rec ? el('b', {}, `off by only ${fmt(diff)}.`) : `off by ${fmt(diff)}.`, rec ? (v.t ? ' A close call.' : ' Closest yet!') : '']));
  };
  const walkBtn = button('Walk', () => run % 2 ? stop() : walk(), 'gold');
  const stop = () => { if (run % 2) run++; walkBtn.textContent = 'Walk'; };
  const walk = async () => {
    const my = ++run; walkBtn.textContent = 'Stop'; out.replaceChildren();
    if (mode) {                     // multiplying: a parade of the trios w, uw, u²w, every one evenly spaced
      for (let g = view.g != null && view.g + 1 < D.geo.length ? view.g + 1 : 0; g < D.geo.length && my === run; g++) { await move({ g }, 'drop', 900); if (my !== run) return; party = reduced ? 0 : now(); await wait(1600); }
      if (my === run) stop(); return;
    }
    let k = plan.findIndex(p => p.v.i != null && view.i != null && p.v.i > view.i);
    if (k < 0) { await move({ i: 0 }, 'drop', 700); await wait(reduced ? 300 : 900); k = 0; }
    for (; k < plan.length && my === run; k++) { const p = plan[k]; await move(p.v, p.kind, p.dur); if (my !== run) return; if (p.rest > 1000 && !reduced) hop = now(); if (p.rest) await wait(reduced ? Math.max(p.rest, 900) : p.rest); }
    if (my !== run) return;
    const best = D.near.map(t => [Math.abs(Number(t.hens[2] - 2n * t.hens[1] + t.hens[0])), t.hens[0], t]).sort((x, y) => x[0] - y[0])[0];   // the data's closest call
    if (D.none && best && view.t !== best[2]) { const k = H.indexOf(best[1]); await move(k >= 0 && k <= last ? { i: k } : { t: best[2] }, 'drop', 900); if (my !== run) return; }   // fly back to it
    stop();
    if (D.none) say.replaceChildren(el('b', {}, 'Never evenly spaced'), ` below ${fmt(D.limit)} (all ${fmt(D.count)} hens checked).${best ? ` Closest call: off by ${fmt(best[0])}, at ${fmt(best[1])}.` : ''}`, el('b', {}, ' Now try Multiplying.'));
    else if (!evenOwn) say.append(' No three hens in a row below 10,000,000 sit evenly.');   // computed above from our own list
  };

  const cheer = () => { if (mode) party = reduced ? 0 : now(); };
  const step = dir => { stop(); out.replaceChildren();
    const end = () => { if (!anim && !reduced) hop = now(); };      // no hens further that way: these three hop on the spot
    if (mode) { const g = view.g != null ? view.g + dir : 0; if (g >= 0 && g < D.geo.length) move({ g }, 'drop', 600).then(cheer); else end(); return; }
    const i = view.i != null ? view.i + dir : view.at != null ? view.at : dir > 0 ? 0 : last;
    if (i < 0 || i > last) return end(); move({ i }, view.i != null ? 'slide' : 'drop', 380); };

  // tap the perch for the next trio, or drag it sideways to walk along
  let press = null;
  pic.el.addEventListener('pointerdown', e => { press = { x: e.clientX, moved: false }; });
  pic.el.addEventListener('pointermove', e => { if (!press) return; const dx = e.clientX - press.x; if (Math.abs(dx) > 34) { press.moved = true; press.x = e.clientX; step(dx < 0 ? 1 : -1); } });
  pic.el.addEventListener('pointerup', () => { if (press && !press.moved) step(1); press = null; });
  pic.el.addEventListener('pointercancel', () => { press = null; });

  // ---- is your number a hen? ----
  const box = el('input', { type: 'text', id: 'hen03', inputmode: 'numeric', autocomplete: 'off', enterkeyhint: 'go', placeholder: 'for example 561', maxlength: 26, style: 'flex:1 1 9em;width:auto' });
  const test = async () => {
    const my = ++job, typed = box.value.trim(), raw = /^\d{1,3}([\s,.'’_]\d{3})+$/.test(typed) ? typed.replace(/\D/g, '') : typed; stop(); if (mode) setMode(0, true);
    if (!/^\d{1,18}$/.test(raw)) { out.replaceChildren(raw ? 'Whole numbers up to 18 digits, please.' : 'Type a number first.'); return; }
    const n = BigInt(raw), two = el('span', {}, '2', el('sup', {}, fmt(n)), '\u00a0−\u00a02');
    if (n < 2n) { out.replaceChildren(`${n} is too small to be prime or a hen. Try a bigger number.`); return; }
    const fools = pow(2n, n, n) === 2n % n, prime = isPrime(n), k = n <= H[last + 2] ? H.findIndex(x => x >= n) : -1;
    // show it on the perch: a gold bird, or an egg between the two hens on either side
    const egg = prime ? 'prime' : fools ? null : 'plain', verdict = prime ? 'Prime' : !fools ? 'Not a hen' : n & 1n ? 'A hen!' : 'A rooster!';
    if (k < 0) await move({ lone: n, egg, verdict }, 'drop', 700);
    else if (H[k] === n) await move({ i: Math.max(0, Math.min(last, k - 1)), gold: n }, 'drop', 700);
    else await move({ mine: n, egg, verdict, at: Math.max(0, Math.min(last, k - 1)), birds: k > 0 ? [H[k - 1], n, H[k]] : [n, H[0], H[1]] }, 'drop', 700);
    if (my !== job) return;
    if (k < 0) say.replaceChildren(`${fmt(n)} sits far along the perch, beyond the ${H.length} hens this picture holds.`);
    else if (H[k] !== n) say.replaceChildren(`Your number sits ${k > 0 ? `between the hens ${fmt(H[k - 1])} and ${fmt(H[k])}` : `before the first hen, ${fmt(H[0])}`}.`);
    if (prime) { out.replaceChildren(el('b', {}, `${fmt(n)} is prime.`), ' Every prime divides ', two, ', so the test is right about it.'); return; }
    out.replaceChildren('Taking it apart…'); const fs = await factor(n, wait); if (my !== job) return;
    const sum = `${fmt(n)} = ${product(fs)}`;
    if (fools && n & 1n) out.replaceChildren(el('b', {}, 'A hen! '), `${sum} is not prime, but it still divides `, two, `. It fools the test.${k >= 0 ? ` It is hen number ${k + 1}.` : ''}`);
    else if (fools) out.replaceChildren(el('b', {}, `${sum} fools the test too, `), 'but it is even, and hens are odd. Call it a rooster.');
    else out.replaceChildren(el('b', {}, `${sum}. `), 'Not a hen: ', two, ` leaves remainder ${fmt((pow(2n, n, n) - 2n % n + n) % n)} when divided by it, so the test sees it is not prime.`);
  };
  box.addEventListener('keydown', e => { if (e.key === 'Enter') test(); });

  // a little life while nobody touches anything: now and then a hen bobs
  const idle = setInterval(() => { if (reduced || anim || run % 2 || document.hidden) return; const b = frame().birds; bob = { v: b[(Math.random() * b.length) | 0].v, t0: now() }; }, 2600);
  const stopLoop = loop(() => {
    if (anim && now() - anim.t0 >= anim.dur) { const d = anim.done; anim = null; d(); dirty = true; }
    if (bob && now() - bob.t0 > 400) { bob = null; dirty = true; }
    if (party && now() - party > 4000) { party = 0; dirty = true; }
    if (anim || bob || party || now() - hop < 600 || dirty) { pic.redraw(); dirty = false; }
  });
  const tuneBtn = button('Sound', () => { tune = !tune; tuneBtn.setAttribute('aria-pressed', tune); sing(); }, 'alt'); tuneBtn.setAttribute('aria-pressed', 'false');
  // the twist: on a perch that counts by multiplying, the trios w, 1093w, 1093²w sit perfectly evenly
  const DIM = [['A hen is an odd number n that is not prime but still divides 2', el('sup', {}, 'n'), '\u00a0−\u00a02, as every prime does. Tap or drag the perch to walk. Sound plucks the two gaps like strings. Looking for a rooster? Test\u00a0161038.'],
    ['On this perch a step to the right multiplies instead of adding. So the bars compare how many times bigger each hen is than the one before. Tap Next for more trios.']];
  const dim = el('p', { class: 'dim' }, ...DIM[0]);
  const setMode = (i, quiet) => { stop(); mode = i; modeRow.set(i); dim.replaceChildren(...DIM[i]); if (!quiet) { out.replaceChildren(); move(i ? { g: 0 } : { i: 0 }, 'drop', 800).then(cheer); } };
  const modeRow = kit.choice(['Adding', 'Multiplying'], 0, i => setMode(i)); modeRow.prepend(el('span', {}, 'Count by')); modeRow.hidden = !D.geo.length;
  root.append(say, pic.el, btns(walkBtn, button('Back', () => step(-1), 'alt'), button('Next', () => step(1), 'alt'), tuneBtn), modeRow,
    el('div', { style: 'display:grid;gap:8px' }, el('label', { for: 'hen03' }, 'Is your number a hen?'), el('div', { class: 'btns', style: 'flex-wrap:nowrap' }, box, button('Test it', test))), out,
    dim);
  say.replaceChildren(`Gaps ${gaps3(H[0], H[1], H[2]).join(' and ')}: not equal. Will three hens in a row ever sit evenly spaced? `, el('b', {}, 'Tap Walk.'));
  document.fonts?.ready.then(() => { dirty = true; });
  return () => { run++; job++; tune = false; anim = null; clearInterval(idle); stopLoop(); pic.stop(); };
};

Checks['03'] = async (data, say, kit) => {
  const D = read(data), F = kit.fmt, { el, wait } = kit; let t = performance.now();
  const rich = s => el('span', {}, ...s.split(/\^(\d+)/).map((x, i) => i % 2 ? el('sup', {}, x) : x));   // '2^1092' becomes a 2 with a raised 1092
  const breathe = async () => { if (performance.now() - t > 40) { await wait(0); t = performance.now(); } };
  const pw = n => { let r = 1, b = 2, e = n - 1; while (e) { if (e & 1) r = r * b % n; b = b * b % n; e = Math.floor(e / 2); } return r; };   // 2^(n-1) mod n, exact below 9·10^7
  const passes = n => pow(2n, n - 1n, n) === 1n, same = (x, y) => x.join() === y.join(), first = x => x.slice(0, 3).map(F).join(', ');
  // 1. the plain way, a few lines anyone can follow: every odd number below 100,000 that is not prime but passes the test
  const prime = n => { for (let p = 3; p * p <= n; p += 2) if (n % p === 0) return false; return true; }, slow = [];
  for (let n = 3; n < 1e5; n += 2) { if (pw(n) === 1 && !prime(n)) slow.push(n); if (n % 2048 === 1) await breathe(); }
  await say(`Testing every odd number below 100,000 one by one finds ${slow.length} hens: ${first(slow)}, …`, same(slow, HENS.filter(h => h < 1e5)));
  // 2. a quicker sieve up to 10,000,000. Write a hen as n = q·m with q its largest prime factor. Because q is prime,
  //    2^(n-1) leaves the same remainder as 2^(m-1) when divided by q, so 2^(m-1) must leave 1. Only those few n get the full test.
  const N = 1e7, M = Math.floor(N / 3), topf = new Uint16Array(M + 1), comp = new Uint8Array(M + 1);   // topf[m] = largest prime factor of m (65535 if larger)
  for (let p = 2; p <= M; p++) { if (!comp[p]) for (let j = p; j <= M; j += p) { if (j > p) comp[j] = 1; topf[j] = Math.min(p, 65535); } if (!(p & 8191)) await breathe(); }
  const found = [];
  for (let q = 3; q <= M; q += 2) { if (comp[q]) continue;
    for (let m = 3, y = 4 % q; m * q < N; m += 2, y = y * 4 % q) if (y === 1 && topf[m] <= q && pw(q * m) === 1) found.push(q * m);
    if (!(q & 4095)) await breathe(); }
  found.sort((a, b) => a - b);
  const ks = D.counts.k.filter(k => k <= 7), want = ks.map(k => D.counts.count[D.counts.k.indexOf(k)]), got = ks.map(k => found.filter(n => n < 10 ** k).length);
  await say(`A quicker sieve finds every hen below 10,000,000. Below 1000, 10,000, …, 10,000,000 there are ${got.join(', ')} (the data says ${want.join(', ')}), and they are exactly the hens the toy walks along.`,
    same(got, want) && same(found, HENS) && same(slow, found.filter(n => n < 1e5)));
  // 3. three hens in a row: are the two gaps ever equal below 10^7, and which trio comes closest?
  let even = 0, bi = 0, bo = Infinity;
  for (let i = 0; i + 2 < found.length; i++) { const off = Math.abs(found[i + 2] - 2 * found[i + 1] + found[i]); if (!off) even++; if (off < bo) { bo = off; bi = i; } }
  const [a, b, c] = found.slice(bi, bi + 3), cc = D.near.reduce((x, y) => y.off < x.off ? y : x);
  const nearOK = D.near.every(({ hens: [x, y, z], off }) => Math.abs(Number(z - 2n * y + x)) === off && [x, y, z].every(n => passes(n) && !isPrime(n)));
  await say(`Three hens in a row with equal gaps below 10,000,000: ${even ? F(even) : 'none'}. The closest call is ${F(a)}, ${F(b)}, ${F(c)}, with gaps ${F(b - a)} and ${F(c - b)}. ${cc.off === bo && same(cc.hens, [a, b, c]) && nearOK ? 'It is also the closest call in the data, which reaches a million million.' : 'The close calls in the data do not agree with this.'}${D.none ? '' : ' The data claims equal gaps somewhere.'}`,
    !even && D.none && cc.off === bo && same(cc.hens, [a, b, c]) && nearOK);
  // 4. trios w, uw, u²w the slow way, with no rule at all: for which hens w below 10^7 are 1093w and 1093²w (or 3511w and 3511²w) hens too?
  const direct = u => found.filter(w => passes(BigInt(w) * u) && passes(BigInt(w) * u * u)), listed = u => D.geo.filter(g => g.u === u && g.hens[0] < 10000000n).map(g => Number(g.hens[0]));
  const d1 = direct(1093n), d3 = direct(3511n), k1 = listed(1093n), k3 = listed(3511n);
  const none = k => k || 'none';
  await say(`Testing each of these hens w: for ${d1.length} of them, 1093w and 1093²w are hens too (${first(d1)}, …), and for ${none(d3.length)} with 3511. The data lists ${k1.length} and ${none(k3.length)}.`, same(d1, k1) && same(d3, k3));
  // 5. the certificate of the count. The prime factors of 2^1092 - 1 must multiply back to it, and each must be prime: Miller-Rabin with
  //    13 bases is certain below 3.3·10^24; a larger one comes with a Pocklington certificate (n - 1 split into primes, and a witness a)
  const SW = 3317044064679887385961981n;
  const cert = c => { const n = BigInt(c.n); if (c.mr13) return n < SW && isPrime(n);
    const w = BigInt(c.a); let part = 1n;
    for (const f of c.n_minus_1) { const q = BigInt(f.q); part *= q ** BigInt(f.e); if (BigInt(f.cert.n) !== q || !cert(f.cert) || gcd(pow(w, (n - 1n) / q, n) - 1n, n) !== 1n) return false; }
    return part === n - 1n && pow(w, n - 1n, n) === 1n; };
  const whole = D.fac.reduce((x, [p, e]) => x * p ** BigInt(e), 1n) === 2n ** 1092n - 1n, large = D.fac.filter(([p]) => p >= SW);
  const proved = D.fac.every(([p]) => p < SW ? isPrime(p) : !!D.certs[p] && BigInt(D.certs[p].n) === p && cert(D.certs[p]));
  await say(rich(`The ${D.fac.length} different prime factors of 2^1092\u00a0−\u00a01 in the data, ${D.fac.filter(([, e]) => e === 2).length} of them used twice, ${whole ? 'multiply back to exactly that number' : 'do not multiply back to that number'}. ${proved ? `Each one is proved prime here, the ${large.length} largest by checking a certificate step by step` : 'Not every one of them can be proved prime here'}.`), whole && proved);
  await breathe();
  // 6. the rule (proved in the notes): w, 1093w, 1093²w are all hens exactly when w is a product of at least two different primes of 2^1092 - 1,
  //    not 1093, 7 or 13, that leaves remainder 1 when divided by 364 and by the order of 2 of each of its primes q (the smallest L with q | 2^L - 1)
  const divs = [...Array(1092)].map((_, k) => k + 1).filter(k => 1092 % k === 0), at = new Map(divs.map((v, i) => [v, i])), G = (x, y) => y ? G(y, x % y) : x, lcm = (x, y) => x / G(x, y) * y;
  const allowed = D.fac.map(([p]) => p).filter(q => q !== 1093n && 364n % q !== 0n).sort((x, y) => x < y ? -1 : 1), O = allowed.map(q => divs.find(L => pow(2n, BigInt(L), q) === 1n));
  const ordOK = allowed.every((q, i) => O[i] === D.orders[q]);
  // 1093 may sit twice in the last hen because 1093² divides 2^364 - 1 (1093 is a Wieferich prime); no other prime here is one, so w has no square factor
  const wief = pow(2n, 364n, 1093n ** 2n) === 1n && D.fac.every(([p]) => p === 1093n || pow(2n, p - 1n, p * p) !== 1n);
  const K = divs.length, LI = divs.map(x => divs.map(y => at.get(lcm(x, y)))), cell = (r, l, s) => (r * K + l) * 3 + s; let dp = new Float64Array(1092 * K * 3); dp[cell(1, 0, 0)] = 1;   // ways by (w mod 1092, lcm of orders, primes used: 0, 1, 2+)
  for (const [i, q] of allowed.entries()) { const rq = Number(q % 1092n), lq = at.get(O[i]), nd = dp.slice();
    for (let r = 0; r < 1092; r++) for (let l = 0; l < K; l++) for (let s = 0; s < 3; s++) { const v = dp[cell(r, l, s)]; if (v) nd[cell(r * rq % 1092, LI[l][lq], Math.min(2, s + 1))] += v; }
    dp = nd; await breathe(); }
  let total = 0; for (let r = 0; r < 1092; r++) for (let l = 0; l < K; l++) { const m = lcm(364, divs[l]); if (r % m === 1 % m) total += dp[cell(r, l, 2)]; }
  await say(`${wief ? `Of these ${D.fac.length} only 1093 is of Wieferich’s rare kind.` : 'The Wieferich test fails.'} The proof gives a rule: which products of the others can be w, the first hen of a trio w, 1093w, 1093²w. Counting every such product gives ${F(total)} trios. The data says ${F(D.total)}.${ordOK ? '' : ' But the orders of 2 in the data are different.'}`, ordOK && wief && total === D.total);
  // 7. the same rule lists every w up to 10^12; the data holds the w that a scan of the published list of hens found. Then every stored trio meets the test itself
  const small = [], dfs = (j, w, L, k) => { if (k > 1 && w % lcm(364, L) === 1) small.push(w); for (let i = j; i < allowed.length && w * Number(allowed[i]) <= 1e12; i++) dfs(i + 1, w * Number(allowed[i]), lcm(L, O[i]), k + 1); };
  dfs(0, 1, 1, 0); small.sort((x, y) => x - y);
  const scan = D.geo.filter(g => g.u === 1093n).map(g => Number(g.hens[0])), bad = [];
  for (const { hens: [x, y, z] } of D.geo) { if (isPrime(x) || ![x, y, z].every(passes)) bad.push(F(x)); await breathe(); }
  await say(`The same rule lists ${small.length} values of w below a million million; a scan of the published list of hens found ${scan.length}${same(small, scan) ? ', the very same' : ', not the same'}. All ${D.geo.length} stored trios, with 1093 or 3511, pass the test here${bad.length ? `, except w = ${bad.join(', ')}` : ''}.`, same(small, scan) && !bad.length);
  // 8. the largest trio: w is the product of all allowed primes but a few. It must obey the rule and pass the test, and no bigger product may obey the rule
  const all = allowed.reduce((x, q) => x * q, 1n), omit = allowed.filter(q => D.largest % q !== 0n), cut = omit.reduce((x, q) => x * q, 1n), lw0 = c => D.largest * c;
  const obeys = S => { let w = 1n, L = 1, k = 0; allowed.forEach((q, i) => { if (!S.includes(q)) { w *= q; L = lcm(L, O[i]); k++; } }); return k > 1 && w % BigInt(lcm(364, L)) === 1n; };   // S = the primes left out
  let bigger = 0; const leave = (j, p, S) => { if (S.length && obeys(S)) bigger++; for (let i = j; i < allowed.length && p * allowed[i] < cut; i++) leave(i + 1, p * allowed[i], [...S, allowed[i]]); };   // every way to leave out less than `cut`
  const fits = all === lw0(cut) && cut < 10n ** 12n; if (fits) { leave(0, 1n, []); if (obeys([])) bigger++; }   // the stored w must be such a product, leaving out only a little
  const lw = D.largest, top3 = [lw, 1093n * lw, 1093n * 1093n * lw], digits = String(top3[2]).length; await breathe();
  await say(fits ? `The largest trio: w is the product of all ${allowed.length} primes the rule allows, except ${omit.map(F).join(', ')}. ${obeys(omit) && top3.every(passes) ? 'It obeys the rule, all three numbers pass the test' : 'It fails the rule or the test'}, and the last one has ${digits} digits${digits === D.digits ? '' : ` (the data says ${D.digits})`}. ${bigger ? `${bigger} bigger products obey the rule too.` : 'Every bigger product of these primes breaks the rule.'}` : 'The largest w in the data is not a product of these primes that leaves out only a few.',
    fits && obeys(omit) && !bigger && top3.every(passes) && digits === D.digits);
  await say('Not proved here: the rule itself, which has a short proof in the folder of this present, days/03-hens, and that no three hens in a row have equal gaps between 10,000,000 and a million million, which rests on the published list of hens.');
};
}
