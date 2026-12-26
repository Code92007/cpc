#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
//#define int long long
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
const int N=1e4+10,M=10000,mod=998244353;
//dpi0:没前导0限制 dpi1:有前导0限制
//fi:两边只能填1-9，中间可以填0，两边不是0，且以任意顺序炸，0不会两边擦边的方案数
int t,f[N],dp[N][2],mul2[N],sum[N],ans;//ein,nit;
ll v;
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void add(int &x,int y){x=(x+y)%mod;}
void sol(){
	//ein=8ll*modpow(9,mod-2,mod)%mod;
	//nit=9ll*modpow(10,mod-2,mod)%mod;
	dp[3][0]=10;
	dp[3][1]=9;
	sum[3]=f[3]=9;
	for(int i=6;i<=M;i+=3){
		add(f[i],9ll*f[i-3]%mod);//000-888
		add(dp[i][1],10ll*dp[i-3][1]%mod);//0-9
		add(dp[i][0],10ll*dp[i-3][0]%mod);//0-9
		//printf("i:%d dp:%d\n",i,dp[i]);
		for(int j=6;j<=i;j+=3){
			if(j==i){//只能填1-9
				//printf("j:%d dpj-3:%d\n",j,dp[j-3]);
				add(f[i],18ll*f[j-3]%mod);
				add(dp[i][1],18ll*f[j-3]%mod);//110001,100011 不能与相邻相同
				add(dp[i][0],20ll*f[j-3]%mod);//110001,100011 不能与相邻相同
				if(j>=9){
					add(f[i],9ll*mul2[j-3]%mod);
					add(dp[i][1],9ll*mul2[j-3]%mod);//100010001 不能与相邻相同
					add(dp[i][0],10ll*mul2[j-3]%mod);//100010001 不能与相邻相同
				}
			}
			else{//能填0-9
				add(f[i],18ll*f[j-3]%mod*f[i-j]%mod);
				add(dp[i][1],20ll*f[j-3]%mod*dp[i-j][1]%mod);//110001,100011 不能与相邻相同
				add(dp[i][0],20ll*f[j-3]%mod*dp[i-j][0]%mod);//110001,100011 不能与相邻相同
				if(j>=9){
					add(f[i],9ll*mul2[j-3]%mod*f[i-j]%mod);
					add(dp[i][1],10ll*mul2[j-3]%mod*dp[i-j][1]%mod);//100010001 不能与相邻相同
					add(dp[i][0],10ll*mul2[j-3]%mod*dp[i-j][0]%mod);//100010001 不能与相邻相同
				}
			}
		}
		for(int j=3;j<i;j+=3){
			//add(mul[i],1ll*ein*dp[j]%mod*ein%mod*dp[i-j]%mod);
			add(mul2[i],1ll*f[j]%mod*f[i-j]%mod);
		}
		//printf("i:%d dp0:%d dp1:%d mul:%d\n",i,dp[i][0],dp[i][1],mul2[i]);
		sum[i]=(sum[i-3]+dp[i][1])%mod;
	}
}
int main(){
	//sci(t);
	scanf("%lld",&v);v%=mod;
	printf("%d\n",(int)v);
	//cin>>t;
	sol();
	int m=M/3*3,ans=sum[m];
	printf("%d\n",ans);
	return 0;
}
