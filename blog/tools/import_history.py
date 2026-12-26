"""Import reviewed public XCPC history from one or more UTF-8 JSON arrays.

Each row needs url, title and type="原创". Zhihu also needs author="孤注一智".
Optional fields are date (YYYY-MM-DD), id, problem (URL), tags and body
(Markdown). Review source ownership, publication status and scope before import.
This local tool neither fetches, executes nor publishes the supplied material.
"""

import argparse
from collections import Counter
from datetime import date
from hashlib import sha256
import ast
import json
import os
from pathlib import Path
import re
from tempfile import NamedTemporaryFile
from urllib.parse import urlsplit

from build import ROOT, DATA, CODE, read


AUTHORS = {
    'CSDN': ('小衣同学', 'https://blog.csdn.net/Code92007/article/details/'),
    'ZHIHU': ('孤注一智', 'https://zhuanlan.zhihu.com/p/'),
}
PLATFORMS = [
    (r'CF\d', 'Codeforces', 'codeforces'),
    (r'(?:A[BRG]C|TUPC)\d|AT-', 'AtCoder', 'atcoder'),
    (r'[PU]\d', '洛谷', 'luogu'),
    (r'NC[-\d]', '牛客', 'nowcoder'),
    (r'UVA\d', 'UVa', 'uva'),
    (r'PE\d', 'Project Euler', 'euler'),
    (r'GPLT-', '天梯赛', 'gplt'),
    (r'DYM\d', 'Daimayuan', 'daimayuan'),
]
TOPICS = {
    '动态规划': r'dp|动态规划|背包|状压|数位和|记忆化',
    '数据结构': r'树状数组|线段树|并查集|平衡树|分块|[Ss][Tt]表|主席树|树链剖分|单调[栈队]|李超树|二叉树|树套树|笛卡尔树|[Ss]play|RMQ',
    '图论': r'最短[路径]|图论|最小生成树|网络流|最大流|费用流|欧拉回路|欧拉路径|二分图|生成树|连通|拓扑|Tarjan|Dijkstra|SPFA|Dinic|Kruskal|[Ll][Cc][Aa]|点分治|树的直径',
    '字符串': r'字典树|字符串|自动机|后缀数组|回文|KMP|Manacher|trie',
    '数学': r'数学|数论|组合|概率|期望|容斥|多项式|卷积|素数|高斯消元|逆元|阶乘|同余|莫比乌斯|欧拉筛|线性筛|GCD|FFT|NTT',
    '计算几何': r'计算几何|凸包|解析几何|半平面交|旋转卡壳',
    '搜索': r'剪枝|枚举|搜索|[BD]FS',
    '博弈': r'博弈|SG函数',
    '构造': r'构造|构图',
    '贪心': r'贪心',
    '二分': r'二分(?!图)',
    '双指针': r'双指针|尺取',
    '前缀和': r'前缀和|差分',
    '交互': r'交互',
    '模拟': r'模拟',
    '思维': r'思维题|思维\+',
}
SKIP = re.compile(r'转载|翻译自|私密|会员专享|粉丝专享|关注后可见|仅自己可见|付费文章|未发布|草稿|近期比赛网址')
UNSAFE = re.compile(
    r'<(?:script|iframe|form|object|embed)\b|javascript\s*:|(?:^|\n)\s*(?:Cookie|Authorization):|'
    r'gh[pousr]_[\w]{25,}|-----BEGIN [A-Z ]*PRIVATE KEY|/Users/|/private/tmp/|'
    r'请登录后查看|请完成安全验证|登录后继续阅读|扫码解锁|关注博主即可阅读全文|需要验证后继续',
    re.I,
)
FENCE = re.compile(r'^```(cpp|c\+\+|py|python)[ \t]*\r?\n(.*?)^```[ \t]*\r?$', re.I | re.M | re.S)


