"""Build only public site files. Never execute archived submissions."""
import re, json, shutil, zipfile, sys
from hashlib import sha256
from pathlib import Path
from activity import ROOT, DATA, dump, refresh


OUT=ROOT.parent/'_site'
CODE=ROOT.parent/'code'
SKILL=ROOT/'csp-cpp-style'
OJ={'codeforces':'Codeforces','atcoder':'AtCoder','icpc':'ICPC','ccpc':'CCPC','nowcoder':'牛客','luogu':'洛谷','usaco':'USACO','xiaosai':'校赛','hdu':'HDU','qoj':'QOJ','bytecamp2026':'ByteCamp'}
TPL=ROOT/'templates'
HEADER='#include<bits/stdc++.h>\nusing namespace std;\ntypedef long long ll;\n'
def read(name):
    return json.loads((DATA/name).read_text())

def identify(path,legacy):
    name=path.as_posix()
    oj=path.parts[0]
    stem=path.stem.upper().strip()
    if name in legacy:return legacy[name][:2]
    if path.parent.name=='solutions':return stem.split('__')[0],''
    if oj=='luogu':return re.sub(r'(?<=\d)B$','',stem),''
    if oj=='atcoder' and re.fullmatch('(abc|arc|agc)[0-9]+',path.parent.name):return path.parent.name.upper()+stem[0],''
    if oj=='codeforces' and re.fullmatch(r'\d+',path.parent.name):return 'CF'+path.parent.name+stem.split('-')[0],''
    if oj=='qoj' and len(path.parts)==2:return 'QOJ'+stem.removeprefix('QOJ'),''
    if oj=='codeforces' and re.fullmatch(r'CF\d+[A-Z]\d*',stem):return stem,''
    if oj=='codeforces' and path.parent.name.startswith('cf'):oj='ROUND'
    if oj=='nowcoder':oj='NC'
    if oj=='xiaosai':oj='CAMPUS'
    if len(path.parts)==1:return 'AC-AUTOMATON','AC 自动机'
    if path.parent.name=='hanjia3' and stem=='D':return 'NC-HANJIA3-D-DFS','网格路径练习'
    if re.fullmatch('[A-Z](?:STD|[2-9])',stem):stem=stem[0]
    return '-'.join([oj,*path.parts[1:-1],stem]).upper().replace(' ',''),''

