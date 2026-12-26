from build import OUT, CODE
import json, zipfile
def data(key):return json.loads((OUT/'data'/(key+'.json')).read_text())
catalog=data('catalog')
code=data('code')
act=data('activity')
problems={p['id']:p for p in catalog['problems']}
assert len(problems)==len(catalog['problems'])
assert {f for p in problems.values() for f in p['files']}==set(code)
assert all((CODE/f).read_text()==s for f,s in code.items())
assert 'codeforces/cf1140/g.cpp' in problems['CF2295G']['files']
assert problems['CF757F']['article']=='CF757F'
assert problems['CF1732C1']['article']==problems['CF1732C2']['article']
for a in catalog['articles']:
    content=(OUT/'content'/(a['id']+'.md')).read_text()
    for k in a['ids']:
        assert problems[k]['article']==a['id']
        if a.get('standalone'):continue
        assert any(code[f].strip() in content for f in problems[k]['files']), k
for key in ('at','cf'):
    rows=act[key]
    assert len(rows)>1000 and len({r[0] for r in rows})==len(rows)
    assert all(r[1]>0 and r[2] and r[5] for r in rows)
with zipfile.ZipFile(OUT/'csp-cpp-style.zip') as f:
    assert f.testzip() is None and 'csp-cpp-style/SKILL.md' in f.namelist()
assert not any(p.suffix in ('.py','.in','.out') for p in OUT.rglob('*'))
blocks=data('blocks')
for p in problems.values():
    for number in p.get('blocks',[]):
        text=blocks[p['article']][number]
        assert text.strip() and text in (OUT/'content'/(p['article']+'.md')).read_text()
        assert not any(code[f].strip()==text.strip() for f in p['files'])
assert sum(len(x) for x in blocks.values())==sum(len(x.get('blocks',[])) for x in problems.values())
print('All checks passed')
