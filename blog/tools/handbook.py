"""Build the A4 template book with ReportLab. Run --check in CI without dependencies.

Fonts default to macOS. Supply HANDBOOK_CN, HANDBOOK_BOLD and HANDBOOK_MONO
as TrueType font paths with optional #face_index to use other installed fonts.
"""
from argparse import ArgumentParser
from hashlib import sha256
import json
import os
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
DIR = ROOT / 'templates'
PDF = ROOT / 'web/xcpc-templates.pdf'
SIGNATURE = DIR / 'handbook.sha256'
HEADER = ('#include<bits/stdc++.h>', 'using namespace std;', 'typedef long long ll;')
WIDTH, HEIGHT = 210 * 72 / 25.4, 297 * 72 / 25.4
PAD, GAP = 28, 18
COL = (WIDTH - PAD * 2 - GAP) / 2
TOP, BOTTOM = HEIGHT - 42, 40
LINE = 9.52
INK, DIM, RULE = '#16282A', '#425B58', '#BDD1CA'
GREEN, MINT, DARK = '#00634E', '#EEF6F2', '#102320'
SITE = 'https://code92007.github.io/cpc/'


def fingerprint():
    sources = [Path(__file__), DIR / 'index.json', *sorted(DIR.glob('*.cpp'))]
    h = sha256()
    for src in sources:
        h.update(src.name.encode() + b'\0' + src.read_bytes() + b'\0')
    return h.hexdigest() + '  sources\n' + sha256(PDF.read_bytes()).hexdigest() + '  xcpc-templates.pdf\n'


def load():
    rows = json.loads((DIR / 'index.json').read_text())
    if len({r['id'] for r in rows}) != len(rows):
        raise ValueError('Duplicate template IDs')
    # Keep neighboring examples and long definitions on the same spread.
    order = ('bit dsu segtree trie basis rmq compress prefix modpow comb sieve blocks '
             'dijkstra topo color kruskal dinic mcmf hld lca kmp ac suffix sam '
             'digit cht minplus hull matrix ntt').split()
    rank = {key: i for i, key in enumerate(order)}
    rows.sort(key=lambda r: rank.get(r['id'], len(rank)))
    groups = list(dict.fromkeys(r['group'] for r in rows))
    rows.sort(key=lambda r: groups.index(r['group']))
    for i, row in enumerate(rows, 1):
        row['no'] = f'{i:02}'
        row['lines'] = (DIR / (row['id'] + '.cpp')).read_text().splitlines()
        lines = []
        for s in re.split(r'(?<=;)\s+', row['example']):
            if lines and len(lines[-1]) + len(s) < 51:
                lines[-1] += ' ' + s
            else:
                lines.append(s)
        row['demo'] = lines
        row['label'] = 31 + len(lines) * 9
    return rows


