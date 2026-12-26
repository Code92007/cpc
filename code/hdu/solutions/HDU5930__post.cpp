#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int maxn=5e4+10;
const int maxv=1e6+10;
int t,n,q;
int ans;
int a[maxn],dat[maxn*5];
int num[maxv];
int pos,tmp,v;
int now,final;
int leni,lenj,numl,numr,gcdl,gcdr,g;
void pushup(int p)
{
	dat[p]=__gcd(dat[p<<1],dat[p<<1|1]);
}
void build(int p,int l,int r)
{
	if(l==r)
	{
		dat[p]=a[l];
		return;
	}
	int mid=(l+r)/2;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	pushup(p);
}
void update(int p,int l,int r,int pos,int v)
{
	if(l==r)
	{
		dat[p]=v;
		return;
	}
	int mid=(l+r)/2;
	if(pos<=mid)update(p<<1,l,mid,pos,v);
	else update(p<<1|1,mid+1,r,pos,v);
	pushup(p);
}
int ask(int p,int l,int r,int ql,int qr)
{
	if(ql<=l&&r<=qr)return dat[p];
	int res=0;
	int mid=(l+r)/2;
	if(ql<=mid)res=__gcd(res,ask(p<<1,l,mid,ql,qr));
	if(qr>mid)res=__gcd(res,ask(p<<1|1,mid+1,r,ql,qr));
	return res;
}
P askl(int p,int l,int r,int pos,int now)//向左找到第一个gcd不为now的值
{
	if(r<=pos)
	{
		if(dat[p]%now==0)return P(now,-1);//第一维代表当前这段不是要找的值 不用再下溯了
		else if(l==r)return P(__gcd(now,a[l]),l);//找到了值 第二维说明了位置
	}
	int mid=(l+r)/2;
	if(pos<=mid)return askl(p<<1,l,mid,pos,now);//如果当前位置在左半边 左子树
	P tmp=askl(p<<1|1,mid+1,r,pos,now);//当前位置在右半边 优先找右子树
	if(tmp.first<now)return tmp;//答案在右子树里
	return askl(p<<1,l,mid,pos,now);//答案在左子树里
}
P askr(int p,int l,int r,int pos,int now)
{
	if(l>=pos)
	{
		if(dat[p]%now==0)return P(now,-1);
		else if(l==r)return P(__gcd(now,a[l]),l);//找到了值 第二维说明了位置
	}
	int mid=(l+r)/2;
	if(pos>mid)return askr(p<<1|1,mid+1,r,pos,now);
	P tmp=askr(p<<1,l,mid,pos,now);
	if(tmp.first<now)return tmp;
	return askr(p<<1|1,mid+1,r,pos,now);
}
void output()
{
	for(int i=1;i<maxv;++i)
	if(num[i]>0)printf("num[%d]:%d\n",i,num[i]);
}
void solve(int pos,int op)
{
	vector<P>pl,pr;
	now=a[pos];tmp=pos;
	final=ask(1,1,n,1,pos);
	pl.push_back(P(now,pos));
	while(now!=final)
	{
		P to=askl(1,1,n,tmp,now);
		pl.push_back(to);
		now=to.first;
		tmp=to.second;
	}
	pl.push_back(P(final,0));
	now=a[pos];tmp=pos;
	final=ask(1,1,n,pos,n);
	pr.push_back(P(now,pos));
	while(now!=final)
	{
		P to=askr(1,1,n,tmp,now);
		pr.push_back(to);
		now=to.first;
		tmp=to.second;
	}
	pr.push_back(P(final,n+1));
	leni=pl.size();lenj=pr.size();
	for(int i=1;i<leni;++i)
	{
		numl=pl[i-1].second-pl[i].second;
		gcdl=pl[i-1].first;
		for(int j=lenj-1;j>=1;--j)
		{
			numr=pr[j].second-pr[j-1].second;
			gcdr=pr[j-1].first;
			g=__gcd(gcdl,gcdr);
			if(!num[g])ans++;
			num[g]+=op*numl*numr;
			if(!num[g])ans--;
		}
	}
	//puts(op<0?"删:":"加");
	//output();
}
int main()
{
	scanf("%d",&t);
	for(int cas=1;cas<=t;++cas)
	{
		ans=0;
		memset(num,0,sizeof num);
		scanf("%d%d",&n,&q);
		for(int i=1;i<=n;++i)
		scanf("%d",&a[i]);
		printf("Case #%d:\n",cas);
		build(1,1,n);
		for(int r=1;r<=n;++r)
		{
			now=a[r];pos=r;
			final=ask(1,1,n,1,r);
			while(now!=final)
			{
				P to=askl(1,1,n,pos,now);
				if(!num[now])ans++;
				num[now]+=pos-to.second;
				now=to.first;pos=to.second;
			}
			if(!num[final])ans++;
			num[final]+=pos;
		}
		//output();
		for(int i=1;i<=q;++i)
		{
			scanf("%d%d",&pos,&v);
			solve(pos,-1);
			a[pos]=v;
			update(1,1,n,pos,v);
			solve(pos,1);
			printf("%d\n",ans);
		}
	}
	return 0;
}
