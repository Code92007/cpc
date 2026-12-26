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
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
typedef unsigned ui;
//typedef __uint128_t L;
typedef unsigned long long L;
typedef unsigned long long ull;
const int N=2e5+10,INF=0x3f3f3f3f;
int n,m,u,v,out[N],dis[N];
vector<int>e[N];
priority_queue<P,vector<P>,greater<P>>q;
bool vis[N];
int main(){
	sci(n),sci(m);
	rep(i,1,m){
		sci(u),sci(v);
		e[v].pb(u);
		out[u]++;
	}
	memset(dis,INF,sizeof dis);
	q.push(P(0,n));
	dis[n]=0;
	while(!q.empty()){
		P x=q.top();q.pop();
		int u=x.se;
		if(vis[u])continue;
		vis[u]=1;
		for(auto &v:e[u]){
			if(dis[v]>dis[u]+out[v]){
				dis[v]=dis[u]+out[v];
				q.push(P(dis[v],v));
			}
			out[v]--;
		}
	}
	printf("%d\n",dis[1]);
	return 0;
}
