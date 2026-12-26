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
const int N=1e6+10,mod=998244353;
int t,n,inv[N],ans[N];
char a[N],b[N];
array<int,4>dp[N];//(i,i-1,i+1,常数项)
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n/=2,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void init(){
	inv[0]=inv[1]=1;
	rep(i,2,N-5){
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	}
}
void add(int &x,int y){
	x=(x+y)%mod;
}
void sol(){
	sci(n);
	int c=0;
	scanf("%s%s",a+1,b+1);
	rep(i,1,n){
		c+=(a[i]!=b[i]);
	}
	per(i,n,1){
		if(i==n)dp[i]={1,1,0,1};
		else{
			int p1=1ll*i*inv[n]%mod,p2=1ll*(n-i)*inv[n]%mod;
			dp[i]={1,p1,p2,1};
			int x=dp[i+1][1],y=dp[i+1][3];
			add(dp[i][0],mod-1ll*p2*x%mod);
			add(dp[i][3],1ll*p2*y%mod);
			int w=modpow(dp[i][0],mod-2,mod);
			dp[i][0]=1;
			dp[i][1]=1ll*dp[i][1]*w%mod;
			dp[i][3]=1ll*dp[i][3]*w%mod;
		}
	}
	rep(i,1,n){
		ans[i]=(1ll*dp[i][1]*ans[i-1]%mod+dp[i][3])%mod;
	}
	pte(ans[c]);
}
int main(){
	init();
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
/*
dp[i]表示还剩i个diff时归位的期望次数
dp[i]=1+i/n*(dp[i-1])+(n-i)/n*(dp[i+1])
dp[0]=0
dp[n]=dp[n-1]+1
从第n项往下 模拟手动高斯消元
四元组(a,b,c,d)表示a*dp[i]=b*dp[i-1]+c*dp[i+1]+d
倒着递推，保证求到第i项的时候，只有i和i-1的关系，也就是第i+1项的系数c为0
再正着递推求出实际次数即可
*/
