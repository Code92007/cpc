#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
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
const int N=605;
int T,n,m,u,v,k,c,dp[N],deg[N],d[N];
bool no[N],can[N];
vector<int>e[N];
void add(int u,int v){
	e[v].pb(u);
	deg[u]++;
}
bool L(int x){
	return x<n;
}
bool sol(int s){
	memset(dp,-1,sizeof dp);
	for(int i=0;i<n+m;++i)can[i]=0,d[i]=deg[i];
	queue<int>q;
	q.push(s);
	dp[s]=L(s);//点s表示GG想走到这里YY不想走到这里，位于左侧GG赢，位于右侧YY输
	can[s]=1;
	while(!q.empty()){
		int u=q.front();
		q.pop();
		for(auto &v:e[u]){
			can[v]=1;
			--d[v];
			if(~dp[v])continue;
			if(dp[u]==0)dp[v]=1;
			if(dp[u]==1 && !d[v])dp[v]=0;
			if(~dp[v])q.push(v);
		}
	}
	for(int i=0;i<n+m;++i){
		if(!can[i])return 0;
		if(L(i) && dp[i]==0)no[i]=1;
		if(!L(i) && dp[i]==1)no[i]=1;
		if(dp[i]==-1)no[i]=1;
	}
	return 1;
}
bool solve(){
	for(int i=0;i<n+m;++i){
		if(!deg[i])return 0;
	}
	memset(no,0,sizeof no);
	for(int i=0;i<n+m;++i){
		if(!sol(i))return 0;
	}
	for(int i=0;i<n+m;++i){
		if(!no[i])return 1;
	}
	return 0;
}
int main(){
	scanf("%d",&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=0;i<n+m;++i){
			e[i].clear();
			deg[i]=0;
		}
		for(int i=0;i<n;++i){
			scanf("%d",&k);
			for(int j=1;j<=k;++j){
				scanf("%d",&v);
				add(i,n+v);
			}
		}
		for(int i=0;i<m;++i){
			scanf("%d",&k);
			for(int j=1;j<=k;++j){
				scanf("%d",&v);
				add(n+i,v);
			}
		}
		puts(solve()?"Yes":"No");
	}
	return 0;
}
