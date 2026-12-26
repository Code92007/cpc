#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10,M=1e6+10;
struct BitSuf{
	static const int N=3e5+10,INF=0x3f3f3f3f;
	int n,tr[N];
	void init(int _n){
		n=_n;
		memset(tr,INF,(n+1)*sizeof(*tr));
	}
	void add(int x,int v){
		for(int i=x;i;i-=i&-i)
		tr[i]=min(tr[i],v);
	}
	int ask(int x){
		int ans=INF;
		for(int i=x;i<=n;i+=i&-i)
		ans=min(ans,tr[i]);
		return ans;
	}
}tr;
struct DynamicSegmentTree{
	static const int N=3e5+10;
	int cnt;
	struct node{
		int l,r,mx;
		void init(){l=r=mx=0;}
		node(){init();}
	}e[N*40];
	void init(){
		e[0].init();
		cnt=0;
	}
	DynamicSegmentTree(){init();}
	//1e5开*40,1e6开*45
	//其实开(log(maxn)*(n+m)*maxn)就好
	void newNode(int &cur){
		if(!cur){
			cur=++cnt;
			e[cnt].init();
		}
	}
	void upd(int l,int r,int &cur,int pos,int v){
		newNode(cur);
		e[cur].mx=max(e[cur].mx,v);
		if(l==r)return;
		int mid=(l+r)/2;
		if(pos<=mid)upd(l,mid,e[cur].l,pos,v);
		else upd(mid+1,r,e[cur].r,pos,v);
	}
	int ask(int l,int r,int cur,int ql,int qr){
		if(!cur)return 0;
		if(ql<=l&&r<=qr)return e[cur].mx;
		int ans=0,mid=(l+r)/2;
		if(ql<=mid)ans=max(ans,ask(l,mid,e[cur].l,ql,qr));
		if(qr>mid)ans=max(ans,ask(mid+1,r,e[cur].r,ql,qr));
		return ans;
	}
}tr2;
int n,m,l,r,a[N],ans[M];
vector<tuple<int,int> >q[N];
void sol(){
	tr.init(n);
	tr2.init();
	int rt=0;
	for(int i=1;i<=n;++i){
		int pos=tr2.ask(1,n,rt,a[i],n);
		while(pos){
			tr.add(pos,a[pos]-a[i]);
			pos=tr2.ask(1,n,rt,a[i],(a[i]+a[pos]-1)/2);
		}
		tr2.upd(1,n,rt,a[i],i);
		for(auto &[l,id]:q[i]){ //后缀min
			ans[id]=min(ans[id],tr.ask(l));
		}
	}
}
int main(){
	scanf("%d%d",&n,&m);
	tr.init(n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
	}
	for(int i=1;i<=m;++i){
		scanf("%d%d",&l,&r);
		q[r].push_back({l,i});
		ans[i]=n;
	}
	sol();
	for(int i=1;i<=n;++i){
		a[i]=n+1-a[i];
	}
	sol();
	for(int i=1;i<=m;++i){
		printf("%d\n",ans[i]);
	}
	return 0;
}
