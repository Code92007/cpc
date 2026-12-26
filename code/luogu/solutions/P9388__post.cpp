#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define int long long
#define maxn 500005
int n,m;
int a[maxn],suf[maxn],root[maxn],rota,cnt;
struct node {
	int ls,rs,sum,siz;
} f[maxn*30];
int Update(int l,int r,int pre,int head) {
	int rt=++cnt;
	f[rt]=f[pre];
	f[rt].siz++;
	f[rt].sum+=head;
	if (l==r) return rt;
	int mid=l+r>>1;
	if (head<=mid) f[rt].ls=Update(l,mid,f[rt].ls,head);
	else f[rt].rs=Update(mid+1,r,f[rt].rs,head);
	return rt;
}
void Update2(int l,int r,int &rt,int head) {
	if (!rt) rt=++cnt;
	f[rt].siz++,f[rt].sum+=head;
	if (l==r) return ;
	int mid=l+r>>1;
	if (head<=mid) Update2(l,mid,f[rt].ls,head);
	else Update2(mid+1,r,f[rt].rs,head);
}
int Query(int l,int r,int rt1,int rt2,int k) {
	if (l==r) return k*l;
	int mid=l+r>>1,siz=f[f[rt1].ls].siz+f[f[rt2].ls].siz;
	if (siz>=k) return Query(l,mid,f[rt1].ls,f[rt2].ls,k);
	else return f[f[rt1].ls].sum+f[f[rt2].ls].sum+Query(mid+1,r,f[rt1].rs,f[rt2].rs,k-siz);
}
signed main(void) {
	int i,x,l,r,sum=0;
	scll(n);scll(m);
	for (i=1; i<=n; i++) scll(a[i]),suf[i]=suf[i-1]+a[i];
	for (i=1; i<=n; i++) {
		root[i]=Update(1,n,root[i-1],a[i]);
	}
	for (i=1; i<=m; i++) {
		scll(x);scll(l);scll(r);sum+=x;
		Update2(1,n,rota,x);
		int tmp1=suf[l-1]+sum-Query(1,n,root[l-1],rota,i);
		int tmp2=suf[r]+sum-Query(1,n,root[r],rota,i);
		printf("%lld\n",tmp2-tmp1);
	}
	return 0;
}
