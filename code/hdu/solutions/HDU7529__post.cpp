//#include <bits/stdc++.h>
#include<iostream>
#include<vector>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef pair<int,int> P;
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
using namespace std;
const int N=2e5+10,mod=998244353;
int Finv[N],fac[N],inv[N],sz[N];
int t,n,k,f,dp[N];
vector<int>e[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;x=1ll*x*x%mod,n>>=1)
	if(n&1)res=1ll*res*x%mod;
	return res;
}
void init(int n){ //n<N
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
	//Finv[n]=modpow(fac[n],mod-2,mod);
	//for(int i=n-1;i>=1;--i)Finv[i]=1ll*Finv[i+1]*(i+1)%mod;
}
int C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
void dfs(int u){
    dp[u]=1;
    sz[u]=1;
    int cnt=1;
    for(auto &v:e[u]){
        dfs(v);
        sz[u]+=sz[v];
        if(sz[v]%2)cnt++;
        dp[u]=1ll*dp[u]*dp[v]%mod;
    }
    dp[u]=1ll*dp[u]%mod*C(cnt,cnt/2)%mod;
    //printf("u:%d dp:%d\n",u,dp[u]);
}
int main(){
    init(N-5);
    sci(t);
    while(t--){
        sci(n),sci(k);
        rep(i,1,n){
            e[i].clear();
        }
        rep(i,2,n){
            sci(f);
            e[f].pb(i);
        }
        dfs(1);
        if(sz[1]&1)dp[1]=2ll*dp[1]%mod;
        int ans=modpow(dp[1],k,mod);
        pte(ans);
    }
    return 0;
}
