"""Public submissions only. Persistent baseline + last good Pages snapshot."""
import json, re, time, urllib.request, sys
from pathlib import Path
from datetime import datetime, timezone, timedelta
from collections import Counter

ROOT=Path(__file__).resolve().parents[1]
DATA=ROOT/'data'
AT='https://kenkoooo.com/atcoder/'
CF='https://codeforces.com/api/'
LIVE='https://code92007.github.io/cpc/data/'
ZONE=timezone(timedelta(hours=8))

def fetch(url):
    req=urllib.request.Request(url,headers={'User-Agent':'Yzm007-cpc/1.0 (+https://github.com/Code92007/cpc)'})
    with urllib.request.urlopen(req,timeout=30) as res:
        return json.load(res)

def stamp():
    return datetime.now(ZONE).strftime('%Y-%m-%d %H:%M')

def dump(path,data):
    path.write_text(json.dumps(data,ensure_ascii=False,separators=(',',':'))+'\n')

def cf_group(cid,name):
    if cid>=100000:return 'Gym'
    if 'Educational' in name:return 'Educational'
    if 'Global Round' in name:return 'Global'
    if 'ICPC' in name:return 'ICPC'
    d=re.findall(r'Div\.?\s*(\d)',name)
    return 'Div. '+ '+'.join(d) if d else '其他'

def cf_normalize(rows,contests):
    names={r['id']:r['name'] for r in contests}
    verdicts=dict(OK='AC',WRONG_ANSWER='WA',TIME_LIMIT_EXCEEDED='TLE',COMPILATION_ERROR='CE',
        RUNTIME_ERROR='RE',MEMORY_LIMIT_EXCEEDED='MLE',PRESENTATION_ERROR='PE',IDLENESS_LIMIT_EXCEEDED='ILE',
        OUTPUT_LIMIT_EXCEEDED='OLE',SKIPPED='SKIP')
    result=[]
    for r in rows:
        p=r['problem']
        cid=p.get('contestId') or r.get('contestId')
        if not cid or not any(m['handle'].lower()=='yzm007' for m in r['author']['members']):continue
        kind=r['author']['participantType']
        match=cf_group(cid,names.get(cid,'')) if kind in ('CONTESTANT','OUT_OF_COMPETITION','VIRTUAL') else ''
        v=r.get('verdict') or 'TESTING'
        result.append([r['id'],r['creationTimeSeconds'],'CF'+str(cid)+p['index'],p['name'],r['programmingLanguage'],verdicts.get(v,v),str(cid),match])
    return result

def at_normalize(rows,problems,contests,mapping):
    indices={(p['contest_id'],p['problem_id']):p['problem_index'] for p in mapping}
    info={p['id']:p for p in problems}
    timing={r['id']:(r['start_epoch_second'],r['duration_second']) for r in contests}
    result=[]
    for r in rows:
        if r['user_id']!='SSDUT_Yzm007':continue
        cid=r['contest_id']
        task=r['problem_id']
        p=info.get(task,{})
        idx=indices.get((cid,task)) or task.split('_')[-1]
        key=(cid+idx).upper() if re.fullmatch(r'(?:abc|arc|agc)\d+',cid) else 'AT-'+task.upper()
        tm=r['epoch_second']
        start,span=timing.get(cid,(0,0))
        match=''
        if start<=tm<start+span and 0<span<=86400:
            match=cid[:3].upper() if cid[:3] in ['abc','arc','agc','ahc'] else '其他'
        result.append([r['id'],tm,key,p.get('name',task),r['language'],r['result'],cid,match,task])
    return result

def recent_at(prev):
    since=max([0]+[r[1] for r in prev])-86400*3
    since=max(0,since)
    rows=[]
    for _ in range(30):
        page=fetch(AT+f'atcoder-api/v3/user/submissions?user=SSDUT_Yzm007&from_second={since}')
        if not isinstance(page,list):raise ValueError('AtCoder response')
        if not page:break
        rows.extend(page)
        since=max(p['epoch_second'] for p in page)+1
        if len(page)<500:break
        time.sleep(1.3)
    if not rows:return []
    time.sleep(1.3)
    p=fetch(AT+'resources/problems.json')
    time.sleep(1.3)
    c=fetch(AT+'resources/contests.json')
    if not p or not c:raise ValueError('Missing AtCoder resources')
    time.sleep(1.3)
    return at_normalize(rows,p,c,fetch(AT+'resources/contest-problem.json'))

def recent_cf():
    r=fetch(CF+'user.status?handle=Yzm007')['result']
    time.sleep(2.2)
    c=fetch(CF+'contest.list?gym=false')['result']
    return cf_normalize(r,c)

def refresh(path,live=False):
    data=json.loads((DATA/'activity.json').read_text())
    if live:
        try:
            before=fetch(LIVE+'activity.json')
            if len(before.get("atContests",[]))>len(data["atContests"]):data["atContests"]=before["atContests"]
            for key in ('cf','at'):
                if len(before[key])>=len(data[key]) and before['updated'][key]>=data['updated'][key]:
                    data[key]=before[key]
                    data['updated'][key]=before['updated'][key]
        except Exception as exc:
            print('No previous deployment:',type(exc).__name__)
    for key in ('cf','at'):
        try:
            old={r[0]:r for r in data[key]}
            rows=recent_cf() if key=='cf' else recent_at(data['at'])
            if key=='cf' and len(rows)<len(old)*.95:raise ValueError('incomplete history')
            old.update({r[0]:r for r in rows})
            data[key]=sorted(old.values(),key=lambda r:(r[1],r[0]),reverse=True)
            data['updated'][key]=stamp()
            print(key,len(old),data['updated'][key])
        except Exception as exc:
            print(f'::warning::{key} unavailable ({exc}), keeping {data["updated"][key]}')
    try:
        history=at_history(fetch('https://atcoder.jp/users/SSDUT_Yzm007/history/json'))
        if len(history)>=len(data.get('atContests',[])):data['atContests']=history
    except Exception as exc:
        print(f'::warning::AtCoder contest history unavailable ({exc})')
    dump(path,data)

def at_history(rows):
    result=[]
    for r in rows:
        key=r['ContestScreenName'].split('.')[0]
        label=key[:3].upper()
        tm=int(datetime.fromisoformat(r['EndTime']).timestamp())
        result.append([key,tm,label if label in ('ABC','ARC','AGC','AHC') else '其他'])
    return result

if __name__=='__main__':
    refresh(DATA/'activity.json','--live' in sys.argv)
