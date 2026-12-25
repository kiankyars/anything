// Cross-stitch motifs: day k's gift drawn on a k x k grid, so that it fits a k x k patch exactly.
// '.' is the patch's own cloth colour. One letter = one thread colour.
{
const THREAD = {
  R: '#c4122f', D: '#7f0d22', W: '#fffaf5', G: '#14614a', L: '#8cc3a4', Y: '#f3b52f', O: '#e8762d',
  K: '#231a24', P: '#f6bfa8', B: '#2c6c9e', I: '#cde6ef', N: '#7a4a2b',
};
const MOTIF = {
  1: { bg: 'Y', px: ['Y'] },
  2: { bg: 'B', px: ['W.', 'WW'] },
  3: { bg: 'G', px: ['.R.', 'OW.', '.WW'] },
  4: { bg: 'W', px: ['.KK.', 'YKKK', '.KKK', '..O.'] },
  5: { bg: 'R', px: ['.YYY.', 'Y...Y', 'Y...Y', 'Y...Y', '.YYY.'] },
  6: { bg: 'G', px: ['.WW...', 'OWW...', '..W...', '..WWWW', '..WWW.', '...O..'] },
  7: { bg: 'B', px: ['..WW...', '.OWW...', '...W...', '..WW.W.', '.WWWWWW', '.WWWWW.', 'I.I.I.I'] },
  8: { bg: 'I', px: ['.Y....Y.', 'KWWWWWWK', '.WKWWKW.', '.WWWWKK.', '.PPPPPP.', '.PKPPKP.', '.PPPPPP.', '..RYYR..'] },
  9: { bg: 'D', px: ['...NNN...', '...NPN...', 'P...P...P', '.P.WWW.P.', '..PWWWP..', '...YYY...', '..WWWWW..', '.WWWWWWW.', 'WWWWWWWWW'] },
  10: { bg: 'W', px: ['....RR....', 'P..RRRR..P', '.G..PP..G.', '..GGGGGG..', '...GGGG...', '...YYYY...', '...GGGG...', '.GGG..GGG.', 'KG......GK', 'K........K'] },
  11: { bg: 'G', px: ['...........', 'YYOOYYOOYY.', 'YYOOYYOOYY.', 'RRRRRRRRRR.', 'YYOOYYOOYY.', 'YYOOYYOOYY.', 'YYOOYYOO...', 'YYOOYY..WWW', 'YYOO....W..', 'YY.....WW..', '.......WW..'] },
  12: { bg: 'R', px: ['............', '.Y........Y.', '..Y......Y..', '...Y.WW.Y...', '..WWWWWWWW..', '.WWWWWWWWWW.', '.YYYYYYYYYY.', '.GWGGWWGGWG.', '.GGWWGGWWGG.', '.GWGGWWGGWG.', '.YYYYYYYYYY.', '..YYYYYYYY..'] },
};
const shade = (hex, f) => { const n = parseInt(hex.slice(1), 16), c = s => Math.max(0, Math.min(255, Math.round(((n >> s) & 255) * f + (f > 1 ? 255 * (f - 1) * .35 : 0)))); return `rgb(${c(16)},${c(8)},${c(0)})`; };
const stitch = (g, x, y, s, hex) => {            // one cross stitch in the cell with corner (x,y) and side s
  const p = s * .2, q = s - p;
  g.fillStyle = shade(hex, .62); g.fillRect(x, y, s, s);
  g.lineCap = 'round'; g.lineWidth = s * .36;
  g.strokeStyle = shade(hex, .84); g.beginPath(); g.moveTo(x + p, y + p); g.lineTo(x + q, y + q); g.stroke();
  g.strokeStyle = shade(hex, 1.06); g.beginPath(); g.moveTo(x + q, y + p); g.lineTo(x + p, y + q); g.stroke();
};
const patch = (g, k, x, y, s) => {               // the whole k x k patch
  const m = MOTIF[k];
  for (let r = 0; r < k; r++) for (let c = 0; c < k; c++) {
    const ch = m.px[r][c]; stitch(g, x + c * s, y + r * s, s, THREAD[ch === '.' ? m.bg : ch]);
  }
};
const sprite = (m, px, swap = {}) => {           // motif number, or rows of letters, on a transparent ground; px = size of one stitch
  const rows = typeof m === 'number' ? MOTIF[m].px : m, c = document.createElement('canvas'), g = c.getContext('2d');
  c.width = rows[0].length * px; c.height = rows.length * px;
  rows.forEach((r, y) => [...r].forEach((ch, x) => { if (ch !== '.') stitch(g, x * px, y * px, px, swap[ch] || THREAD[ch] || ch); })); return c;
};
window.Stitch = { THREAD, MOTIF, stitch, patch, shade, sprite };
}