def platform(key, title):
    for pat, label, folder in PLATFORMS:
        if re.match(pat, key):
            return label, folder
    named = re.match(r'(UOJ|QOJ|HDU|POJ|ZOJ|BZOJ|FZU|CSU|UESTC|SWUST|DLUTOJ|LA|LOJ|CH|SPOJ|HYDRO)\d', key)
    if named:
        return named[1], named[1].lower()
    for token, label, folder in [
        (r'牛客|nowcoder|wannafly', '牛客', 'nowcoder'),
        (r'codeforces', 'Codeforces', 'codeforces'),
        (r'atcoder', 'AtCoder', 'atcoder'),
        (r'蓝桥', '蓝桥杯', 'lanqiao'),
        (r'ICPC|ACM-ICPC', 'ICPC', 'icpc'),
        (r'CCPC', 'CCPC', 'ccpc'),
        (r'力扣|LeetCode', 'LeetCode', 'leetcode'),
        (r'CCF|CSP', 'CSP', 'csp'),
        (r'板子|模板|知识[点总整]', '算法笔记', 'notes'),
    ]:
        if re.search(token, title, re.I):
            return label, folder
    return 'XCPC', 'xcpc'


def parse(row):
    if not isinstance(row, dict) or row.get('type') != '原创':
        raise ValueError('未核实原创')
    source = row.get('url', '')
    for site, (author, prefix) in AUTHORS.items():
        if re.fullmatch(re.escape(prefix) + r'[0-9]{5,24}', source):
            break
    else:
        raise ValueError('来源不在允许范围')
    if row.get('author', author if site == 'CSDN' else '') != author:
        raise ValueError('作者不匹配')
    title = row['title'].strip()
    if not title or len(title) > 400 or re.search(r'[\r\n<>]', title) or SKIP.search(title) or UNSAFE.search(title):
        raise ValueError('标题或公开范围待复核')
    key = (row.get('id') or site + '-' + source.rsplit('/', 1)[1]).upper()
    if not re.fullmatch(r'[A-Z0-9][A-Z0-9_-]{1,90}', key) or '__' in key:
        raise ValueError('题号无效')
    when = row.get('date') or ''
    if when:
        when = date.fromisoformat(when).isoformat()
    tags = row.get('tags') or []
    if not isinstance(tags, list) or any(not isinstance(t, str) or len(t) > 80 or re.search(r'[<>\n\r]', t) for t in tags):
        raise ValueError('标签无效')
    if not tags:
        if re.search('板子|模板|知识整理|知识总结', title):
            tags = ['模板']
        tags += [t for t, pattern in TOPICS.items() if re.search(pattern, title, re.I)]
    oj, folder = platform(key, title)
    entry = dict(id=key, title=title, source=source, author=author, date=when, oj=oj,
                 tags=list(dict.fromkeys(tags))[:5])
    problem = row.get('problem')
    if problem:
        parts = urlsplit(problem)
        if (parts.scheme == 'https' and parts.hostname and not parts.username and not parts.password
                and not re.search(r'[\s<>]|(?:token|auth|signature|session)=', problem, re.I)):
            entry['url'] = problem
    return entry, folder


def program(body):
    """Select the first complete program. Do not run archived code."""
    for match in FENCE.finditer(body):
        lang, code = match.groups()
        if lang.lower() in ('cpp', 'c++'):
            if re.search(r'^\s*#\s*include\b', code, re.M) and re.search(r'\bmain\s*\(', code) and '}' in code:
                return 'cpp', code
        else:
            try:
                ast.parse(code)
            except (ValueError, SyntaxError):
                continue
            if re.search(r'\b(?:input|print|main|solve)\s*\(|\bsys\.(?:stdin|stdout)\b', code):
                return 'py', code
    return None


