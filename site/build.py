#!/usr/bin/env python3
"""Assemble the site. Plain text in, plain HTML out:
   site/days.json + site/pages/*.html + days/*/data.json  ->  site/index.html, site/data/*.js
   python3 site/build.py          rebuild, and write twelve-days.html, one self-contained file for offline use
   python3 site/build.py --text      only the page itself, leave site/data alone
   python3 site/build.py --only 07   the page itself and the data of one present"""
import json, os, pathlib, re, sys, base64, html
def write(path, text):  # never leaves a half-written file behind
    tmp = path.with_name(f'.{path.name}.{os.getpid()}'); tmp.write_text(text, 'utf8'); os.replace(tmp, path)
S = pathlib.Path(__file__).resolve().parent; R = S.parent
D = json.loads((S / 'days.json').read_text('utf8'))
days, trim = D['days'], D['tree']
allp = days + trim
esc = html.escape
dark = {'W': ('#fffaf5', '#2b1117'), 'Y': ('#f3b52f', '#2b1117'), 'I': ('#cde6ef', '#17303c'), 'R': ('#a30f27', '#fffaf5'), 'D': ('#7f0d22', '#fffaf5'), 'G': ('#14614a', '#fffaf5'), 'B': ('#235a85', '#fffaf5'), 'K': ('#231a24', '#fffaf5')}
def name(d): return re.sub(r'(\S+-\S+)', r'<span class="nb">\1</span>', esc(d['title']))  # "a-milking" stays on one line
def pic(d): return f'<canvas data-k="{d["k"]}" aria-hidden="true"></canvas>' if 'k' in d else f'<canvas data-scene="{d["id"]}" aria-hidden="true"></canvas>'
def verse(d): return f'<li><a href="#{d["id"]}">{pic(d)}<div><strong>{name(d)}</strong><span>{d["fact"]}</span></div></a></li>'
def page(i, d):
    body = S / 'pages' / (d['key'] + '.html'); text = body.read_text('utf8') if body.exists() else '<div class="text"><p>Coming.</p></div>'
    b, on = dark[d['cloth']]; prev, nxt = allp[i - 1] if i else None, allp[i + 1] if i + 1 < len(allp) else None
    turn = (f'<a href="#{prev["id"]}">Before<b>{name(prev)}</b></a>' if prev else '<a href="#">Back to<b>All the presents</b></a>') + (f'<a href="#{nxt["id"]}">Next<b>{name(nxt)}</b></a>' if nxt else '<a href="#">Back to<b>All the presents</b></a>')
    return f'''<article class="day" id="{d["id"]}" data-key="{d["key"]}" hidden>
<header class="band" style="--b:{b};--on:{on}"><div class="wrap"><a class="back" href="#">All the presents</a>
<div class="row">{pic(d)}<div><p class="when">{esc(d["when"])}</p><h1 tabindex="-1">{name(d)}</h1></div></div></div></header>
{text.strip()}
<nav class="turn" aria-label="Other presents">{turn}</nav>
</article>'''
t = (S / 'template.html').read_text('utf8')
t = t.replace('<!--VERSES-->', '\n'.join(map(verse, days))).replace('<!--TREE-->', '\n'.join(map(verse, trim))).replace('<!--DAYS-->', '\n\n'.join(page(i, d) for i, d in enumerate(allp)))
t = t.replace('<a href="http', '<a target="_blank" rel="noopener" href="http')
# the three typefaces travel inside a stylesheet, so that they load wherever the page is shown
FONTS = [('Jacquard 24', 'jacquard24', ''), ('Schibsted Grotesk', 'schibsted', 'font-weight:400 900;'), ('Schibsted Grotesk', 'schibsted-italic', 'font-weight:400 900;font-style:italic;')]
fonts = '\n'.join('@font-face{font-family:"%s";%sfont-display:swap;src:url(data:font/woff2;base64,%s) format("woff2")}' % (name, more, base64.b64encode((S / 'fonts' / (f + '.woff2')).read_bytes()).decode()) for name, f, more in FONTS) + '\n'
if not (S / 'css/fonts.css').exists() or (S / 'css/fonts.css').read_text('utf8') != fonts: write(S / 'css/fonts.css', fonts)
write(S / 'index.html', t)
(S / 'data').mkdir(exist_ok=True)
only = sys.argv[sys.argv.index('--only') + 1] if '--only' in sys.argv else None
for d in allp:
    f = R / 'days' / d['folder'] / 'data.json'
    if f.exists() and '--text' not in sys.argv and only in (None, d['key']): write(S / 'data' / (d['key'] + '.js'), f'Data[{json.dumps(d["key"])}] = {json.dumps(json.loads(f.read_text("utf8")), separators=(",", ":"), ensure_ascii=False)};\n')
if '--text' not in sys.argv and not only:
    one = t
    for f in ('css/fonts.css', 'css/style.css'): one = one.replace(f'<link rel="stylesheet" href="{f}">', '<style>' + (S / f).read_text('utf8') + '</style>')
    lazy = {p: (S / p).read_text('utf8') for d in allp for p in (f'data/{d["key"]}.js', f'js/toys/{d["key"]}.js', f'js/figs/{d["key"]}.js') if (S / p).exists()}
    pack = '<script>window.PACK=' + json.dumps(lazy, ensure_ascii=False).replace('</', '<\\/') + '</script>\n'
    one = re.sub(r'<script src="([^"]+)"></script>', lambda m: '<script>' + (S / m[1]).read_text('utf8').replace('</script', '<\\/script') + '</script>', one)
    one = one.replace('<!--PACK-->', pack); write(R / 'twelve-days.html', one); print('packed', len(one) // 1024, 'KB')
print('built', len(t) // 1024, 'KB,', sum((S / 'pages' / (d['key'] + '.html')).exists() for d in allp), 'pages')
