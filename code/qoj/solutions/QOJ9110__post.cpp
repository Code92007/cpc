#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
const int N=1e6+10,INF=0x3f3f3f3f;
int t,n,u,v,a[N],f[N],g[N],ans;
vector<int>e[N];
void dfs(int u,int fa){
	f[u]=-a[u];
	g[u]=a[u];
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		f[u]=min(f[u],f[v]+1);
		g[u]=min(g[u],g[v]+1);
	}
	ans=min(ans,f[u]+g[u]+1);
}
int main(){
	sci(t);
	while(t--){
		sci(n);
		ans=INF;
		rep(i,1,n){
			sci(a[i]);
			e[i].clear();
		}
		rep(i,2,n){
			sci(u),sci(v);
			e[u].pb(v);
			e[v].pb(u);
		}
		dfs(1,0);
		printf("%d\n",ans);
	}
	return 0;
}