def import_history(paths, dry_run=False):
    articles = read('articles.json')
    initial_links = read('links.json')
    taken = set(articles)
    for meta in articles.values():
        taken.update(meta.get('ids', []))
    taken.update(p.stem for p in (ROOT / 'content').glob('*.md'))
    published = {meta['source'] for meta in articles.values() if meta.get('source')}
    # Remove redundant references to existing on-site articles, keeping curated link cards.
    links = {x['id']: x for x in initial_links if x['id'] not in taken and x['source'] not in published}
    linked = {v['source']: k for k, v in links.items()}
    stats = Counter()
    writes = {}
    for path in paths:
        rows = json.loads(path.read_text(encoding='utf-8-sig'))
        if not isinstance(rows, list):
            raise ValueError(f'{path} 应为 JSON 数组')
        for row in rows:
            try:
                entry, folder = parse(row)
            except (KeyError, AttributeError, ValueError, TypeError) as exc:
                stats['未核实或无效'] += 1
                print(f'跳过记录 {path.name} · {exc}')
                continue
            key, source = entry['id'], entry['source']
            old = links.get(key)
            if (key in taken or source in published or
                    (old and old['source'] != source) or linked.get(source, key) != key):
                stats['已有稿件或来源冲突'] += 1
                continue
            if old:
                # Keep the original hand-edited title, tags and problem URL.
                entry.update({k:v for k,v in old.items() if v})
            body = row.get('body')
            if body and (not isinstance(body, str) or len(body.strip()) < 100 or
                         body.count('```') % 2 or UNSAFE.search(body)):
                stats['正文待复核'] += 1
                body = None
            if not body:
                if not old:
                    stats['新增外链'] += 1
                links[key] = entry
                linked[source] = key
                continue

            target = ROOT / 'content' / (key + '.md')
            article = {k: v for k, v in entry.items() if k != 'id'}
            body = FENCE.sub(lambda m: re.sub(r'[ \t]+$', '', m[0], flags=re.M), body)
            label = 'CSDN' if source.startswith(AUTHORS['CSDN'][1]) else '知乎'
            credit = f"作者 {entry['author']} · [{label} 原文]({source})"
            doc = (body.rstrip() + '\n\n---\n\n' + credit + '\n').encode('utf-8')
            article.update(format='richtext', imported='richtext', mdHash=sha256(doc).hexdigest(),
                           summary='原文存档')
            code = None if row.get('multi') or row.get('standalone') else program(body)
            if code:
                suffix, text = code
                rel = Path(folder) / 'solutions' / (key + '__post.' + suffix)
                src = CODE / rel
                if (src.exists() or src.is_symlink() or CODE.resolve() not in src.resolve().parents):
                    stats['源码路径冲突'] += 1
                    continue
                raw = text.encode('utf-8')
                article.update(file=rel.as_posix(), codeHash=sha256(raw).hexdigest())
                writes[src] = raw
            else:
                article['standalone'] = True
                stats['无独立程序'] += 1
            writes[target] = doc
            articles[key] = article
            taken.add(key)
            published.add(source)
            links.pop(key, None)
            stats['新增全文'] += 1
    ordered = sorted(links.values(), key=lambda item: item.get('date', ''), reverse=True)
    if len({a['source'] for a in ordered}) != len(ordered):
        raise ValueError('外链原文重复')
    for dest in writes:
        if dest.is_symlink() or dest.exists() or ROOT.parent.resolve() not in dest.resolve().parents:
            raise ValueError(f'拒绝覆盖路径 {dest}')
    if not dry_run:
        for dest, data in writes.items():
            dest.parent.mkdir(parents=True, exist_ok=True)
            with dest.open('xb') as out:
                out.write(data)
        for name, content in [('articles.json', articles), ('links.json', ordered)]:
            dst = DATA / name
            raw = (json.dumps(content, ensure_ascii=False, indent=2) + '\n').encode()
            if dst.read_bytes() != raw:
                with NamedTemporaryFile(dir=DATA, delete=False) as handle:
                    handle.write(raw)
                os.chmod(handle.name, 0o644)
                os.replace(handle.name, dst)
    print(dict(stats), f'共 {len(articles)} 篇站内题解、{len(ordered)} 篇外站原文')
    return stats


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('records', type=Path, nargs='+', help='经核实的公开题解 records.json')
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args()
    import_history(args.records, args.dry_run)
