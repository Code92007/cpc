#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef array<int,2> P;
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
const int N=1e5+10,M=128,mod=998244353;
int t,m,pw[N][M];
ll n;
map<ll,vector<P>>mp;//dp[i][2]表示是否开口的方案数
void add(int &x,int y){
	x=(x+y)%mod;
}
vector<P>dfs(ll n){
	if(n==0)return vector<P>(1,{0,0});
	if(n==1)return vector<P>(1,{0,1});
	if(mp.count(n))return mp[n];
    int k = std::__lg(n + 1);
	ll ls=((1LL << (k - 1)) - 1) + std::min(1LL << (k - 1), n - (1LL << k) + 1);
	ll rs=n-1-ls;
	vector<P>l=dfs(ls),r=dfs(rs);
	int sl=SZ(l),sr=SZ(r);
	//printf("n:%lld lsz:%d rsz:%d\n",n,sl,sr);
	vector<P>dp(128,{0,0});
	rep(i,0,sl-1){
		rep(j,0,sr-1){
			if(!l[i][1] || !r[j][1])continue;
			add(dp[i+j+2][0],1ll*l[i][1]*r[j][1]%mod);
		}
	}
	rep(i,0,sl-1){
		add(dp[i][0],l[i][0]);
		add(dp[i][0],l[i][1]);
		add(dp[i+1][1],l[i][1]);
	}
	rep(i,0,sr-1){
		add(dp[i][0],r[i][0]);
		add(dp[i][0],r[i][1]);
		add(dp[i+1][1],r[i][1]);
	}
	add(dp[0][1],1);
	return mp[n]=dp;
}
int modpow(int x,ll n,int mod){
	if(!n)return 1;
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
int cal(int sz,int v){
	if(v==1)return 1;
	return (pw[v][sz]-pw[v-1][sz]+mod)%mod;
}
int sol(){
	vector<P>dp=dfs(n);
	int sz=SZ(dp),res=0;
	rep(j,0,sz-1){
		int cnt=(dp[j][0]+dp[j][1])%mod,len=j+1;
		if(len>n)break;
		int oth=modpow(m,n-len,mod)%mod;
		rep(i,1,m){
			add(res,1ll*cnt*cal(len,i)%mod*i%mod*oth%mod);
		}
	}
	return res;
}
int main(){
	rep(i,1,N-1){
		pw[i][0]=1;
		rep(j,1,M-1){
			pw[i][j]=1ll*pw[i][j-1]*i%mod;
		}
	}
	sci(t);
	while(t--){
		scanf("%lld%d",&n,&m);
		printf("%d\n",sol());
	}
	return 0;
}
