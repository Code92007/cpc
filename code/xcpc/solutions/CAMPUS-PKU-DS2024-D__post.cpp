#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef double db;
typedef pair<ull,ull> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
mt19937_64 rng((unsigned int) chrono::steady_clock::now().time_since_epoch().count());
const int N=2e5+10,M=2*N,mod=19260817;
int n,a[M],par[N],id[M];
vector<int>now[N];
ll ans;
ull b[N],pw[N];
int find(int x){
	return par[x]==x?x:par[x]=find(par[x]);
}
struct segtree{
	int n;
	struct node{int l,r;ull v,w;}e[N<<2];
	#define l(p) e[p].l
	#define r(p) e[p].r
	#define v(p) e[p].v
	#define w(p) e[p].w
	node mer(node x,node y){
		int sl=x.r-x.l+1,sr=y.r-y.l+1;
		node z;
		z.l=x.l,z.r=y.r;
		z.v=x.v*pw[sr]+y.v;
		z.w=y.w*pw[sl]+x.w;
		//printf("z.l:%d z.r:%d z.v:%llu z.w:%llu\n",z.l,z.r,z.v,z.w);
		return z;
	}
	void up(int p){
		e[p]=mer(e[p<<1],e[p<<1|1]);
	}
	void bld(int p,int l,int r){
		l(p)=l;r(p)=r;
		if(l==r){v(p)=w(p)=b[l];return;}
		int mid=l+r>>1;
		bld(p<<1,l,mid);bld(p<<1|1,mid+1,r);
		up(p);
	}
	void init(int _n){n=_n;bld(1,1,n);}
	void chg(int p,int x,ull v){
		if(l(p)==r(p)){v(p)=w(p)=v;return;}
		int mid=l(p)+r(p)>>1;
		chg(p<<1|(x>mid),x,v);
		up(p);
	}
	node cnt(int p,int ql,int qr){
		if(ql<=l(p)&&r(p)<=qr)return e[p];
		int mid=l(p)+r(p)>>1;
		if(ql>mid)return cnt(p<<1|1,ql,qr);
		else if(qr<=mid)return cnt(p<<1,ql,qr);
		else{
			node ls=cnt(p<<1,ql,qr),rs=cnt(p<<1|1,ql,qr);
			node res=mer(ls,rs);
			return res;
		}
	}
}seg;
void mer(int x,int y){
	x=find(x),y=find(y);
	if(x==y)return;
	if(SZ(now[x])<SZ(now[y]))swap(x,y);
	par[y]=x;
	for(auto &v:now[y]){
		b[v]=b[x];
		now[x].pb(v);
		seg.chg(1,v,b[v]);
	}
	now[y].clear();
}
int main(){
	pw[0]=1;
	sci(n);
	rep(i,1,n){
		pw[i]=pw[i-1]*mod;
		par[i]=i;
		b[i]=rng();
		now[i].pb(i);
	}
	seg.init(n);
	rep(i,3,2*n-1){
		sci(a[i]);
		id[i]=i;
	}
	sort(id+3,id+2*n,[&](int x,int y){
		return a[x]<a[y];
	});
	rep(j,3,2*n-1){
		int i=id[j],w=a[i];
		int l=(i-1)/2,r=i-l,sz=min(l,n-r+1),L=l-sz+1,R=r+sz-1;
		while(r<=R){
			if(seg.cnt(1,L,l).v==seg.cnt(1,r,R).w){
				break;
			}
			int lb=0,ub=R-r;
			while(lb<=ub){
				int mid=(lb+ub)/2;
				if(seg.cnt(1,l-mid,l).v==seg.cnt(1,r,r+mid).w)lb=mid+1;
				else ub=mid-1;
			}
			l-=lb,r+=lb;
			mer(l,r);
			ans+=w;
		}
	}
	printf("%lld\n",ans);
	return 0;
}