def fit(rows):
    """Find good column breaks, keeping functions together whenever possible."""
    # For each viable start, enumerate column endings and their split costs.
    edges = {}
    end = (len(rows), 0)
    pending = [(0, 0)]
    while pending:
        start = pending.pop()
        if start in edges or start == end:
            continue
        i, a = start
        used = 0
        edges[start] = []
        while i < len(rows):
            row = rows[i]
            source = row['lines']
            used += (18 if a else row['label']) + (13 if used else 0)
            limit = int((TOP - BOTTOM - used) / LINE)
            if limit < 1:
                break
            for b in range(a + 12, min(len(source) - 11, a + limit + 1)):
                if not source[b].strip() or source[b].lstrip().startswith(('}', 'else')):
                    continue
                depth = (len(source[b]) - len(source[b].lstrip())) // 4
                penalty = 10 + depth * depth + (0 if source[b-1].strip() == '}' else 6)
                nxt = (i, b)
                edges[start].append((nxt, used + (b-a) * LINE, penalty))
                pending.append(nxt)
            used += (len(source) - a) * LINE
            if used > TOP - BOTTOM:
                break
            i, a = i+1, 0
            edges[start].append(((i, 0), used, 0))
            pending.append((i, 0))

    dp = {(0, 0): (0, [])}
    best = None
    for count in range(1, len(rows)*4+1):
        new = {}
        for start, (score, steps) in dp.items():
            for nxt, height, penalty in edges.get(start, ()):
                # Crossing a physical page costs more than moving to its other column.
                cost = score + ((TOP - BOTTOM - height) / 110) ** 2
                if penalty:
                    cost += penalty + (9 if count % 2 == 0 else 0)
                if nxt not in new or new[nxt][0] > cost:
                    new[nxt] = cost, steps + [(start, nxt, height)]
        dp = new
        if end in dp:
            score, steps = dp[end]
            cost = score + 130 * ((count+1)//2) + (35 if count%2 else 0)
            if best is None or cost < best[0]:
                best = cost, steps
        if not dp or (best and 130*((count+1)//2) > best[0]):
            break
    if best is None:
        raise ValueError('No usable column breaks')
    columns = []
    for col, (start, stop, used) in enumerate(best[1]):
        parts = []
        i, a = start
        while (i, a) < stop:
            row = rows[i]
            if not a:
                row['page'] = col // 2 + 2
            b = stop[1] if i == stop[0] else len(row['lines'])
            parts.append((row, a, b))
            i, a = i+1, 0
        columns.append((parts, used))
    return columns


def fonts():
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    for name, key, default in [
        ('CN', 'HANDBOOK_CN', 'STHeiti Light.ttc#1'),
        ('Bold', 'HANDBOOK_BOLD', 'STHeiti Medium.ttc#1'),
        ('Mono', 'HANDBOOK_MONO', 'Menlo.ttc#0'),
    ]:
        path = os.getenv(key, '/System/Library/Fonts/' + default)
        path, _, face = path.partition('#')
        pdfmetrics.registerFont(TTFont(name, path, subfontIndex=int(face or 0)))


class Book:
    def __init__(self, path, pages):
        from reportlab.pdfgen.canvas import Canvas
        from reportlab.pdfbase import pdfmetrics
        from reportlab.lib.colors import HexColor
        self.pdf = Canvas(str(path), pagesize=(WIDTH, HEIGHT), invariant=True, pageCompression=1)
        self.pdf.setTitle('Yzm007 的 XCPC 模板手册')
        self.pdf.setAuthor('Yzm007')
        self.pdf.setSubject('GNU C++17 竞赛模板与调用示例')
        self.color = HexColor
        self.width = pdfmetrics.stringWidth
        self.glyphs = {f: pdfmetrics.getFont(f).face.charWidths for f in ['CN', 'Bold', 'Mono']}
        self.pages = pages
        self.group = None

    def text(self, x, y, s, face='CN', sz=9, color=INK, right=False, scale=1, limit=None):
        if face in self.glyphs:
            missing = {c for c in s if ord(c) not in self.glyphs[face]}
            if missing:
                raise ValueError(f'{face} lacks {missing}')
        w = self.width(s, face, sz) * scale
        if limit and w > limit:
            raise ValueError(f'Line too wide ({w:.2f} > {limit:.2f}): {s}')
        x -= w if right else 0
        obj = self.pdf.beginText(x, y)
        obj.setFont(face, sz)
        obj.setFillColor(self.color(color))
        obj.setHorizScale(100 * scale)
        obj.textOut(s)
        self.pdf.drawText(obj)
        return x + w

    def line(self, x, y, u, v, color=RULE, weight=0.55):
        self.pdf.setStrokeColor(self.color(color))
        self.pdf.setLineWidth(weight)
        self.pdf.line(x, y, u, v)

    def box(self, x, y, w, h, color=MINT):
        self.pdf.setFillColor(self.color(color))
        self.pdf.rect(x, y, w, h, stroke=0, fill=1)

    def footer(self, page):
        right = WIDTH - PAD
        self.line(PAD, 32, right, 32)
        self.text(PAD, 17, 'code92007.github.io/cpc', 'Mono', 7.8, DIM)
        self.pdf.linkURL(SITE + '#/templates', (PAD, 12, PAD+120, 29), relative=0)
        if page > 1:
            self.text(right-67, 17, '返回目录', 'CN', 8.2, GREEN, True)
            self.pdf.linkRect('', 'toc', (right-110, 11, right-62, 29), relative=0, thickness=0)
        self.text(right, 17, f'{page:02} / {self.pages:02}', 'Mono', 8.4, INK, True)
        self.pdf.showPage()

    def cover(self, rows):
        c = self.pdf
        right = WIDTH - PAD
        c.bookmarkPage('toc')
        c.addOutlineEntry('目录', 'toc')
        self.box(PAD, HEIGHT-44, 19, 19, GREEN)
        self.text(PAD+3, HEIGHT-37.5, '>_', 'Mono', 10, '#FFFFFF')
        self.text(PAD+25, HEIGHT-38, 'Yzm007', 'Helvetica-Bold', 12, INK)
        self.text(right, HEIGHT-38, 'GNU C++17', 'Mono', 9.4, GREEN, True)
        self.line(PAD, HEIGHT-54, right, HEIGHT-54)
        self.text(PAD, HEIGHT-91, 'XCPC 模板手册', 'Bold', 26)
        self.text(PAD+190, HEIGHT-89, '目录', 'Bold', 15, GREEN)
        groups = {}
        for r in rows:
            groups.setdefault(r['group'], []).append(r)
        summary = f"{len(groups)} 类    /    {len(rows)} 份模板    /    {self.pages} 页"
        self.text(right, HEIGHT-89, summary, 'CN', 10, DIM, True)
        items = list(groups.items())
        def units(array):
            return sum(1.65 + len(a) for _, a in array)
        cut = min(range(1, len(items)), key=lambda i: abs(units(items[:i])-units(items[i:])))
        top, low = HEIGHT - 122, 155
        for col, subset in enumerate([items[:cut], items[cut:]]):
            x, y = PAD + col*(COL+GAP), top
            num = sum(len(group) for _, group in subset)
            step = (top-low) / (num+1.65*len(subset)-0.7)
            if step < 15:
                raise ValueError('Too many entries for one contents page')
            for group, templates in subset:
                self.box(x, y-2, 2.5, 12.5, GREEN)
                self.text(x+8, y, group, 'Bold', 11.6, GREEN)
                self.text(x+COL-1, y, f'{len(templates)} 份', 'CN', 8, DIM, True)
                y -= step*1.12
                for r in templates:
                    self.text(x, y, r['no'], 'Mono', 8, DIM)
                    end = self.text(x+20, y, r['title'], 'CN', 10.1, INK, limit=COL-55)
                    c.setDash(1, 2)
                    self.line(end+6, y+2, x+COL-21, y+2, '#9FB3AE')
                    c.setDash()
                    self.text(x+COL, y, f"{r['page']:02}", 'Mono', 9.1, INK, True)
                    c.linkRect('', r['id'], (x, y-4, x+COL, y+12), relative=0, thickness=0)
                    y -= step
                y -= 0.53*step
        self.box(PAD, 51, WIDTH-2*PAD, 87)
        self.text(PAD+12, 117, '公共头', 'Bold', 10.6, GREEN)
        self.text(PAD+57, 117, '写一次即可', 'CN', 8.6, DIM)
        for i, s in enumerate(HEADER):
            self.text(PAD+12, 100-16*i, s, 'Mono', 9.2)
        x = PAD+COL+GAP
        self.text(x, 117, '使用约定', 'Bold', 10.6, GREEN)
        for i, s in enumerate(['下标从 1 开始时，容量 N 要大于最大下标。',
                               '大型结构体放在全局，或在声明时加 static。',
                               '复杂度用斜线分开时，依次为预处理和单次查询。']):
            self.text(x, 100-16*i, s, 'CN', 8.7, INK, limit=COL-8)
        self.footer(1)

    def title(self, r, x, y, cont):
        title = r['title'] + ('  ·  续' if cont else '')
        self.text(x, y-10, r['no'], 'Helvetica-Bold', 10.2, GREEN)
        end = self.text(x+18, y-10, title, 'Bold', 11.3)
        cost = r.get('cost', '') if not cont else r['group']
        self.text(x+COL, y-10, cost, 'CN', 8.4, GREEN, True, limit=x+COL-end-7)
        if cont:
            return y-18
        c = self.pdf
        c.bookmarkPage(r['id'], fit='XYZ', left=x-5, top=y+6, zoom=0)
        if self.group != r['group']:
            self.group = r['group']
            c.addOutlineEntry(self.group, r['id'], level=0)
        c.addOutlineEntry(r['title'], r['id'], level=1)
        self.text(x, y-22, r.get('note', ''), 'CN', 8.45, DIM, limit=COL)
        self.box(x, y-28-len(r['demo'])*9, COL, 3+len(r['demo'])*9)
        self.text(x+3, y-33.5, '例', 'Bold', 7.6, GREEN)
        for j, s in enumerate(r['demo']):
            self.text(x+16, y-33.5-j*9, s, 'Mono', 7.8, DARK, limit=COL-18)
        return y-r['label']

    def page(self, page, pair):
        right = WIDTH - PAD
        labels = list(dict.fromkeys(r['group'] for parts, _ in pair for r, a, b in parts))
        self.text(PAD, HEIGHT-23, 'Yzm007', 'Helvetica-Bold', 9.6, GREEN)
        self.text(PAD+46, HEIGHT-23, '/   XCPC 模板手册', 'CN', 8.6, INK)
        self.text(right, HEIGHT-23, '   /   '.join(labels), 'CN', 8.6, DIM, True)
        self.line(PAD, HEIGHT-31, right, HEIGHT-31)
        self.line(WIDTH/2, BOTTOM, WIDTH/2, TOP, '#D7E0DD', 0.5)
        for col, (parts, used) in enumerate(pair):
            x, y = PAD + col*(COL+GAP), TOP
            count = sum(b-a for r, a, b in parts)
            lead = min(11.5, LINE + (TOP-BOTTOM-used)/count)
            sz = min(8.75, lead*0.87)
            longest = max(self.width(s, 'Mono', sz) for r, a, b in parts
                          for s in r['lines'][a:b] if s.isascii())
            scale = min(1, (COL-1)/max(longest, 1))
            if scale < 0.84:
                raise ValueError('Reflow a long source line before printing')
            for i, (r, a, b) in enumerate(parts):
                if i:
                    self.line(x, y-5, x+COL, y-5)
                    y -= 13
                y = self.title(r, x, y, a>0)
                for s in r['lines'][a:b]:
                    if s.isascii():
                        self.text(x, y-sz, s, 'Mono', sz, DARK, scale=scale, limit=COL)
                    else:
                        self.text(x, y-sz, s, 'CN', sz, DIM, limit=COL)
                    y -= lead
            if y < BOTTOM-0.01:
                raise ValueError(f'Page {page}, column {col+1} exceeds the printable area')
        self.footer(page)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='Verify source and PDF digests only')
    args = parser.parse_args()
    if args.check:
        if not PDF.exists() or not SIGNATURE.exists() or SIGNATURE.read_text() != fingerprint():
            raise SystemExit('Run python3 blog/tools/handbook.py and commit the PDF and its checksum.')
        print('PDF and template sources match.')
        return
    fonts()
    rows = load()
    columns = fit(rows)
    pages = 1 + (len(columns)+1)//2
    book = Book(PDF, pages)
    book.cover(rows)
    for i in range(0, len(columns), 2):
        book.page(i//2 + 2, columns[i:i+2])
    book.pdf.save()
    SIGNATURE.write_text(fingerprint())
    print(f'{len(rows)} templates, {pages} pages, {PDF.name}')


if __name__ == '__main__':
    main()
