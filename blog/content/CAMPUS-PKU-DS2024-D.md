### 题目

![原文配图](https://picx.zhimg.com/v2-ca88c715e45685975464cadf2f650ce8_r.jpg?source=d16d100b)

### 思路来源

群友

### 题解

![原文配图](https://picx.zhimg.com/v2-3c822fc27388ce100b43ef8079de92c7_r.jpg?source=d16d100b)

![原文配图](https://picx.zhimg.com/v2-b1bc7270e0936cc2eb3a2a3ff5184d38_r.jpg?source=d16d100b)

如果把一对树边连起来的下标，分配一对相同的字母，

那需要快速check一段区间是否是回文串

如果已经是回文串，说明这个区间的前半段[L,l]和[r,R]中任意下标对(l-i,r+i)已经连通，

就不需要再考虑当前值了，可以直接跳过，

否则每次二分下一个在当前值域下可合并的下标对，然后合并，直至生成树全联通

所以需要线段树维护正串和反串的哈希值，快速check正串一段和反串一段哈希值是否相等

给每个并查集连通分量分配一个随机的哈希值，

同一个连通分量的哈希值是相等的，合并的时候启发式合并挂上去，即少的往多的上面挂

### 代码

```cpp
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
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/13955315451)
