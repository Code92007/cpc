#include<bits/stdc++.h>
#include<iostream>
#include<vector>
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
const int N=2e5+10,mod=998244353,inv2=(mod+1)/2;
int t,n,x,y,son[N],len[N],ans[N];
array<int,4>dp[N];
vector<int>e[N],tmp;
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n/=2,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void add(int &x,int y){
	x=(x+y)%mod;
}
void dfs1(int u,int fa){
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs1(v,u);
		if(!son[u] || len[son[u]]>len[v]){
			son[u]=v;
		}
	}
	len[u]=len[son[u]]+1;
	//printf("u:%d son:%d len:%d\n",u,son[u],len[u]);
}
void dfs2(int u,int fa){
	if(!son[u])ans[u]=0;
	else if(fa)ans[u]=1ll*ans[fa]*(len[u]-1)%mod*modpow(len[u],mod-2,mod)%mod;
    for(auto &v:e[u]){
        if(v==fa)continue;
        dfs2(v,u);
    }
}
void sol(){
	sci(n);
	rep(i,1,n){
		e[i].clear();
		ans[i]=0;
		son[i]=0;
	}
	ans[1]=1;
	rep(i,2,n){
		sci(x),sci(y);
		e[x].pb(y);
		e[y].pb(x);
	}
	dfs1(1,0);
	dfs2(1,0);
	rep(i,1,n){
		printf("%d%c",ans[i]," \n"[i==n]);
	}
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
