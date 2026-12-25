// The song itself. Melody and words as Frederic Austin published them in 1909 ("The Twelve Days of Christmas", Novello).
// Song.play(onCue, onEnd) starts a small music box and returns a stop function; call it inside a tap.
// onCue({verse, gift, words, seconds}) arrives when a line begins; gift is 0 for "On the ... day of Christmas".
{
const DAYS = 'first second third fourth fifth sixth seventh eighth ninth tenth eleventh twelfth'.split(' ');
const GIFTS = ['', 'a partridge in a pear tree', 'two turtle doves', 'three French hens', 'four calling birds', 'five gold rings', 'six geese a-laying', 'seven swans a-swimming',
  'eight maids a-milking', 'nine ladies dancing', 'ten lords a-leaping', 'eleven pipers piping', 'twelve drummers drumming'];
// note name -> semitones above C; every tune below is "note:length" with lengths in eighth notes; small letters are the octave above
const STEP = { C: 0, D: 2, E: 4, F: 5, G: 7, A: 9, Bb: 10, B: 11 };
const pitch = s => { const low = s[0] === s[0].toUpperCase(), n = s[0].toUpperCase() + s.slice(1); return 60 + STEP[n] + (low ? 0 : 12); };
const TUNE = {
  opening: v => (v === 2 ? 'C:1 C:1 C:1 F:1 F:1 F:1' : 'C:1 C:1 C:2 F:1 F:1') + ' F:2 E:1 F:1 G:1 A:1 Bb:1 G:1 ' + (v === 1 ? 'A:3 Bb:1' : 'A:4'),
  1: 'c:2 d:1 Bb:1 A:1 F:1 G:2 F:6', early2: 'c:2 G:1 A:1 Bb:2 A:1 Bb:1', early: 'c:2 G:1 A:1 Bb:2',
  2: 'G:1 F:1 E:1 D:1 C:2 A:1 Bb:1', 3: 'Bb:2 D:2 F:2', 4: 'c:1 Bb:1 A:1 G:1 F:2', 5: 'c:4 d:1 B:3 c:8', many: 'c:2 G:1 A:1 Bb:1 G:1', seven: 'c:1 c:1 G:1 A:1 Bb:1 G:1',
};
// soft chords under each line: "start:notes"
const UNDER = { opening: '2:F,A,C 6:F,A,C 10:C,E,G 14:F,A,C', 1: '0:F,A,C 2:Bb,D,F 4:F,A,C 6:C,E,G 8:F,A,C', early2: '0:C,E,G 4:C,E,G', early: '0:C,E,G', 2: '0:C,E,G 4:F,A,C', 3: '0:Bb,D,F', 4: '0:F,A,C', 5: '0:F,A,C 4:G,B,D 8:C,E,G 12:C,E,G', many: '0:C,E,G', seven: '0:C,E,G' };
const lines = [];                                       // the whole song: {verse, gift, words, at, len, notes, chords}
{
  let at = 0; const add = (verse, gift, name, words) => {
    const tune = typeof TUNE[name] === 'function' ? TUNE[name](verse) : TUNE[name]; let t = 0;
    const notes = tune.split(' ').map(n => { const [p, d] = n.split(':'), o = { at: t, len: +d, midi: pitch(p) }; t += +d; return o; });
    const chords = UNDER[name].split(' ').map(c => { const [s, ns] = c.split(':'); return { at: +s, midi: ns.split(',').map(x => 48 + STEP[x] - (STEP[x] > 8 ? 12 : 0)) }; });
    lines.push({ verse, gift, words, at, len: t, notes, chords }); at += t;
  };
  for (let v = 1; v <= 12; v++) {
    add(v, 0, 'opening', `On the ${DAYS[v - 1]} day of Christmas my true love sent to me`);
    for (let k = v; k > 0; k--) add(v, k, k === 1 ? 1 : k === 2 ? (v < 5 ? 'early2' : 2) : k < 5 ? (v < 5 ? 'early' : k) : k === 5 ? 5 : k === 7 || k === 11 ? 'seven' : 'many', (k === 1 && v > 1 ? 'and ' : '') + GIFTS[k]);
  }
  lines.total = at;
}
const play = (onCue, onEnd, bpm = 212) => {
  const s = Kit.sound(); if (!s) return null;
  const { ctx } = s, unit = 60 / bpm / 2, start = ctx.currentTime + .15; let i = 0, shown = 0, on = true;
  const out = ctx.createGain(); out.gain.value = .9; out.connect(ctx.out);
  const tine = (midi, t, gain) => { const f = 440 * 2 ** ((midi - 69) / 12); for (const [r, a, d] of [[1, 1, 1.5], [2.003, .22, .7], [6.27, .05, .09]]) { const o = ctx.createOscillator(), g = ctx.createGain(); o.frequency.value = f * r;
    g.gain.setValueAtTime(0, t); g.gain.linearRampToValueAtTime(gain * a, t + .003); g.gain.exponentialRampToValueAtTime(.0001, t + d); o.connect(g).connect(out); o.start(t); o.stop(t + d + .02); } };
  const stop = () => { if (!on) return; on = false; clearInterval(timer); out.gain.cancelScheduledValues(ctx.currentTime); out.gain.setTargetAtTime(0, ctx.currentTime, .05); setTimeout(() => out.disconnect(), 400); };
  const tick = () => {
    if (!on) return; const now = ctx.currentTime - start;
    while (i < lines.length && lines[i].at * unit < now + 1) { const l = lines[i++], t0 = start + l.at * unit; for (const n of l.notes) tine(n.midi + 12, Math.max(ctx.currentTime, t0 + n.at * unit), .2); for (const c of l.chords) c.midi.forEach((m, j) => tine(m + 12, Math.max(ctx.currentTime, t0 + (c.at + j * .12) * unit), .07)); }
    while (shown < lines.length && lines[shown].at * unit <= now) { const l = lines[shown++]; onCue({ ...l, seconds: l.len * unit }); }
    if (now > lines.total * unit + 1.2) { stop(); onEnd?.(); }
  };
  const timer = setInterval(tick, 40); return stop;
};
window.Song = { play, lines };
}
