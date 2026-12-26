"""Import one published article or its original Markdown into the local worktree.
No browser credentials, commits, or publishing side effects are handled here.
"""
import argparse
from hashlib import sha256
import json
import re
from datetime import date
from pathlib import Path
from build import ROOT, DATA, CODE, OJ, read

def digest(path):
    return sha256(path.read_bytes()).hexdigest() if path.is_file() else None

def save(path, value):
    path.parent.mkdir(exist_ok=True,parents=True)
    tmp=path.with_suffix(path.suffix+'.tmp')
    tmp.write_bytes(value)
    tmp.replace(path)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('key',help='题号，如 CF757F 或 ABC488E')
    ap.add_argument('markdown',type=Path)
    ap.add_argument('--source',required=True)
    ap.add_argument('--oj',choices=OJ,required=True)
    ap.add_argument('--date',type=date.fromisoformat,required=True)
    ap.add_argument('--title',required=True)
    ap.add_argument('--problem-url')
    ap.add_argument('--summary')
    ap.add_argument('--tags',nargs='*')
    ap.add_argument('--format',choices=('markdown','richtext'),default='markdown')
    ap.add_argument('--block',type=int,help='有多段代码时指定完整程序的序号，从 1 开始')
    ap.add_argument('--replace',action='store_true',help='允许更新同一来源的已导入题解')
    args=ap.parse_args()
    key=args.key.upper()
    if not re.fullmatch(r'[A-Z0-9][A-Z0-9_-]{1,90}',key) or '__' in key:ap.error('题号格式不受支持')
    if not re.fullmatch(r'https://(?:blog\.csdn\.net/Code92007/article/details/|zhuanlan\.zhihu\.com/p/)\d+',args.source):ap.error('需要指定账号的公开文章链接')
    if args.problem_url and not args.problem_url.startswith('https://'):ap.error('原题链接必须为 HTTPS')
    raw=args.markdown.read_bytes()
    md=raw.decode('utf-8-sig').replace('\r\n','\n')
    if len(md)<120 or re.search(r'请登录后查看|请完成安全验证|/Users/|/private/tmp/|<script\b|^Cookie:|gh[pousr]_[\w]{25,}',md,re.I|re.M):ap.error('缺少公开正文，或含不适合公开的内容')
    blocks=re.findall(r'^```(cpp|c\+\+|python|py)[^\n]*\n(.*?)^```[ \t]*$',md,re.M|re.S|re.I)
    current=read('articles.json')
    old=current.get(key,{})
    target=ROOT/'content'/(key+'.md')
    if target.exists() and (not args.replace or old.get('source')!=args.source or not old.get('imported')):
        ap.error('已有手工维护或不同来源的文章，不能覆盖')
    if old and (not args.replace or old.get('source')!=args.source or not old.get('imported')):
        ap.error('仅支持更新由本工具导入的同一来源')
    if old and (not old.get('mdHash') or digest(target)!=old['mdHash']):
        ap.error('本地题解已改动或缺失，请人工合并')
    if old.get('file') and (not old.get('codeHash') or digest(CODE/old['file'])!=old['codeHash']):
        ap.error('本地源码已改动或缺失，请人工合并')
    if any(k!=key and (key in v.get('ids',[]) or v.get('source')==args.source) for k,v in current.items()):ap.error('题号或原文已关联其他文章')
    new={**old,'source':args.source,'title':args.title,'date':args.date.isoformat(),
         'imported':args.format,'mdHash':sha256(raw).hexdigest(),'tags':args.tags if args.tags is not None else old.get('tags',[]),
         'summary':args.summary or old.get('summary','')}
    if args.problem_url:new['url']=args.problem_url
    if len(blocks)>1 and args.block is None:ap.error('请用 --block 指明独立源码对应的代码块')
    if blocks:
        n=args.block if args.block is not None else 1
        if n<1 or n>len(blocks):ap.error('代码块序号超出范围')
        lang,program=blocks[n-1]
        if not program.strip():ap.error('代码块为空')
        suffix='py' if lang.lower().startswith('py') else 'cpp'
        src=CODE/args.oj/'solutions'/(key+'__post.'+suffix)
        new['file']=src.relative_to(CODE).as_posix()
        if src.exists() and old.get('file')!=new['file']:ap.error('已有其他来源的同名源码')
        if old.get('file') and old['file']!=new['file']:ap.error('代码语言或 OJ 已变更，请人工核对')
        new['codeHash']=sha256(program.encode()).hexdigest()
        save(src,program.encode())
    else:
        if old.get('file'):ap.error('此次内容缺少原有代码块，可能未加载完整')
        from build import identify
        legacy=read('legacy.json')
        if not any(identify(f.relative_to(CODE),legacy)[0]==key for f in CODE.rglob('*') if f.suffix in ('.cpp','.py') and f.stat().st_size):
            ap.error('文章无代码块且未在 CPC 中找到题号，保留外链')
    current[key]=new
    save(target,raw)
    save(DATA/'articles.json',(json.dumps(current,indent=2,ensure_ascii=False)+'\n').encode())
    print('已导入',key,'，原稿字节未改动。请构建、校验后发布。')
if __name__=='__main__':main()
