#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=105;
int n,p[N],k,c[N],d[N];
vector<int>e[N],f[N];
bool vis[N];
bool dfs(int u,int w){
	if(~c[u] && c[u]!=w)return 0;
	if(vis[u])return 1;
	c[u]=w;
	vis[u]=1;
	for(auto &v:f[u]){
		if(v==1)continue;
		if(!dfs(v,w^1)){
			return 0;
		}
	}
	return 1;
}
void dfs2(int u,int w){
	c[u]=w;
	for(auto &v:e[u]){
		dfs2(v,(w+1)%3);
	}
}
bool one(){
	k=1;
	return SZ(f[1])==n-1;
}
bool two(){
	k=2;
	memset(c,-1,sizeof c);
	rep(u,2,n){
		if(SZ(f[u])==2 && !dfs(u,0)){
			return 0;
		}
	}
	rep(u,2,n){
		if(!vis[u])dfs(u,0);
	}
	return 1;
}
bool three(){
	k=3;
	dfs2(1,0);
	return 1;
}
void out(){
	pte(k);
	rep(i,2,n){
		printf("%d%c",1+c[i]," \n"[i==n]);
	}
	fflush(stdout);
}
void walk(){
	int v;
	while(sci(v) && !v){
		vector<int>p;
		rep(i,1,k){
			sci(d[i]);
			if(d[i]==1)p.pb(i);
		}
		if(SZ(p)==1)pte(p[0]);
		else pte(p[0]==1 && p[1]==3?p[1]:p[0]);//12,23,31
		fflush(stdout);
	}
}
bool sol(){
	sci(n);
	rep(i,2,n){
		sci(p[i]);
		e[p[i]].pb(i);
		f[i].pb(p[i]);
		f[p[i]].pb(i);
	}
	if(one())return 1;
	if(two())return 1;
	return three();
}
int main(){
	sol();
	out();
	walk();
	return 0;
}
