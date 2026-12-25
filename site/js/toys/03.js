// Three French hens: Poulet numbers sit on a perch at their true places. Walk along three at a time: are the two gaps ever equal?
{
// ---- data: everything this toy reads from data.json passes through read(), so a new layout is a change here only ----
const big = v => typeof v === 'bigint' ? v : /\^/.test(v) ? String(v).split('^').map(BigInt).reduce((a, b) => a ** b) : BigInt(String(v).replace(/\D/g, '') || 0);
const read = d => {
  const trio = t => ({ hens: (Array.isArray(t) ? t : t.hens).slice(0, 3).map(big), at: t.index ?? null, factors: t.factors ?? null });
  const by = (x, y) => x.hens[0] < y.hens[0] ? -1 : 1;
  return { even: (d?.even ?? []).map(trio).sort(by),   // neighbouring hens with two equal gaps (may be empty)
    near: (d?.near ?? []).map(trio).sort(by),          // trios nearer to even than all before them, beyond our own list
    limit: d?.limit ? big(d.limit) : 0n, count: d?.count ?? null };   // the search covered all `count` hens below `limit`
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
  const { C, el, button, btns, canvas, loop, wait, reduced } = kit, D = read(data), H = HENS.map(BigInt), last = H.length - 3, now = () => performance.now();
  const gaps3 = (a, b, c) => [Number(b - a), Number(c - b)], closeness = ([g1, g2]) => Math.min(g1, g2) / Math.max(g1, g2);
  // trios of our own list that come nearer to even than every trio before them
  const records = []; for (let i = 0, best = 0; i <= last; i++) { const r = closeness(gaps3(H[i], H[i + 1], H[i + 2])); if (r > best) { best = r; records.push(i); } }
  const far = D.near.filter(t => t.hens[0] > H[last + 2]), even = D.even[0];
  // the walk: slowly through the first trios, quickly to trio 55, then from one near miss to the next, then to what the data holds
  // (a near miss becomes a stop only when it is at least 1.5 times closer than the last stop, so that the walk stays short)
  const gapsOf = v => v.t ? gaps3(...v.t.hens) : gaps3(H[v.i], H[v.i + 1], H[v.i + 2]), plan = []; let got = 1 / (1 - closeness(gapsOf({ i: 39 })));
  for (let i = 1; i <= 39; i++) plan.push({ v: { i }, kind: 'slide', dur: i < 4 ? 800 : i < 10 ? 480 : i < 18 ? 260 : 110, rest: records.includes(i) ? 1300 : i < 4 ? 650 : i < 10 ? 180 : 0 });
  for (const v of [...records.filter(i => i > 39).map(i => ({ i })), ...far.map(t => ({ t }))]) { const r = 1 / (1 - closeness(gapsOf(v)));
    if (r >= 1.5 * got) { got = r; plan.push({ v, kind: 'drop', dur: 900, rest: 1300 }); } }
  if (even) plan.push({ v: { t: even, even: true }, kind: 'drop', dur: 1200, rest: 0 });

  let view = { i: 0 }, anim = null, party = 0, hop = 0, bob = null, dirty = true, run = 0, job = 0;
  const say = el('p', { class: 'say', 'aria-live': 'polite' }), out = el('p', { 'aria-live': 'polite' });
  const big3 = Math.max(...[...D.even, ...far].map(t => String(t.hens[2]).length), 0) > 15, rows = big3 ? 3 : 2;
  const stitch = w => Math.max(3, Math.min(7, Math.round(w / 72))), top = rows * 17 + 6;
  // what a view looks like at rest: which birds, the window of the number line, and the two gaps (or none)
  const poseOf = v => {
    if (v.lone != null) return { birds: [{ v: v.lone, coat: 3, egg: v.egg }], base: v.lone, lo: -1, hi: 1, gaps: null, verdict: v.verdict };
    if (v.mine != null) { const b = v.birds; return { birds: b.map(x => x === v.mine ? { v: x, coat: 3, egg: v.egg } : { v: x, coat: H.indexOf(x) % 3 }), base: b[0], lo: 0, hi: Number(b[b.length - 1] - b[0]), gaps: null, verdict: v.verdict }; }
    const b = v.t ? v.t.hens : H.slice(v.i, v.i + 3), k = v.t ? 0 : v.i;
    return { birds: b.map((x, j) => ({ v: x, coat: x === v.gold ? 3 : (k + j) % 3, row: v.t ? j % 2 : (k + j) % 2 })), base: b[0], lo: 0, hi: Number(b[2] - b[0]), gaps: gaps3(...b), even: !!v.even };
  };
  const ease = t => t * t * (3 - 2 * t), mix = (a, b, t) => a + (b - a) * t;
  const frame = () => {            // the birds as they are this very moment
    const B = poseOf(view), at = p => p.birds.map(b => ({ ...b, u: Number(b.v - p.base), dy: 0, a: 1 }));
    if (!anim) return { ...B, birds: at(B), trio: B.gaps && at(B).map(b => b.u) };
    const t = Math.min(1, (now() - anim.t0) / anim.dur), e = ease(t), A = poseOf(anim.from);
    if (anim.kind === 'slide') {    // the camera pans along the perch: one hen walks off, the next one walks on
      const base = A.base < B.base ? A.base : B.base, sa = Number(A.base - base), sb = Number(B.base - base), seen = new Map();
      for (const b of [...A.birds, ...B.birds]) seen.set(b.v, { ...b, u: Number(b.v - base), dy: 0, a: 1 });
      return { birds: [...seen.values()], lo: mix(A.lo + sa, B.lo + sb, e), hi: mix(A.hi + sa, B.hi + sb, e), gaps: [mix(A.gaps[0], B.gaps[0], e), mix(A.gaps[1], B.gaps[1], e)], shown: B.gaps, trio: B.birds.map(b => Number(b.v - base)) };
    }
    const first = t < .5, P = first ? A : B, k = first ? ease(t * 2) : 1 - ease(t * 2 - 1);   // fly up and away, then flutter down
    return { ...P, birds: at(P).map((b, j) => ({ ...b, dy: -k * (90 + 30 * j), a: 1 - k })), gaps: P.gaps && P.gaps.map(g => g * (1 - k)), shown: P.gaps, trio: P.gaps && at(P).map(b => b.u), fade: k };
  };
  let sprites = [], spriteKey = '';
  const paint = (g, w, h) => {
    const s = stitch(w), d = Math.min(3, devicePixelRatio || 1), feet = top + 10 * s, M = 6 * s + 2, F = frame(), T = now();
    if (spriteKey !== s + '/' + d) { spriteKey = s + '/' + d; sprites = COATS.map(c => Stitch.sprite(HEN, s * d, c)); sprites.egg = Stitch.sprite(EGG, s * d, { W: C.white }); sprites.gold = Stitch.sprite(EGG, s * d, { W: C.gold }); }
    for (let x = 0; x < w; x += s) Stitch.stitch(g, x, feet, s, Stitch.THREAD.N);      // the perch
    const X = u => M + (u - F.lo) / ((F.hi - F.lo) || 1) * (w - 2 * M), level = F.even ? 1 : 0, gold = F.gaps && F.even;
    // the two gaps, under the perch, in the colours of the bars below
    if (F.trio) { const [a, b, c] = F.trio.map(X), y = feet + s + 7; g.globalAlpha = 1 - (F.fade || 0); g.lineWidth = 4; g.lineCap = 'butt';
      for (const [p, q, col] of [[a, b, gold ? C.gold : C.blue], [b, c, gold ? C.gold : C.orange]]) { g.strokeStyle = col; g.beginPath(); g.moveTo(p + 1, y); g.lineTo(q - 1, y); g.moveTo(p + 1, y - 5); g.lineTo(p + 1, y + 5); g.moveTo(q - 1, y - 5); g.lineTo(q - 1, y + 5); g.stroke(); }
      g.globalAlpha = 1; }
    // the birds, then their numbers in two (or three) rows so that the labels never sit on each other
    const placed = [], font = '600 13px "Schibsted Grotesk", system-ui, sans-serif'; g.font = font; g.textBaseline = 'alphabetic';
    F.birds.forEach((b, j) => {
      const x = X(b.u); if (x < -40 || x > w + 40) return;
      let dy = b.dy; if (party && F.even && T - party < 4000) dy -= Math.max(0, Math.sin((T - party) / 260 - j * 1.1)) * 3 * s;
      if (bob && bob.v === b.v) dy -= Math.sin(Math.min(1, (T - bob.t0) / 380) * Math.PI) * 1.5 * s;
      if (hop && T - hop < 520 && !anim) dy -= Math.sin((T - hop) / 520 * Math.PI) * 2.5 * s;
      g.globalAlpha = b.a;
      if (b.egg) { const e = b.egg === 'prime' ? sprites.gold : sprites.egg; g.drawImage(e, x - 2 * s, feet - 5 * s + dy, 4 * s, 5 * s); }
      else g.drawImage(sprites[F.even ? 3 : b.coat], x - 5.5 * s, feet - 10 * s + dy, 11 * s, 10 * s);
      const text = fmt(b.v), tw = g.measureText(text).width, left = Math.max(2, Math.min(w - tw - 2, x - tw / 2));
      let row = b.row ?? j % 2; for (let r = 0; r < rows; r++) { const rr = (row + r) % rows; if (!placed.some(p => p.r === rr && left < p.R + 8 && left + tw + 8 > p.L)) { row = rr; break; } }
      placed.push({ r: row, L: left, R: left + tw }); g.fillStyle = b.coat === 3 || F.even ? C.gold : C.white; g.fillText(text, left, 14 + row * 17 + Math.min(0, dy * .3));
      g.globalAlpha = 1;
    });
    if (F.verdict) { g.globalAlpha = 1 - (F.fade || 0); g.font = '700 22px "Schibsted Grotesk", system-ui, sans-serif'; g.textAlign = 'center'; g.fillStyle = /hen|Prime|rooster/.test(F.verdict) ? C.gold : C.white; g.fillText(F.verdict, w / 2, feet + s + 52); g.textAlign = 'left'; g.globalAlpha = 1; }
    // two bars, one for each gap, side by side: equal bars mean evenly spaced hens
    if (F.gaps) { const [g1, g2] = F.gaps, top2 = feet + s + 22, bh = 17, room = w - 86, gm = Math.max(g1, g2, 1); g.font = '700 15px "Schibsted Grotesk", system-ui, sans-serif';
      [[g1, gold ? C.gold : C.blue], [g2, gold ? C.gold : C.orange]].forEach(([v, col], r) => { const y = top2 + r * (bh + 7), L = Math.max(2, v / gm * room);
        g.fillStyle = col; g.fillRect(0, y, L, bh); g.fillText(fmt(F.shown ? F.shown[r] : Math.round(v)), L + 8, y + bh - 3); });
      if (!gold && !anim && g1 !== g2) { const x = Math.min(g1, g2) / gm * room; g.strokeStyle = C.white; g.lineWidth = 2; g.setLineDash([3, 3]); g.beginPath(); g.moveTo(x, top2 - 4); g.lineTo(x, top2 + 2 * bh + 11); g.stroke(); g.setLineDash([]); } }
  };
  const pic = canvas(w => top + 11 * stitch(w) + 80, paint, 'Three hens on a perch at their true places on the number line. Under them, two bars compare the two gaps.');
  pic.el.style.touchAction = 'pan-y';

  // ---- moving: a slide to the next or previous trio, or a short flight to a trio far away ----
  const move = (to, kind = 'drop', dur = 900) => new Promise(done => { anim?.done(); anim = { from: view, kind, t0: now(), dur: reduced ? 1 : dur, done }; view = to; party = 0; tell(); });
  const tell = (note = '') => {
    const v = view; if (v.mine != null || v.lone != null) return;
    const [g1, g2] = poseOf(v).gaps, diff = Math.abs(g1 - g2), no = v.t ? v.t.at : v.i + 1, rec = v.t ? !v.even : records.includes(v.i) && v.i > 0;
    const lead = no ? `Trio ${fmt(no)}: gaps ` : 'Gaps ';
    say.replaceChildren(...(g1 === g2 ? [el('b', {}, 'Evenly spaced!'), ` ${lead}${fmt(g1)} and ${fmt(g2)}.`]
      : [`${lead}${fmt(g1)} and ${fmt(g2)}, `, rec ? el('b', {}, `off by only ${fmt(diff)}`) : `off by ${fmt(diff)}`, rec ? `, 1 part in ${fmt(Math.round(Math.max(g1, g2) / diff))}. Closest yet! ` : '. ', note]));
  };
  const walkBtn = button('Walk', () => run % 2 ? stop() : walk(), 'gold');
  const stop = () => { if (run % 2) run++; walkBtn.textContent = 'Walk'; };
  const walk = async () => {
    const my = ++run; walkBtn.textContent = 'Stop'; out.replaceChildren();
    let k = plan.findIndex(p => p.v.i != null && view.i != null && p.v.i > view.i);
    if (k < 0 || view.gold != null) { await move({ i: 0 }, 'drop', 700); await wait(reduced ? 300 : 900); k = 0; }
    for (; k < plan.length && my === run; k++) { const p = plan[k]; await move(p.v, p.kind, p.dur); if (my !== run) return; if (p.rest > 1000 && !reduced) hop = now(); if (p.rest) await wait(reduced ? Math.max(p.rest, 900) : p.rest); }
    if (my !== run) return; stop(); walkBtn.textContent = 'Walk again';
    if (view.even) { party = now(); say.append(` The first three neighbouring hens that sit evenly${D.limit ? `, found by searching all hens below ${fmt(D.limit)}` : ''}.`); }
    else if (D.limit) say.replaceChildren(el('b', {}, 'Never evenly spaced'), ` below ${fmt(D.limit)}${D.count ? ` (all ${fmt(D.count)} hens checked)` : ''}. This trio comes closest: off by ${fmt(Math.abs(poseOf(view).gaps[0] - poseOf(view).gaps[1]))}.`);
  };
  const step = dir => { stop(); out.replaceChildren(); const i = view.i != null && view.gold == null ? view.i + dir : dir > 0 ? 0 : last;
    if (i < 0 || i > last) return; move({ i }, view.i != null ? 'slide' : 'drop', 380); };

  // tap the perch for the next trio, or drag it sideways to walk along
  let press = null;
  pic.el.addEventListener('pointerdown', e => { press = { x: e.clientX, moved: false }; });
  pic.el.addEventListener('pointermove', e => { if (!press) return; const dx = e.clientX - press.x; if (Math.abs(dx) > 34) { press.moved = true; press.x = e.clientX; step(dx < 0 ? 1 : -1); } });
  pic.el.addEventListener('pointerup', () => { if (press && !press.moved) step(1); press = null; });
  pic.el.addEventListener('pointercancel', () => { press = null; });

  // ---- is your number a hen? ----
  const box = el('input', { type: 'text', id: 'hen03', inputmode: 'numeric', autocomplete: 'off', enterkeyhint: 'go', placeholder: 'for example 561', maxlength: 26, style: 'flex:1 1 9em;width:auto' });
  const test = async () => {
    const my = ++job, raw = box.value.replace(/[\s,.'_]/g, ''); stop();
    if (!/^\d{1,18}$/.test(raw)) { out.replaceChildren(raw ? 'Whole numbers up to 18 digits, please.' : 'Type a number first.'); return; }
    const n = BigInt(raw), two = el('span', {}, '2', el('sup', {}, fmt(n)), ' − 2');
    if (n < 2n) { out.replaceChildren(`${n} is too small to be prime or a hen. Try a bigger number.`); return; }
    const fools = pow(2n, n, n) === 2n % n, prime = isPrime(n), k = n <= H[last + 2] ? H.findIndex(x => x >= n) : -1;
    // show it on the perch: a gold hen, or an egg between its two neighbouring hens
    const egg = fools && n & 1n && !prime ? null : prime ? 'prime' : 'plain', verdict = prime ? 'Prime' : !fools ? 'Not a hen' : n & 1n ? 'A hen!' : 'A rooster!';
    if (k < 0) await move({ lone: n, egg, verdict }, 'drop', 700);
    else if (H[k] === n) await move({ i: Math.max(0, Math.min(last, k - 1)), gold: n }, 'drop', 700);
    else await move({ mine: n, egg, verdict, birds: k > 0 ? [H[k - 1], n, H[k]] : [n, H[0], H[1]] }, 'drop', 700);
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
  root.append(say, pic.el, btns(walkBtn, button('Back', () => step(-1), 'alt'), button('Next', () => step(1), 'alt')),
    el('div', { style: 'display:grid;gap:8px' }, el('label', { for: 'hen03' }, 'Is your number a hen?'), el('div', { class: 'btns', style: 'flex-wrap:nowrap' }, box, button('Test it', test))), out,
    el('p', { class: 'dim' }, 'A hen is a number n that is not prime but still divides 2', el('sup', {}, 'n'), ' − 2, as every prime does. The blue and orange lines are the two gaps, and the bars compare them. Tap or drag the perch to walk.'));
  tell();
  return () => { run++; job++; anim = null; clearInterval(idle); stopLoop(); pic.stop(); };
};

Checks['03'] = async (data, say, kit) => {
  const D = read(data), wait = kit.wait; let t = performance.now();
  const breathe = async () => { if (performance.now() - t > 40) { await wait(0); t = performance.now(); } };
  const pw = n => { let r = 1, b = 2, e = n - 1; while (e) { if (e & 1) r = r * b % n; b = b * b % n; e = Math.floor(e / 2); } return r; };   // 2^(n-1) mod n, exact below 9·10^7
  // 1. the plain way, a few lines anyone can follow: every odd number below 100,000 that is not prime but passes the test
  const prime = n => { for (let p = 3; p * p <= n; p += 2) if (n % p === 0) return false; return true; }, slow = [];
  for (let n = 3; n < 1e5; n += 2) { if (pw(n) === 1 && !prime(n)) slow.push(n); if (n % 2048 === 1) await breathe(); }
  await say(`Testing every odd number below 100,000 one by one finds ${slow.length} hens (${slow.slice(0, 5).join(', ')}, …), the same as the toy's list.`, slow.join() === HENS.filter(h => h < 1e5).join());
  // 2. a quicker sieve up to 10,000,000. Write a hen as n = q·m with q its largest prime factor. Because q is prime,
  //    2^(n-1) leaves the same remainder as 2^(m-1) when divided by q, so 2^(m-1) must leave 1. Only those few n get the full test.
  const N = 1e7, M = Math.floor(N / 3), topf = new Uint16Array(M + 1), comp = new Uint8Array(M + 1);   // topf[m] = largest prime factor of m (65535 if larger)
  for (let p = 2; p <= M; p++) { if (!comp[p]) for (let j = p; j <= M; j += p) { if (j > p) comp[j] = 1; topf[j] = Math.min(p, 65535); } if (!(p & 8191)) await breathe(); }
  const found = [];
  for (let q = 3; q <= M; q += 2) { if (comp[q]) continue;
    for (let m = 3, y = 4 % q; m * q < N; m += 2, y = y * 4 % q) if (y === 1 && topf[m] <= q && pw(q * m) === 1) found.push(q * m);
    if (!(q & 4095)) await breathe(); }
  found.sort((a, b) => a - b);
  // 750 hens below 10^7: OEIS A055550 (counts of Poulet numbers below powers of ten), a value known for decades
  await say(`A quicker sieve finds every hen below 10,000,000: ${found.length} of them (the known count is 750), exactly the ${HENS.length} hens the toy walks along.`, found.length === 750 && found.join() === HENS.join());
  // 3. walk along them: are three neighbours ever evenly spaced, and which trio comes closest?
  let evenHere = 0, best = 0, bi = 0;
  for (let i = 0; i + 2 < found.length; i++) { const g1 = found[i + 1] - found[i], g2 = found[i + 2] - found[i + 1], r = Math.min(g1, g2) / Math.max(g1, g2); if (g1 === g2) evenHere++; if (r > best) { best = r; bi = i; } }
  const [a, b, c] = found.slice(bi, bi + 3), claimed = D.even.filter(t => t.hens[2] < BigInt(N)).length;
  await say(`Among them, ${evenHere ? evenHere + ' trios of neighbours are' : 'no three neighbours are'} evenly spaced${claimed === evenHere ? ', as the data says' : ', but the data says otherwise'}. Closest: ${Kit.fmt(a)}, ${Kit.fmt(b)}, ${Kit.fmt(c)}, gaps ${Kit.fmt(b - a)} and ${Kit.fmt(c - b)}.`, claimed === evenHere);
  // 4. the certificates in the data: every hen is taken apart into primes here, and put through the test again
  const hen = async n => { const fs = await factor(n, wait), ok = fs.length > 1 && fs.reduce((x, y) => x * y, 1n) === n && fs.every(isPrime) && pow(2n, n - 1n, n) === 1n; return [ok, fs]; };
  for (const t of D.even) { const [x, y, z] = t.hens, r = [await hen(x), await hen(y), await hen(z)], ok = r.every(q => q[0]) && x < y && y - x === z - y;
    await say(`${t.hens.map((n, j) => `${fmt(n)} = ${product(r[j][1])}`).join('; ')}. Each is not prime and passes the test; the two gaps are ${fmt(y - x)} and ${fmt(z - y)}.`, ok); }
  if (!D.even.length) await say(D.limit ? `The data says that no three neighbouring hens below ${fmt(D.limit)} are evenly spaced.` : 'The data holds no evenly spaced trio yet.');
  if (D.near.length) { let ok = true, worst = 0; for (const t of D.near) { for (const n of t.hens) ok = ok && (await hen(n))[0]; const [g1, g2] = [Number(t.hens[1] - t.hens[0]), Number(t.hens[2] - t.hens[1])]; ok = ok && g1 !== g2 && g1 > 0 && g2 > 0; worst = Math.max(worst, g1, g2); }
    await say(`The ${D.near.length} near misses the toy shows from the data: all ${3 * D.near.length} numbers are hens (factored and tested here), and no trio among them is evenly spaced.`, ok); }
  await say(`Not checked here: that the trios in the data are true neighbours, with no other hen between them${D.limit ? `, and that no trio below ${fmt(D.limit)} was missed` : ''}. That rests on the complete list of hens, far too big to rebuild on a phone.`);
};
}
