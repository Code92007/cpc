'use strict';
const $=s=>document.querySelector(s), $$=s=>Array.from(document.querySelectorAll(s));
const esc=s=>String(s??'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
function ico(key,size=18){
 return `<svg width="${size}" height="${size}" viewBox="0 0 24 24" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round" fill="none" aria-hidden="true">${icons[key]||''}</svg>`
}
const pages={'':'首页',articles:'题解',templates:'模板库',search:'代码搜索',lists:'题单',activity:'做题动态'};
const main=$('#main'), fmt=n=>n.toLocaleString('en-US'), title='Yzm007 的 XCPC 博客';
const enc=encodeURIComponent, url=(u,html,cls='')=>/^https:\/\//.test(u||'')?`<a target="_blank" rel="noopener noreferrer" href="${esc(u)}" class="${cls}">${html}</a>`:'';
const textDate=t=>new Date(t*1000+28800000).toISOString().slice(0,16).replace('T',' ');
const today=()=>textDate(Date.now()/1000).slice(0,10);
const repo='https://github.com/Code92007/cpc', tijing='https://tijing.wannafly.cn/';
const cfLogo='<span class="cficon"><i></i><i></i><i></i></span>';
const social=`<div class="social">${url('https://codeforces.com/profile/Yzm007',cfLogo+'Codeforces')}${url('https://atcoder.jp/users/SSDUT_Yzm007','<span class="atlogo">Aᵗ</span>AtCoder')}${url('https://blog.csdn.net/Code92007','<span class="cslogo">C</span>CSDN')}${url('https://www.zhihu.com/people/gu-zhu-yi-zhi-44/posts','<span class="zhlogo">知</span>知乎')}</div>`;
const section=(h,p,extra='')=>`<div class="sectionTitle"><div><h1>${esc(h)}</h1>${p?`<p class="muted">${p}</p>`:''}</div>${extra}</div>`;
const heading=(i,h,extra='')=>`<div class="heading"><h2>${ico(i,21)}${esc(h)}</h2>${extra}</div>`;
const more=(dest,label='查看全部')=>`<a class="more" href="#/${dest}">${label}${ico('arrow-right',15)}</a>`;
const empty=(note='没有匹配的记录')=>`<div class="empty">${esc(note)}</div>`;
const field=(ph,val='',cls='')=>`<label class="input ${cls}">${ico('search',19)}<input type="search" id="query" aria-label="${ph}" placeholder="${ph}" value="${esc(val)}" autocomplete="off" spellcheck="false"></label>`;
const options=(arr,current)=>arr.map(x=>`<option ${x==current?'selected':''}>${esc(x)}</option>`).join('');
const tabs=(obj,active,type='tab')=>`<div class="tabs">${Object.entries(obj).map(([k,v])=>`<button data-${type}="${esc(k)}" aria-pressed="${active===k}" class="${active===k?'chosen':''}">${esc(v)}</button>`).join('')}</div>`;
const bind=(selector,fn)=>$$(selector).forEach(e=>e.onclick=()=>fn(e));
const buildQuery=new URL(document.currentScript.src).search;
const request=async path=>{let res=await fetch(path+buildQuery);if(!res.ok)throw Error('无法加载 '+path);return res};
const json=path=>request('data/'+path+'.json').then(r=>r.json());
let db,act,submissions,problems,articles,sources,codePromise,routeToken=0,toastTimer;
function toast(s){$('#toast').textContent=s;$('#toast').hidden=false;clearTimeout(toastTimer);toastTimer=setTimeout(()=>$('#toast').hidden=true,2000)}
let blocks={};
function loadCode(){
 return codePromise??=Promise.all([json('code'),json('blocks')]).then(([files,extra])=>{
   blocks=extra;sources=files;return files
 }).catch(err=>{codePromise=null;throw err})
}
function theme(mode){document.documentElement.dataset.theme=mode;$('#theme').innerHTML=ico(mode==='dark'?'sun':'moon',21);try{localStorage.theme=mode}catch{}}
theme(document.documentElement.dataset.theme||'light');
$('#theme').onclick=()=>theme(document.documentElement.dataset.theme==='dark'?'light':'dark');
$('#up').onclick=()=>scrollTo({top:0,behavior:'smooth'});
$$('[data-icon]').forEach(e=>e.outerHTML=ico(e.dataset.icon,16));
if(!/Mac|iPhone|iPad/.test(navigator.platform))$('kbd').textContent='Ctrl K';
document.addEventListener('keydown',e=>{
 if((e.key.toLowerCase()==='k'&&(e.ctrlKey||e.metaKey))||(e.key==='/'&&!e.target.matches('input,textarea,select'))){
  e.preventDefault();if(location.hash.startsWith('#/search')&&$('#query'))$('#query').select();else location.hash='/search';
 }
});
function platform(src){return src?.includes('zhihu.com')?'知乎':src?.includes('csdn.net')?'CSDN':'本站'}
function problemURL(p){
 if(p.url)return p.url;
 let m=p.id.match(/^CF(\d+)([A-Z]\d*)$/);
 if(m)return `https://codeforces.com/${+m[1]>99999?'gym':'contest'}/${m[1]}/problem/${m[2]}`;
 if(/^QOJ\d+$/.test(p.id))return 'https://qoj.ac/problem/'+p.id.slice(3);
 if(/^[PU]\d+$/.test(p.id))return 'https://www.luogu.com.cn/problem/'+p.id;
 if((m=p.id.toLowerCase().match(/^((?:abc|arc|agc)\d+)([a-z]+)$/)))return `https://atcoder.jp/contests/${m[1]}/tasks/${m[1]}_${m[2]}`;
}
function subURL(s,problem=false){
 const r=s.row, cid=r[6];
 if(s.cf)return `https://codeforces.com/${+cid>99999?'gym':'contest'}/${cid}/${problem?'problem/'+r[2].slice(2+cid.length):'submission/'+r[0]}`;
 return `https://atcoder.jp/contests/${cid}/${problem?'tasks/'+r[8]:'submissions/'+r[0]}`;
}
function subTitle(s){
 let t=`<span class="id">${esc(s.row[2])}</span>${esc(s.row[3])}`,p=problems.get(s.row[2]);
 return p?`<a href="#/problem/${enc(p.id)}">${t}</a>`:url(subURL(s,true),t);
}
const verdict=s=>url(subURL(s),esc(s.row[5]),'verdict '+(s.row[5]==='AC'?'ok':''));
const feed=rows=>rows.map(s=>`<div class="feeditem"><div>${subTitle(s)}<small>${s.cf?'Codeforces':'AtCoder'}　${s.time.slice(5)}</small></div>${verdict(s)}</div>`).join('');
function labelID(p){
 const ids=p.aliases||[];
 return /^(CSDN|ZHIHU)-/.test(p.id)&&ids.length?ids.join(' / '):p.id
}
function articleRow(a,compact=false){
 const out=!a.ids,source=platform(a.source),p=problems.get(a.id);
 let body=`<div><span class="id">${esc(labelID(a))}</span><h3>${esc(a.title)}</h3> ${out&&!p?ico('arrow-up-right',15):''}</div>
 ${!compact&&a.summary?`<p class="summary">${esc(a.summary)}</p>`:''}
 <div class="tags"><span class="oj">${esc(a.oj)}</span>${(a.tags||[]).map(t=>`<span>${esc(t)}</span>`).join('')}${a.source?`<span>${source}${out?' 原文':''}</span>`:''}<time>${esc(a.date||'')}</time></div>`;
 return out&&!p?url(a.source,body,'listrow'):`<a class="listrow" href="#/problem/${enc(a.ids?.[0]||a.id)}">${body}</a>`;
}
const byDay=t=>new Date(t).toISOString().slice(0,10);
function stats(year,scope){
 const days=new Map(),solved=new Set(),contests=[new Map(),new Map()];
 let total=0,passed=0,active=0,streak=0,longest=0;
 const rows=submissions.filter(s=>!scope||(scope==='cf')===s.cf);
 for(let i=rows.length-1;i>=0;i--){
   const s=rows[i],r=s.row,day=s.time.slice(0,10),selected=day.startsWith(year+'-');
   const d=days.get(day)||{ac:0,total:0};
   d.total++;days.set(day,d);
   if(selected){
    total++;
    if(s.cf&&r[7])contests[0].set(r[6],r[7]);
   }
   let key=s.cf?r[2]:'AT_'+r[8];
   if(r[5]!=='AC'||solved.has(key))continue;
   solved.add(key);
   if(selected){passed++;if(!d.ac)active++}
   d.ac++;
 }
 if(scope!=='cf')for(let [id,t,k] of act.atContests)if(textDate(t).startsWith(year+'-'))contests[1].set(id,k);
 let cur=0;
 for(let t=Date.UTC(year,0,1);t<Date.UTC(+year+1,0,1);t+=86400000){
   cur=days.get(byDay(t))?.ac?cur+1:0;longest=Math.max(longest,cur);
 }
 for(let t=Date.parse(today());days.get(byDay(t))?.ac;t-=86400000)streak++;
 return {days,rows,contests,values:[solved.size,passed,total,active,longest,streak]};
}
function yearPicker(y){
 const recent=+today().slice(0,4);
 return `<select class="year" aria-label="选择年份" id="year">${Array.from({length:recent-2016},(_,i)=>`<option value="${recent-i}" ${recent-i==y?'selected':''}>${recent-i} 年</option>`).join('')}</select>`;
}
function heatmap(year,S,day=''){
 const start=Date.UTC(year,0,1),first=new Date(start).getUTCDay(),end=Date.UTC(+year+1,0,1),weeks=Math.ceil(((end-start)/86400000+first)/7);
 let cells=['一','三','五'].map((k,i)=>`<span style="grid-area:${i*2+3}/1">周${k}</span>`).join('');
 for(let t=start,i=first;t<end;t+=86400000,i++){
  let k=byDay(t),col=Math.floor(i/7)+2,v=S.days.get(k),n=v?.ac||0,d=k>today();
  if(k.endsWith('-01'))cells+=`<span style="grid-area:1/${col}">${+k.slice(5,7)}月</span>`;
  const tip=`${k} · 新解 ${n} 题 · 提交 ${v?.total||0} 次`;
  cells+=`<button ${d?'disabled':''} class="${day===k?'active':''}" data-day="${k}" data-tip="${tip}" aria-label="${tip}" data-n="${n>=6?4:n>=4?3:n>=2?2:n}" style="grid-area:${i%7+2}/${col}"></button>`;
 }
 const labels=['历史解题','年度解题','年度提交','活跃天数','最长连续','当前连续'];
 return `<div class="heatwrap"><div class="heatgrid" style="--weeks:${weeks}">${cells}</div></div>
 <div class="heatinfo"><span>按首次 AC 统计 · 点击日期查看提交</span><div class="legend">少 ${[0,1,2,3,4].map(i=>`<i class="swatch" data-n="${i}"></i>`).join('')} 多</div></div>
 <div class="metrics">${S.values.map((v,i)=>`<div class="metric"><strong>${fmt(v)}${i>2?'<small>天</small>':''}</strong>${labels[i]}</div>`).join('')}</div>`;
}
function wireHeat(onClick){
 const tip=$('#tip');
 $$('.heatgrid button:not(:disabled)').forEach(el=>{
  el.onmouseover=el.onfocus=()=>{
    let r=el.getBoundingClientRect();
    tip.textContent=el.dataset.tip;tip.hidden=false;
    let half=tip.offsetWidth/2+8;
    tip.style.left=Math.min(innerWidth-half,Math.max(half,r.left+r.width/2))+'px';tip.style.top=(r.top-6)+'px'
  };
  el.onmouseleave=el.onblur=()=>tip.hidden=true;
  el.onclick=()=>{tip.hidden=true;onClick(el.dataset.day)}
 });
 const w=$('.heatwrap');
 if(+$('#year').value===+today().slice(0,4))w.scrollLeft=Math.max(0,w.scrollWidth*(+today().slice(5,7)/12)-w.clientWidth*.8)
}
function home(){
 const y=today().slice(0,4);
 main.innerHTML=`<section class="hero"><h1>Yzm007 的 <b>XCPC</b> 博客</h1><p>写下解题思路，记录每一次提交。</p>${social}</section>
 <section class="gap card pad">${heading('activity','做题活跃',`<div class="flex">${yearPicker(y)}${more('activity','详细统计')}</div>`)}<div id="calendar"></div></section>
 <div class="columns gap"><section class="card homeCard">${heading('book-open','最近题解',more('articles'))}<div>${db.articles.slice(0,5).map(a=>articleRow(a,true)).join('')}</div></section>
 <div><section class="card homeCard">${heading('clock-3','最近提交',more('activity'))}<div>${feed(submissions.slice(0,5))}</div></section>
 <a class="card gap skill" href="#/templates">${ico('braces',24)}<div><strong>csp-cpp-style</strong><p class="muted">竞赛 C++ 模板与 Skill 下载</p></div>${ico('arrow-right')}</a></div></div>`;
 if(!act){
   $('#calendar').innerHTML=empty('提交数据暂时不可用，请稍后刷新。');
   $('#year').disabled=true;return
 }
 function draw(){const year=$('#year').value;$('#calendar').innerHTML=heatmap(year,stats(year,''));wireHeat(day=>location.hash='/activity?day='+day)}
 $('#year').onchange=draw;draw()
}
function activity(param){
 if(!act){main.innerHTML=empty('暂时无法加载比赛和提交记录，请稍后刷新。');return}
 let day=param.get('day')||'',year=(day||today()).slice(0,4),scope='',verdictFilter='',page=1;
 if(!/^20\d\d-\d\d-\d\d$/.test(day)){day='';year=today().slice(0,4)}
 function draw(){
 const S=stats(year,scope),sum=S.contests.reduce((v,c)=>v+c.size,0);
 const competitions=S.contests.map((map,i)=>{
   if(!map.size)return '';
   let count={};for(let label of map.values())count[label]=(count[label]||0)+1;
   return `<div class="contest"><b>${i?'AtCoder':'Codeforces'} <small>${map.size} 场</small></b>${Object.entries(count).map(([k,n])=>`<span>${esc(k)} <b>${n}</b></span>`).join('')}</div>`
 }).join('');
 main.innerHTML=section('做题动态',url('https://codeforces.com/profile/Yzm007','Codeforces · Yzm007 '+ico('arrow-up-right',14))+'　'+url('https://atcoder.jp/users/SSDUT_Yzm007','AtCoder · SSDUT_Yzm007 '+ico('arrow-up-right',14)),tabs({'':'全部平台',cf:'Codeforces',at:'AtCoder'},scope))+
 `<section class="card pad">${heading('activity','做题活跃',yearPicker(year))}${heatmap(year,S,day)}</section>
 <section class="card pad gap">${heading('trophy','比赛统计',`<span class="muted">${year} 年 · ${sum} 场</span>`)}${competitions||empty('本年度暂无参赛记录')}</section>
 <section id="records" class="card gap pad"><div class="between bar"><h2>${day||year+' 年'}提交记录</h2><div class="actions">${day?'<button class="btn" id="allDays">整年记录 ×</button>':''}<select id="verdict" aria-label="筛选结果">${options(['全部结果','AC','未通过'],verdictFilter)}</select></div></div><div id="recordsList"></div></section>
 <details class="note gap"><summary>数据来源与统计口径 · 北京时间</summary><p>Codeforces 公开提交更新于 ${esc(act.updated.cf)}，AtCoder Problems 更新于 ${esc(act.updated.at)}。同平台按题号去重，在第一次 AC 当天计一题。活跃和连续天数按新解题计算，当前连续从今天倒推。提交次数包含重复提交和未通过记录。比赛统计使用 Codeforces 非练习提交（含虚拟参赛）与 AtCoder 个人参赛历史。</p></details>`;
 const list=()=>{
 let rows=S.rows.filter(s=>s.time.startsWith(day||year)&&(verdictFilter==='AC'?s.row[5]==='AC':verdictFilter==='未通过'?s.row[5]!=='AC':true));
 $('#recordsList').innerHTML=rows.length?`<div class="tableBox"><table><thead><tr><th>提交时间</th><th>平台</th><th>账号</th><th>题目</th><th>语言</th><th>结果</th></tr></thead><tbody>${rows.slice((page-1)*50,page*50).map(s=>`<tr><td>${s.time}</td><td>${s.cf?'Codeforces':'AtCoder'}</td><td>${s.cf?'Yzm007':'SSDUT_Yzm007'}</td><td>${subTitle(s)}</td><td title="${esc(s.row[4])}">${esc(s.row[4])}</td><td>${verdict(s)}</td></tr>`).join('')}</tbody></table></div>${pager(rows.length,page,50)}`:empty();
 bind('[data-page]',b=>{page=+b.dataset.page;list();$('#records').scrollIntoView()})
 };
 $('#verdict').onchange=e=>{verdictFilter=e.target.value;page=1;list()};list();
 function choose(k){day=k;page=1;history.replaceState(null,'','#/activity'+(day?'?day='+day:''));draw();if(day)$('#records').scrollIntoView()}
 $('#year').onchange=e=>{year=e.target.value;choose('')};
 bind('[data-tab]',el=>{scope=el.dataset.tab;page=1;draw()});
 wireHeat(choose);if(day)$('#allDays').onclick=()=>choose('');
 }
 draw();if(day)$('#records').scrollIntoView()
}
function pager(total,page,size){
 let pages=Math.ceil(total/size);
 return `<div class="paging"><span class="muted">共 ${fmt(total)} 条</span>${pages>1?`<button class="btn" aria-label="上一页" data-page="${page-1}" ${page<=1?'disabled':''}>${ico('chevron-left')}</button>${page} / ${pages}<button class="btn" aria-label="下一页" data-page="${page+1}" ${page===pages?'disabled':''}>${ico('chevron-right')}</button>`:''}</div>`;
}
const norm=s=>s.toLowerCase().replace(/[\s_\-.\/#]+/g,'');
function articleIndex(param){
 let mode=param.get('from')||'全部',tag=param.get('tag')||'全部标签',page=Number(param.get('page'))||1;
 if(!['全部','本站','CSDN','知乎'].includes(mode))mode='全部';
 const all=[...db.articles,...db.links],labels=[...new Set(all.flatMap(a=>a.tags||[]))];
 if(!labels.includes(tag))tag='全部标签';
 main.innerHTML=section('题解',`${db.articles.length} 篇站内题解 · ${db.links.length} 篇外站原文`)+`<div class="card pad">${field('搜索题号、题名、算法或平台',param.get('q')||'')}<div class="filters"><div class="flexfill" id="modes"></div><select aria-label="筛选标签" id="tags">${options(['全部标签',...labels],tag)}</select></div><div id="items"></div></div>`;
 function draw(){
 $('#modes').innerHTML=tabs({'全部':'全部','本站':'站内全文','CSDN':'CSDN','知乎':'知乎'},mode);
 let q=norm($('#query').value),a=all.filter(x=>(mode==='全部'||(mode==='本站'?x.ids:mode===platform(x.source)))&&(tag==='全部标签'||x.tags.includes(tag))&&norm([x.id,...(x.ids||[]),...(x.aliases||[]),x.title,x.summary,x.oj,...x.tags,platform(x.source)].join(' ')).includes(q));
 page=Math.min(Math.max(1,Math.floor(page)),Math.ceil(a.length/25)||1);
 const params=new URLSearchParams();
 if($('#query').value)params.set('q',$('#query').value);
 if(mode!=='全部')params.set('from',mode);
 if(tag!=='全部标签')params.set('tag',tag);
 if(page>1)params.set('page',page);
 history.replaceState(null,'','#/articles'+(params.size?'?'+params:''));
 $('#items').innerHTML=a.length?a.slice((page-1)*25,page*25).map(x=>articleRow(x)).join('')+pager(a.length,page,25):empty('没有找到题解，试试按题号搜索代码');
 bind('[data-page]',el=>{page=+el.dataset.page;draw();scrollTo(0,0)});
 bind('[data-tab]',e=>{mode=e.dataset.tab;page=1;draw()})
 }
 $('#query').oninput=()=>{page=1;draw()};$('#tags').onchange=e=>{tag=e.target.value;page=1;draw()};draw()
}
function searchIndex(param){
 let q=param.get('q')||'',oj=param.get('oj')||'全部平台',only=param.has('post'),matchCase=false,word=false,page=1;
 const list=[...db.problems];
 const known=new Set(list.map(x=>x.id));
 for(let a of db.links)if(!known.has(a.id)){list.push({...a,files:[]});known.add(a.id)}
 for(let s of submissions)if(!known.has(s.row[2])){
    list.push({id:s.row[2],title:s.row[3],oj:s.cf?'Codeforces':'AtCoder',files:[],sub:subURL(s),url:subURL(s,true)});
    known.add(s.row[2])
 }
 let mode=param.get('scope')||'all';
 main.innerHTML=section('代码搜索',`${db.files} 份源码 · ${db.problems.reduce((n,p)=>n+(p.blocks?.length||0),0)} 段题解附码 · 支持题号、题名、文件路径和代码片段`)+
 `<div class="card pad searchbar">${field('试试 CF757F、abc488_e、lower_bound 或一段代码',q)}
 <div class="filters"><select aria-label="搜索范围" id="scope"><option value="all">全部内容</option><option value="code">仅搜源码</option><option value="name">题号和题名</option></select><select id="oj" aria-label="选择平台">${options(['全部平台',...new Set(list.map(p=>p.oj))],oj)}</select><label class="flex muted"><input type="checkbox" id="haspost" ${only?'checked':''}>有题解</label><div class="actions right"><button id="case" class="toggle" title="区分大小写" aria-label="区分大小写">Aa</button><button class="toggle" id="word" title="全字匹配" aria-label="全字匹配">[ab]</button></div></div></div><div id="results" class="card pad gap"></div>`;
 $('#scope').value=mode;
 const input=$('#query');
 function show(){
 if(token!==routeToken)return;
 let hits=[],needle=q.trim(),key=norm(needle),q0=matchCase?needle:needle.toLowerCase();
 let query=new URLSearchParams();if(q)query.set('q',q);if(oj!=='全部平台')query.set('oj',oj);if(only)query.set('post','1');if(mode!=='all')query.set('scope',mode);
 history.replaceState(null,'','#/search'+(query.size?'?'+query:''));
 const boundary=c=>!c||!/[a-z0-9_]/i.test(c);
 function index(t){
  if(!matchCase)t=t.toLowerCase();
  let j=t.indexOf(q0);
  while(word&&j!==-1&&(!boundary(t[j-1])||!boundary(t[j+q0.length])))j=t.indexOf(q0,j+1);
  return j
 }
 for(const p of list){
   if((only&&!p.article&&!p.source)||(oj!=='全部平台'&&p.oj!==oj)||(!needle&&!p.files.length&&!p.blocks&&!only)||(mode==='code'&&!p.files.length&&!p.blocks))continue;
   let score=needle?0:1,file=p.files[0],preview='',line=0,block='';
   if(needle&&mode!=='code'){
    const keys=[p.id,...(p.aliases||[]).flatMap(k=>[k,k.replace(/^CF/,'')]),p.id.replace(/^CF/,''),...(p.files.map(f=>f.replace(/^[^/]+\//,'').replace(/\.\w+$/,'')))];
    if(key&&norm(p.id)===key)score=110;
    else if(key&&keys.some(k=>norm(k)===key))score=100;
    else if(key&&[p.id,...(p.aliases||[])].some(k=>norm(k).includes(key)))score=70;
    else if([p.title,p.oj,...(p.tags||[]),...p.files].some(t=>index(t)!==-1))score=45;
    else if(key&&p.files.some(t=>norm(t).includes(key)))score=30
   }
   if(needle&&mode!=='name'&&sources){
    for(const [f,num] of [...p.files.map(f=>[f,'']),...(p.blocks||[]).map(n=>['题解内代码 · 第 '+n+' 段',n])]){
      const s=num?blocks[p.article]?.[num]:sources[f];
      if(!s)continue;
      const pos=index(s);if(pos<0)continue;
      file=f;block=num;score=Math.max(score,20);line=s.slice(0,pos).split('\n').length;
      let before=s.slice(Math.max(0,pos-70),pos).split('\n').pop(),after=s.slice(pos+needle.length,pos+needle.length+100).split('\n')[0];
      preview=`<pre class="match"><span>${line}</span> ${esc(before)}<mark>${esc(s.slice(pos,pos+needle.length))}</mark>${esc(after)}</pre>`;
      break
    }
   }
   if(score)hits.push({p,score,file,line,preview,block})
 }
 hits.sort((a,b)=>b.score-a.score);
 $('#results').innerHTML=`<div class="between"><h2>${needle?'搜索结果':'代码归档'}</h2><span class="muted">${sources?'':'正在加载源码 · '}${hits.length} 条</span></div>`+hits.slice((page-1)*20,page*20).map(({p,file,line,preview,block})=>{
 let info=`<div class="between"><div class="squeeze"><span class="id">${esc(labelID(p))}</span><b>${esc(p.title)}</b></div><span class="chip ${p.article||p.source?'green':''}">${p.article?(p.files.length||p.blocks?'代码 + 题解':'题解'):p.source?(p.files.length?'代码 + ':'')+platform(p.source):p.files.length?(p.files.length>1?p.files.length+' 份源码':'源码'):'OJ 提交 ↗'}</span></div><div class="fileinfo">${esc(p.oj)}　${esc(file||p.url||'')}</div>${preview}`;
 return (p.files.length||p.article)?`<a class="listrow" href="#/problem/${enc(p.id)}${line?(block?'?block='+block:'?file='+enc(file))+'&line='+line:''}">${info}</a>`:url(p.source||p.sub,info,'listrow')
 }).join('')+(hits.length?pager(hits.length,page,20):empty('没有找到匹配内容。试试更短的关键词或切换搜索范围。'));
 bind('[data-page]',el=>{page=+el.dataset.page;show();scrollTo(0,0)})
 }
 let timer;
 const run=()=>{if(token!==routeToken)return;q=input.value;page=1;show()};
 input.oninput=()=>{clearTimeout(timer);timer=setTimeout(run,100)};
 $('#scope').onchange=e=>{mode=e.target.value;run()};
 $('#oj').onchange=e=>{oj=e.target.value;run()};
 $('#haspost').onchange=e=>{only=e.target.checked;run()};
 $('#case').onclick=e=>{matchCase=!matchCase;e.currentTarget.classList.toggle('chosen',matchCase);run()};
 $('#word').onclick=e=>{word=!word;e.currentTarget.classList.toggle('chosen',word);run()};
 let token=routeToken;input.focus({preventScroll:true});show();
 loadCode().then(()=>{if(token===routeToken)show()}).catch(()=>toast('源码暂时无法加载，请刷新重试'))
}
const loaded={};
function lib(name){return loaded[name]??=new Promise((resolve,reject)=>{const el=document.createElement('script');el.onload=resolve;el.onerror=reject;el.src='vendor/'+name+'.min.js';document.head.append(el)})}
// A highlighted comment or string can cross line boundaries. Keep each line's HTML balanced.
function highlightedLines(html){
 const stack=[];
 return html.trimEnd().split('\n').map(line=>{
   const prefix=stack.join('');
   for(const [tag] of line.matchAll(/<span\b[^>]*>|<\/span>/g)){
     if(tag==='</span>')stack.pop();else stack.push(tag)
   }
   return prefix+line+'</span>'.repeat(stack.length)
 })
}
function codeBox(code,name,ln=0){
 let lang=name.endsWith('.py')?'python':'cpp',html=esc(code);
 try{if(window.hljs?.getLanguage(lang))html=hljs.highlight(code,{language:lang}).value}catch{}
 return `<div class="codebox"><div class="codehead"><span class="cut">${esc(name)}</span><button class="copy">${ico('copy',15)}复制</button><button class="save">${ico('download',15)}下载</button></div><pre><code>${highlightedLines(html).map((s,i)=>`<span class="codeline ${i+1===ln?'found':''}" data-line="${i+1}">${s}</span>`).join('\n')}</code></pre></div>`
}
function wireCode(root,code,name){
 root.querySelector('.copy').onclick=()=>copyText(code);
 root.querySelector('.save').onclick=()=>{
  const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([code],{type:'text/plain'}));a.download=name.split('/').pop();a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000)
 }
}
async function copyText(t){try{await navigator.clipboard.writeText(t);toast('已复制到剪贴板')}catch{toast('复制受限，请选中代码复制')}}
function markdown(md,root,p,param){
 let block=0;
 const original=[...md.matchAll(/^```(?:cpp|c\+\+|python|py)[ \t]*\n([\s\S]*?)^```[ \t]*$/gim)];
 const eq=[];
 md=md.replace(/^# .+\n+/,'').replace(/```[\s\S]*?```|`[^`\n]+`|\$\$[\s\S]+?\$\$|\\\[[\s\S]+?\\\]|\\\(.+?\\\)|\$[^\n$]+\$/g,s=>{
   if(s.startsWith('`'))return s;
   let display=s.startsWith('$$')||s.startsWith('\\['),n=s.startsWith('$')&&!display?1:2;
   let id=eq.push([s.slice(n,-n),display])-1;
   return `<span data-math="${id}"></span>`
 });
 const fragment=DOMPurify.sanitize(marked.parse(md),{RETURN_DOM_FRAGMENT:true,USE_PROFILES:{html:true},FORBID_TAGS:['style','form','input'],FORBID_ATTR:['style','id','name']});
 fragment.querySelectorAll('img').forEach(el=>{el.referrerPolicy='no-referrer';el.loading='lazy'});
 root.replaceChildren(fragment);
 root.querySelectorAll('[data-math]').forEach(el=>{
  const pair=eq[+el.dataset.math];if(pair)katex.render(pair[0],el,{displayMode:pair[1],throwOnError:false,strict:'ignore',trust:false})
 });
 root.querySelectorAll('a').forEach(a=>{
  const href=a.getAttribute('href')||'';
  if(href.endsWith('.cpp'))a.href='#/problem/'+p.id+'?view=code';
  else if(!href.startsWith('#')){a.target='_blank';a.rel='noopener noreferrer'}
 });
 root.querySelectorAll('pre>code').forEach(el=>{
  let t=el.textContent;
  if(/language-(cpp|c\+\+|python|py)\s*$/i.test(el.className)){
    const div=document.createElement('div'),name=p.id+(/language-py/i.test(el.className)?'.py':'.cpp');
    const quoted=!!el.closest('blockquote');
    if(!quoted)block++;
    const raw=!quoted&&original[block-1]?.[1];
    if(raw&&raw.replace(/\s/g,'')===t.replace(/\s/g,''))t=raw;
    const line=!quoted&&block===Number(param.get('block'))?Number(param.get('line')):0;
    const filename=block>1?name.replace('.', '-'+block+'.'):name;
    div.innerHTML=codeBox(t,filename,line);wireCode(div,t,filename);el.parentElement.replaceWith(div)
  }
 });
 let toc=$('#toc');toc.innerHTML='<strong>文章目录</strong>';
 root.querySelectorAll('h2,h3').forEach((el,i)=>{
   el.id='sec'+i;const b=document.createElement('button');b.className=el.tagName==='H3'?'sub':'';
   b.textContent=el.innerText;b.onclick=()=>el.scrollIntoView({behavior:'smooth'});toc.append(b)
 })
}
async function problem(id,param,token){
 const p=problems.get(id)||problems.get(articles.get(id)?.ids[0])||db.problems.find(x=>x.aliases?.includes(id));
 if(!p)return main.innerHTML=empty('没有找到该题号');
 const a=articles.get(p.article),asCode=p.files.length>0&&(!a||param.has('file')||param.get('view')==='code'),file=p.files.includes(param.get('file'))?param.get('file'):p.files[0];
 const base='#/problem/'+enc(p.id),src=a?.source||p.source;
 document.title=labelID(p)+' '+p.title+' · '+title;
 main.innerHTML=`<div class="crumb"><a href="#/${a?'articles':'search'}">${ico('arrow-left',16)}${a?'题解':'代码归档'}</a> / ${esc(p.oj)} / ${esc(labelID(p))}</div>
 <div class="sectionTitle"><div><h1>${esc(p.title)}</h1><div class="tags">${(p.tags||[]).map(t=>`<span>${esc(t)}</span>`).join('')}${a?.date?esc(a.date):''}${(a?.format||a?.imported)==='richtext'?'<span>原文整理版</span>':''}</div></div><div class="actions">${url(problemURL(p),'原题 '+ico('arrow-up-right',14),'btn')}${url(src,platform(src)+' 原文 '+ico('arrow-up-right',14),'btn')}${a?`<a class="btn" href="content/${enc(a.id)}.md" download>${ico('download',15)} Markdown</a>`:''}</div></div>
 <div class="between bar" ${p.files.length?'':'hidden'}><div class="tabs">${a?`<a class="btn ${asCode?'':'primary'}" href="${base}">${ico('book-open',16)}题解</a>`:''}${p.files.length?`<a class="btn ${asCode?'primary':''}" href="${base}?view=code">${ico('code-xml',16)}源码 ${p.files.length}</a>`:''}
 ${a?.ids.length>1?a.ids.filter(k=>k!==p.id).map(k=>`<a class="btn" href="#/problem/${k}?view=code">${k} 源码</a>`).join(''):''}</div>
 ${asCode?`<select aria-label="源码文件" id="version">${options(p.files,file)}</select>`:''}</div>
 <div class="gap" id="document">加载中…</div>`;
 if(asCode){
  $('#version').onchange=e=>location.hash=base+'?file='+enc(e.target.value);
  await Promise.all([loadCode(),lib('highlight').catch(()=>null)]);if(token!==routeToken)return;
  const el=$('#document');
  el.innerHTML=codeBox(sources[file],file,+param.get('line'))+`<div class="between bar note"><span>历史源码含练习稿，评测结果请以原提交为准。</span>${url(repo+'/blob/master/code/'+file.split('/').map(enc).join('/'),'在 GitHub 查看 '+ico('arrow-up-right',14))}</div>`;
  wireCode(el,sources[file],file);$('.found')?.scrollIntoView({block:'center'})
 }else{
   const [md]=await Promise.all([request('content/'+enc(a.id)+'.md').then(r=>r.text()),lib('marked'),lib('katex/katex'),lib('purify'),lib('highlight').catch(()=>null)]);if(token!==routeToken)return;
   $('#document').innerHTML=`<div class="articleGrid"><article class="card prose"></article><aside class="card pad" id="toc"></aside></div>`;
   markdown(md,$('article'),p,param);
   $('.found')?.scrollIntoView({block:'center'})
 }
}
function templates(id,param,token){
 const items=db.templates, groups=[...new Set(items.map(t=>t.group))];
 const head='#include<bits/stdc++.h>\nusing namespace std;\ntypedef long long ll;\n';
 const q=param.get('q')||'',g=param.get('group')||'全部分类';
 const books=`<div class="actions"><a href="xcpc-templates.hpp" download class="btn">${ico('code-xml',16)}合并源码</a><a href="xcpc-templates.pdf" class="btn primary" download>${ico('download',16)}下载打印版 PDF</a></div>`;
 main.innerHTML=section('模板库',`C++17 · ${groups.length} 类 · ${items.length} 份模板　<span class="muted">A4 双栏，首页含目录</span>`,books)+
 `<div class="templateTools">${field('搜索模板、别名、题号或代码片段',q)}<select id="group" aria-label="模板分类">${options(['全部分类',...groups],g)}</select></div>
 <div class="templateGrid gap"><aside class="card templateNav" aria-label="模板列表"></aside><section class="card pad preview"></section></div>
 <div class="card skillBanner gap"><div class="flex">${ico('braces',27)}<div><h2>csp-cpp-style</h2><p class="muted">竞赛 C++ 码风与参考源码</p></div></div><div class="actions">${url(repo+'/blob/master/blog/csp-cpp-style/SKILL.md','查看说明 '+ico('arrow-up-right',15))}<a href="csp-cpp-style.zip" download class="btn">${ico('download',16)}下载 Skill</a></div></div>`;
 const input=$('#query'), sidebar=$('.templateNav'), panel=$('.preview');
 let current=id||'',include=false,visible=[];
 function render(){
  const t=visible.find(v=>v.id===current)||visible[0];
  if(!t){panel.innerHTML=empty('未找到模板，请换个关键词或分类');return}
  current=t.id;
  const refs=(t.refs||[]).map(k=>{let p=problems.get(k),a=db.links.find(x=>x.id===k);return p?`<a href="#/problem/${enc(k)}">${esc(k)}</a>`:a?url(a.source,esc(k)+ico('arrow-up-right',12)):''}).filter(Boolean);
  panel.innerHTML=`<div class="between"><h2>${esc(t.title)}</h2><span class="chip green">${esc(t.group)}</span></div>
   <p class="summary">${t.cost?esc(t.cost)+'　·　':''}${esc(t.desc)}</p>
   ${t.example?`<div class="sample"><span>调用示例</span><code>${esc(t.example)}</code></div>`:''}
   <div class="tplInfo"><div class="actions">${refs.length?'例题 '+refs.join(''):''}</div><label class="flex"><input id="full" type="checkbox" ${include?'checked':''}>附公共头文件</label></div>
   <div id="snippet"></div><details class="note"><summary>组合使用说明</summary><p>各段共享下方三行，整份程序只需写一次。按需复制算法片段，再编写 main。容量 N 要大于最大下标，大数组实例放全局或声明为 static。</p><pre>${esc(head)}</pre></details>`;
  function paint(){
   const code=(include?head+'\n':'')+t.code,box=$('#snippet');
   const query=input.value.trim().toLowerCase(),i=query?code.toLowerCase().indexOf(query):-1;
   box.innerHTML=codeBox(code,t.id+'.cpp',i<0?0:code.slice(0,i).split('\n').length);
   wireCode(box,code,t.id+'.cpp')
  }
  $('#full').onchange=e=>{include=e.target.checked;paint()};
  paint();
  if(!window.hljs)lib('highlight').then(()=>{if(token===routeToken&&current===t.id&&$('#snippet'))paint()}).catch(()=>{});
 }
 function draw(change=false){
  const group=$('#group').value,term=input.value.trim(),words=term.toLowerCase().split(/\s+/);
  const meta=t=>[t.id,t.title,t.group,...(t.keywords||[]),...(t.refs||[])].join(' ').toLowerCase();
  visible=items.filter(t=>(group==='全部分类'||t.group===group)&&words.every(w=>[meta(t),t.desc,t.example,t.code].join(' ').toLowerCase().includes(w)));
  if(change)current=visible.find(v=>v.id===term.toLowerCase())?.id||visible.find(v=>words.every(w=>meta(v).includes(w)))?.id||'';
  const selected=visible.find(v=>v.id===current)||visible[0];
  const params=new URLSearchParams();if(term)params.set('q',term);if(group!=='全部分类')params.set('group',group);
  const link=k=>'#/templates'+(k?'/'+enc(k):'')+(params.size?'?'+params:'');
  sidebar.innerHTML=`<div class="tplCount">${visible.length} 份模板</div>`+visible.map((v,i)=>`${visible[i-1]?.group!==v.group?`<b>${esc(v.group)}</b>`:''}<a href="${esc(link(v.id))}" ${v===selected?'class="chosen" aria-current="page"':''}>${esc(v.title)}</a>`).join('');
  if(change)history.replaceState(null,'',link(selected?.id));
  render();
 }
 input.oninput=()=>draw(true);$('#group').onchange=()=>draw(true);draw();
 const active=sidebar.querySelector('.chosen');
 if(active&&sidebar.scrollHeight>sidebar.clientHeight)sidebar.scrollTop=active.offsetTop-80;
}

async function lists(token){
 const openSite=url(tijing,'打开题径原站 '+ico('arrow-up-right',16),'btn');
 main.innerHTML=section('题径题单','',openSite);
 let groups;
 try{groups=await request('paths.json').then(r=>r.json())}
 catch{
  if(token===routeToken)main.innerHTML+=empty('题单暂时无法加载，可以直接打开题径原站。');
  return
 }
 if(token!==routeToken)return;
 const labels=Object.fromEntries(Object.entries(groups).map(([k,rows])=>[k,k+' '+rows.length]));
 const intro=`题径公开题单 · ${Object.values(groups).flat().length} 条收录 · 绿色对勾表示我已在 CF 或 AtCoder 通过`;
 let group=Object.keys(groups)[0],q='',page=1;
 const solved=new Set(submissions.filter(s=>s.row[5]==='AC').map(s=>s.row[2]));
 function body(){
  main.innerHTML=section('题径题单',intro,openSite)+`
  <div class="listtabs">${tabs(labels,group)}</div>
  <section class="card pad">${field('在当前题单中搜索题号、题名或知识点',q)}<div id="problems"></div></section>`;
  bind('[data-tab]',el=>{group=el.dataset.tab;q='';page=1;body()});
  function show(){
   let data=groups[group].filter(x=>norm([x.id,x.title,...x.tags,x.note].join(' ')).includes(norm(q)));
   $('#problems').innerHTML=data.slice((page-1)*12,page*12).map(x=>{
     const p=problems.get(x.id);
     const itemTitle=x.title.includes(' — ')?x.title.split(' — ').pop():x.title;
     return `<div class="listrow pathitem"><div class="between"><div>${solved.has(x.id)?ico('circle-check',17):''}<span class="id">${esc(x.id)}</span>${url(x.url,esc(itemTitle)+' '+ico('arrow-up-right',14))}</div>${p?more('problem/'+p.id,p.article?'站内题解':'源码'):''}</div>
     ${x.note?`<p class="summary">${esc(x.note)}</p>`:''}<div class="tags"><span class="oj">${esc(x.oj)}</span>${x.tags.map(t=>`<span>${esc(t)}</span>`).join('')}</div></div>`
   }).join('')+(data.length?pager(data.length,page,12):empty());
   bind('[data-page]',el=>{page=+el.dataset.page;show();scrollTo(0,0)})
  }
  $('#query').oninput=e=>{q=e.target.value;page=1;show()};show()
 }
 body()
}
async function route(){
 let token=++routeToken;$('#tip').hidden=true;
 try{
 const [path,args]=location.hash.slice(2).split('?'),[page,key]=path.split('/').map(decodeURIComponent),query=new URLSearchParams(args);
 const nav=page==='problem'?(problems.get(key)?.article?'articles':'search'):page;
 $('#nav').innerHTML=Object.entries(pages).map(([k,v])=>`<a href="#/${k}" ${nav===k?'aria-current="page"':''}>${v}</a>`).join('');
 document.title=(pages[page]&&page?pages[page]+' · ':'')+title;scrollTo(0,0);
 switch(page){
  case 'articles':articleIndex(query);break;
  case 'search':searchIndex(query);break;
  case 'templates':templates(key,query,token);break;
  case 'lists':await lists(token);break;
  case 'activity':activity(query);break;
  case 'problem':await problem(key,query,token);break;
  default:home()
 }
 }catch(e){console.error(e);if(token===routeToken)main.innerHTML=empty('页面加载失败，请刷新后重试')}
}
Promise.all([json('catalog'),json('activity').catch(()=>null)]).then(values=>{
 [db,act]=values;
 problems=new Map(db.problems.map(p=>[p.id,p]));
 articles=new Map(db.articles.map(a=>[a.id,a]));
 submissions=!act?[]:['cf','at'].flatMap(k=>act[k].map(row=>({row,cf:k==='cf',time:textDate(row[1])}))).sort((a,b)=>b.row[1]-a.row[1]);
 window.addEventListener('hashchange',route);route()
}).catch(e=>{console.error(e);main.innerHTML=empty('数据加载失败，请刷新后重试')})
