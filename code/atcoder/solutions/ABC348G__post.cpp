// Problem: G - Max (Sum - Max)
// Contest: AtCoder - Toyota Programming Contest 2024#4（AtCoder Beginner Contest 348）
// URL: https://atcoder.jp/contests/abc348/tasks/abc348_g
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
//
// Powered by CP Editor (https://cpeditor.org)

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
const int N=2e5+10,M=200*N;
const ll INF=1e18;
P d[N];
int n,a[N],m,x[N],tot;
int root[N],ls[M],rs[M],c;
ll b[N],sum[M],cnt[M],ans[N];
void upd(int l,int r,int &cur,int las,int pos,int v){
	cur=++c;
    ls[cur]=ls[las];rs[cur]=rs[las];
    sum[cur]=sum[las]+v;
    cnt[cur]=cnt[las]+1;
	if(l==r){
        return;
	}
	int mid=(l+r)/2;
	if(pos<=mid)upd(l,mid,ls[cur],ls[las],pos,v);
	else upd(mid+1,r,rs[cur],rs[las],pos,v);
}
ll ask(int cur,int l,int r,int k){
	//printf("l:%d r:%d k:%d cnt:%d\n",l,r,k,cnt[cur]);
	if(cnt[cur]<k)return -INF;
    if(!cur)return 0;
    if(l==r){
    	//printf("l:%d x:%d\n",l,x[l]);
    	return 1ll*k*x[l];
    }
    int mid=(l+r)/2,num=cnt[rs[cur]];
    ll res=0;
    if(num>=k)return ask(rs[cur],mid+1,r,k);
    return sum[rs[cur]]+ask(ls[cur],l,mid,k-num);
}
ll cal(int p,int k){
	ll w=ask(root[p],1,m,k)-d[p].fi;
	//printf("p:%d k:%d dp.fi:%lld w:%lld\n",p,k,d[p].fi,w);
	return w;
}
void dfs(int l,int r,int pl,int pr){
  	int mid=(l+r)/2,p=pl;
    ll res=cal(pl,mid);
    for(int j=pl+1;j<=pr;j++){
        ll tmp=cal(j,mid);
        if(tmp>res){
            res=tmp;
            p=j;
        }
    }
    ans[mid]=res;
    if(l<mid)dfs(l,mid-1,pl,p);
    if(mid<r)dfs(mid+1,r,p,pr);
}
int main(){
	sci(n);
	rep(i,1,n){
		scanf("%d%lld",&a[i],&b[i]);
		x[i]=a[i];
		d[i]=P(b[i],a[i]);
	}
	sort(x+1,x+n+1);
	m=unique(x+1,x+n+1)-(x+1);
	sort(d+1,d+n+1);
	rep(i,1,n){
		ll y=d[i].fi,z=d[i].se;
		int p=lower_bound(x+1,x+m+1,z)-x;
		root[i]=root[i-1];
		//printf("i:%d p:%d z:%lld\n",i,p,z);
		upd(1,m,root[i],root[i],p,z);
	}
	dfs(1,n,1,n);
	rep(i,1,n){
		printf("%lld\n",ans[i]);
	}
	return 0;
}