def main():
    if '--refresh' in sys.argv:refresh(DATA/'activity.json',True)
    if OUT.exists():shutil.rmtree(OUT)
    shutil.copytree(ROOT/'web',OUT)
    (OUT/'data').mkdir()
    (OUT/'content').mkdir()
    (OUT/'.nojekyll').touch()
    shutil.copy(DATA/'activity.json',OUT/'data')
    legacy=read('legacy.json')
    articles=read('articles.json')
    links=read('links.json')
    aliases=read('aliases.json')
    for post in [*articles.values(),*links]:
        keys=aliases.get(post.get('source'))
        if keys:post['aliases']=keys
    activity=read('activity.json')
    catalog={}
    sources={}
    embedded={}
    for p in sorted(CODE.rglob('*'),key=lambda p:('solutions' not in p.parts,str(p))):
        if p.suffix not in ('.cpp','.cc','.c','.py','.rs','.java','.kt','.go') or not p.stat().st_size or p.is_symlink():continue
        rel=p.relative_to(CODE)
        key,title=identify(rel,legacy)
        group=OJ.get(rel.parts[0],'其他')
        entry=catalog.setdefault(key,dict(id=key,title=title,oj=group,files=[]))
        name=rel.as_posix()
        if key=='ARC098D':entry['aliases']=['ABC098D','arc098_b']
        if key=='QOJ23665':entry['aliases']=['QOJ4616J','4616/j']
        if name in legacy and len(legacy[name])>2:
            entry['url']='https://atcoder.jp/contests/'+rel.parent.name+'/tasks/'+legacy[name][2]
        entry['files'].append(name)
        sources[name]=p.read_text()
    for r in activity['cf']+activity['at']:
        if r[2] in catalog:
            entry=catalog[r[2]]
            entry['last']=max(entry.get('last',0),r[1])
            if not entry['title']:entry['title']=r[3]
    for p in (ROOT/'content').glob('*.md'):
        if p.stem not in articles:
            articles[p.stem]=dict(title=p.read_text().splitlines()[0].lstrip('# '),tags=[],date='',summary='')
    for k,x in articles.items():
        if not re.fullmatch('[A-Za-z0-9_-]+',k):raise ValueError(k)
        x.pop('codeHash',None)
        x.pop('mdHash',None)
        x['id']=k
        x.setdefault('ids',[k])
        for key in x['ids']:
            if key not in catalog and x.get('standalone'):
                catalog[key]=dict(id=key,title=x['title'],oj=x.get('oj','其他'),files=[])
            if key not in catalog:raise ValueError(f'题解 {k} 缺少对应源码 {key}')
            entry=catalog[key]
            if 'article' in entry:raise ValueError(f'{key} 已关联其他文章')
            entry.update(article=k,tags=x['tags'])
            if x.get('aliases'):entry['aliases']=list(dict.fromkeys(entry.get('aliases',[])+x['aliases']))
            if x.get('file') in entry['files']:
                entry['files'].remove(x['file'])
                entry['files'].insert(0,x['file'])
            if x.get('url'):entry['url']=x['url']
            if not entry['title']:entry['title']=x['title']
            if x.get('oj'):entry['oj']=x['oj']
            x['oj']=entry['oj']
        md=(ROOT/'content'/(k+'.md')).read_text()
        if not x.get('standalone') and not re.search(r'^```(?:cpp|c\+\+|python|py)\s*$',md,re.I|re.M):
            name=catalog[x['ids'][0]]['files'][0]
            lang='python' if name.endswith('.py') else 'cpp'
            md+='\n\n## 代码\n\n```'+lang+'\n'+sources[name].strip()+'\n```\n'
        target=OUT/'content'/(k+'.md')
        original=ROOT/'content'/(k+'.md')
        if md==original.read_text():shutil.copyfile(original,target)
        else:target.write_text(md)
        # Collections and alternative solutions can contain additional code
        # without a reliable one-to-one mapping to a specific problem number.
        known={sources[name].strip() for i in x['ids'] for name in catalog[i]['files']}
        for num,body in enumerate(re.findall(r'^```(?:cpp|c\+\+|python|py)[ \t]*\n(.*?)^```[ \t]*$',md,re.I|re.M|re.S),1):
            if not body.strip() or body.strip() in known:continue
            embedded.setdefault(k,{})[str(num)]=body
            known.add(body.strip())
        if k in embedded:
            catalog[x['ids'][0]]['blocks']=list(embedded[k])
    external=[]
    for x in links:
        key=x['id']
        if key in catalog:
            entry=catalog[key]
            if x.get('url'):entry['url']=x['url']
            if 'article' in entry:continue
            entry['source']=x['source']
            if x.get('aliases'):entry['aliases']=list(dict.fromkeys(entry.get('aliases',[])+x['aliases']))
            entry['tags']=x.get('tags',[])
        external.append(x)
    for x in catalog.values():
        if not x['title']:x['title']=x['files'][0].split('/')[-2]+' · '+x['files'][0].split('/')[-1]
    templates=json.loads((TPL/'index.json').read_text())
    assert len({x['id'] for x in templates})==len(templates)
    for t in templates:
        assert re.fullmatch('[a-z0-9-]+',t['id'])
        t['code']=(TPL/(t['id']+'.cpp')).read_text()
    (OUT/'xcpc-templates.hpp').write_text(HEADER+'\n'+'\n'.join(x['code'] for x in templates))
    with zipfile.ZipFile(OUT/'csp-cpp-style.zip','w',zipfile.ZIP_DEFLATED) as z:
        for p in sorted(SKILL.rglob('*')):
            if p.is_file() and p.suffix in ('.md','.cpp'):z.write(p,p.relative_to(ROOT))
    dump(OUT/'data'/'catalog.json',dict(problems=sorted(catalog.values(),key=lambda x:x.get('last',0),reverse=True),
        articles=sorted(articles.values(),key=lambda x:x['date'],reverse=True),links=external,templates=templates,files=len(sources)))
    dump(OUT/'data'/'code.json',sources)
    dump(OUT/'data'/'blocks.json',embedded)
    # Keep the browser's JS, data and stylesheet from different deploys separate.
    digest=sha256()
    for f in sorted(OUT.rglob('*')):
        if f.is_file() and f.suffix in ('.js','.json','.css','.md'):
            digest.update(f.read_bytes())
    rev=digest.hexdigest()[:14]
    page=OUT/'index.html'
    html=page.read_text()
    for name in ('style.css','app.js','icons.js'):
        html=html.replace('"'+name+'"','"'+name+'?v='+rev+'"')
    page.write_text(html)
    print('Indexed',sum(map(len,embedded.values())),'additional article code blocks')
    print('Built',len(sources),'source files,',len(catalog),'entries,',len(articles),'articles,',len(external),'links')
if __name__=='__main__':main()
