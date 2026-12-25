// Small shared helpers for the interactive parts. Every toy is a function (root, data, kit) => cleanup.
{
const C = { felt: '#0f4737', deep: '#0a3529', light: '#1c6a54', white: '#fffaf5', red: '#e5405a', gold: '#f3b52f', ice: '#cde6ef', blue: '#5fb0e5',
  pink: '#f6bfa8', orange: '#f08a3c', ink: '#231a24', dim: 'rgba(255,250,245,.72)', line: 'rgba(255,250,245,.22)' };
const reduced = matchMedia('(prefers-reduced-motion: reduce)').matches;

const el = (tag, props = {}, ...kids) => {
  const e = document.createElement(tag);
  for (const [k, v] of Object.entries(props)) {
    if (k === 'class') e.className = v; else if (k === 'style') e.style.cssText = v;
    else if (k.startsWith('on')) e.addEventListener(k.slice(2), v); else if (v === true) e.setAttribute(k, ''); else if (v !== false && v != null) e.setAttribute(k, v);
  }
  e.append(...kids.filter(k => k != null)); return e;
};
const button = (label, onclick, cls = '') => el('button', { type: 'button', class: cls, onclick }, label);
const btns = (...b) => el('div', { class: 'btns' }, ...b);
// "Board size  [-] 9 [+]" ; values is an array ; onchange(value, index)
const stepper = (label, values, index, onchange, show = String) => {
  const out = el('output'), dec = button('−', () => go(i - 1), 'alt'), inc = button('+', () => go(i + 1), 'alt'); let i = index;
  dec.setAttribute('aria-label', 'Less: ' + label); inc.setAttribute('aria-label', 'More: ' + label);
  const paint = () => { out.textContent = show(values[i]); dec.disabled = i <= 0; inc.disabled = i >= values.length - 1; };
  const go = j => { if (j < 0 || j >= values.length) return; i = j; paint(); onchange(values[i], i); };
  paint(); const e = el('div', { class: 'btns' }, el('span', {}, label), el('span', { class: 'step' }, dec, out, inc)); e.set = j => { i = j; paint(); }; return e;
};
// one of several: choice(['Flat', 'Wreath'], 0, (index, label) => ...)
const choice = (labels, index, onchange) => {
  const all = labels.map((l, i) => button(l, () => { set(i); onchange(i, l); }, 'alt')), set = j => all.forEach((b, i) => b.setAttribute('aria-pressed', i === j));
  set(index); const e = btns(...all); e.set = set; return e;
};
// slider('Speed', 40, 200, 100, value => ..., value => value + ' beats a minute')
const slider = (label, min, max, value, oninput, show = String, step = 1) => {
  const out = el('output', {}, show(value)), r = el('input', { type: 'range', min, max, step, value, oninput: () => { out.textContent = show(+r.value); oninput(+r.value); } });
  const e = el('label', {}, el('span', {}, label + ' ', out), r); e.set = v => { r.value = v; out.textContent = show(v); }; return e;
};
// a canvas as wide as its parent. draw(g, w, h) works in CSS pixels. ratio = height/width, or a function (w) => h.
const canvas = (ratio, draw, label = '') => {
  const e = el('canvas', label ? { role: 'img', 'aria-label': label } : { 'aria-hidden': 'true' }), g = e.getContext('2d'); let w = 0, h = 0;
  const redraw = () => { if (!w) return; const d = Math.min(3, devicePixelRatio || 1); g.setTransform(d, 0, 0, d, 0, 0); g.clearRect(0, 0, w, h); draw(g, w, h); };
  const size = () => { const nw = e.parentElement ? e.clientWidth : 0; if (nw < 34) return; const nh = Math.round(typeof ratio === 'function' ? ratio(nw) : nw * ratio);
    if (nw === w && nh === h) return; w = nw; h = nh; const d = Math.min(3, devicePixelRatio || 1); e.style.height = h + 'px'; e.width = Math.round(w * d); e.height = Math.round(h * d); redraw(); };
  const ro = new ResizeObserver(size); ro.observe(e);
  return { el: e, redraw, resize: () => { w = 0; size(); }, stop: () => ro.disconnect(), get w() { return w; }, get h() { return h; },
    at: ev => { const b = e.getBoundingClientRect(); return [(ev.clientX - b.left) * w / b.width, (ev.clientY - b.top) * h / b.height]; } };
};
// animation loop: fn(secondsSinceStart, dt); pauses while the tab is hidden; one failed frame does not end it; returns stop()
const loop = fn => { let on = true, t = 0, last = 0; const f = now => { if (!on) return; requestAnimationFrame(f); const dt = last ? Math.min(.1, (now - last) / 1000) : 0; last = now; t += dt; fn(t, dt); }; requestAnimationFrame(f); return () => { on = false; }; };
const wait = ms => new Promise(r => setTimeout(r, ms));
const fmt = n => { const s = String(n), m = s.match(/^(-?)(\d+)(.*)$/); return m && m[2].length > 4 ? m[1] + m[2].replace(/\B(?=(\d{3})+$)/g, ',') + m[3] : s; };
const rng = seed => () => { seed |= 0; seed = seed + 0x6D2B79F5 | 0; let t = Math.imul(seed ^ seed >>> 15, 1 | seed); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };

// sound: call sound() inside a tap handler; it returns { ctx, now, bell, pluck, drum } or null
let ctx = null;
const sound = () => {
  const A = window.AudioContext || window.webkitAudioContext; if (!A) return null;
  // on an iPhone the ring switch would mute this; whoever taps a sound button wants to hear it
  if (!ctx) { try { if (navigator.audioSession) navigator.audioSession.type = 'playback'; } catch { /* older phones */ } ctx = new A(); const c = ctx.createDynamicsCompressor(); c.connect(ctx.destination); ctx.out = c; }
  if (ctx.state !== 'running') ctx.resume();                    // also after a phone call ('interrupted')
  const tone = (f, t, dur, gain, type = 'sine') => { const o = ctx.createOscillator(), a = ctx.createGain(); o.type = type; o.frequency.value = f; a.gain.setValueAtTime(0, t); a.gain.linearRampToValueAtTime(gain, t + .004); a.gain.exponentialRampToValueAtTime(.0001, t + dur); o.connect(a).connect(ctx.out); o.start(t); o.stop(t + dur + .05); return o; };
  return { ctx, get now() { return ctx.currentTime; },
    bell: (f, t = ctx.currentTime, gain = .22) => { for (const [r, a, d] of [[.5, .5, 2.6], [1, 1, 2], [1.19, .5, 1.5], [1.5, .3, 1.2], [2, .55, 1], [2.52, .22, .7], [3.01, .16, .5], [4.1, .1, .35]]) tone(f * r, t, d, gain * a * .5); },
    pluck: (f, t = ctx.currentTime, gain = .2, dur = .5) => { tone(f, t, dur, gain, 'triangle'); tone(f * 2, t, dur * .5, gain * .35); },
    drum: (f, t = ctx.currentTime, gain = .5) => { const o = tone(f * 1.9, t, .22, gain); o.frequency.setValueAtTime(f * 1.9, t); o.frequency.exponentialRampToValueAtTime(f, t + .06); } };
};
window.Kit = { C, reduced, el, button, btns, stepper, choice, slider, canvas, loop, wait, fmt, rng, sound };
window.Toys = {}; window.Figs = {}; window.Checks = {}; window.Data = {};
}
