// Tests the page like an impatient visitor: opens all 14 presents on three screens, presses every button once, runs every
// "Check it" and looks for errors, things that stick out, and buttons too small for a thumb. Also the line about today.
//
//   node site/test.js              the page in site/        (needs Playwright and its Chromium: npm install playwright)
//   node site/test.js packed       twelve-days.html, the single file
//   node site/test.js site 07 star       only some of the presents
//
// About a minute on four cores. The exit code is 0 only if nothing was found.
const { chromium } = require('playwright'), path = require('path');
const [what = 'site', ...only] = process.argv.slice(2), root = path.join(__dirname, '..');
const URL = 'file://' + path.join(root, what === 'packed' ? 'twelve-days.html' : 'site/index.html');
const KEYS = [...Array.from({ length: 12 }, (_, i) => String(i + 1).padStart(2, '0')), 'star', 'lights'].filter(k => !only.length || only.includes(k));
const SCREENS = [{ width: 390, theme: 'light', checks: true }, { width: 360, theme: 'dark' }, { width: 1280, theme: 'light' }];
const idOf = key => /^\d/.test(key) ? 'day-' + +key : key;
let faults = 0; const report = (ok, text) => { faults += !ok; console.log((ok ? 'ok     ' : 'FAULT  ') + text); };

const open = async (browser, { width, theme }, more = {}) => {
  const context = await browser.newContext({ viewport: { width, height: 800 }, colorScheme: theme, isMobile: width < 800, hasTouch: width < 800, ...more }), page = await context.newPage(); page.faults = [];
  page.on('pageerror', e => page.faults.push('error: ' + e.message)); page.on('console', m => m.type() === 'error' && page.faults.push('console: ' + m.text())); page.on('requestfailed', r => page.faults.push('not loaded: ' + r.url()));
  return page;
};
const measure = page => page.evaluate(() => {
  const out = document.documentElement.scrollWidth - document.documentElement.clientWidth, seen = e => { const r = e.getBoundingClientRect(); return r.width > 0 && r.height > 0; };
  const small = [...document.querySelectorAll('.toy button, .check button, .why button, #sing')].filter(e => seen(e) && (e.getBoundingClientRect().height < 43 || e.getBoundingClientRect().width < 43)).map(e => e.textContent.trim() || e.getAttribute('aria-label'));
  return [out > 0 ? `sticks out by ${out} px` : '', small.length ? 'small buttons: ' + small.join(', ') : ''].filter(Boolean);
});

const visit = async (browser, screen, key) => {
  const page = await open(browser, screen), id = idOf(key), found = new Set(); let pressed = 0, checked = '';
  await page.goto(URL + '#' + id); await page.waitForFunction(id => { const t = document.querySelector(`#${id} .toy .in`); return t && !t.querySelector('.wait') && t.children.length; }, id, { timeout: 20000 }).catch(() => found.add('the game did not start'));
  for (const f of await measure(page)) found.add(f);
  for (const box of ['.toy', '.why']) {
    const done = [];                                      // names of the buttons already pressed; buttons may come, go and change their names
    for (let i = 0; i < 40; i++) {
      const name = await page.evaluate(([sel, done]) => { const b = [...document.querySelectorAll(sel + ' button')].find(b => b.offsetParent && !b.disabled && !done.includes(b.textContent.trim() + (b.getAttribute('aria-label') || '')));
        if (!b) return null; const name = b.textContent.trim() + (b.getAttribute('aria-label') || ''); b.click(); return name; }, [`#${id} ${box}`, done]);
      if (name === null) break; done.push(name); pressed++; await page.waitForTimeout(90);
    }
    for (const f of await measure(page)) found.add(f);
  }
  if (screen.checks) {
    await page.click(`#${id} .check button`); await page.waitForFunction(id => /Done in|stopped with an error/.test(document.querySelector(`#${id} .check ul`).textContent), id, { timeout: 170000 }).catch(() => found.add('the check did not finish'));
    const [yes, no] = await page.evaluate(id => ['yes', 'no'].map(c => [...document.querySelectorAll(`#${id} .check li.${c}`)].map(e => e.textContent)), id); checked = `, ${yes.length} results confirmed`; if (!yes.length) found.add('the check confirmed nothing'); no.forEach(t => found.add('the check says no: ' + t));
  }
  await page.click(`#${id} a.back`); await page.waitForTimeout(150); page.faults.forEach(f => found.add(f));
  report(!found.size, `${screen.width} ${screen.theme} ${key}: ${pressed} buttons pressed${checked}${found.size ? ' | ' + [...found].join(' | ') : ''}`); await page.context().close();
};

const today = async (browser, [date, line]) => {
  const page = await open(browser, SCREENS[0], { timezoneId: 'America/Los_Angeles' }); await page.clock.setFixedTime(new Date(date)); await page.goto(URL); await page.waitForTimeout(300);
  const got = await page.evaluate(() => { const e = document.querySelector('.today'); return e.hidden ? '' : e.textContent; }), found = [...await measure(page), ...page.faults];
  report(got === line && !found.length, `${date}: ${got || 'no line about today'}${found.length ? ' | ' + found.join(' | ') : ''}`); await page.context().close();
};
const DATES = [['2026-12-24T23:59:00-08:00', ''], ['2026-12-25T00:00:00-08:00', 'Today is the first day of Christmas. Open a partridge in a pear tree'], ['2026-12-31T23:59:00-08:00', 'Today is the seventh day of Christmas. Open seven swans a-swimming'],
  ['2027-01-01T00:00:00-08:00', 'Today is the eighth day of Christmas. Open eight maids a-milking'], ['2027-01-05T23:59:00-08:00', 'Today is the twelfth day of Christmas. Open twelve drummers drumming'], ['2027-01-06T00:00:00-08:00', '']];

(async () => {
  const browser = await chromium.launch(), jobs = [...SCREENS.flatMap(s => KEYS.map(k => () => visit(browser, s, k))), ...(only.length ? [] : DATES.map(d => () => today(browser, d)))];
  await Promise.all(Array.from({ length: 4 }, async () => { while (jobs.length) await jobs.shift()().catch(e => report(false, e.message.split('\n')[0])); }));
  await browser.close(); console.log(faults ? faults + ' faults' : 'Nothing found.'); process.exit(faults ? 1 : 0);
})();
