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
const int N=505,M=N*N,mod=1e9+7;
int n,m,x[N],v[N],dp[N],inv[N],p[N];
P a[M];
bool cmp(P a,P b){
	return 1ll*a.fi*v[b.se]<1ll*b.fi*v[a.se];
}
void add(int &x,int y){
	x=(x+y)%mod;
}
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void sol(){
	inv[0]=inv[1]=1;
	rep(i,2,N-5){
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	}
	sci(n),sci(m);
	rep(i,1,n){
		sci(x[i]);
		x[i]=-x[i];
	}
	rep(i,1,m){
		sci(v[i]);
	}
	int c=0;
	rep(i,1,n){
		rep(j,1,m){
			a[++c]=P(x[i],j);
		}
	}
	sort(a+1,a+c+1,cmp);
	// p[i]表示为i已经结束的概率
	// 注意逆元为0的问题 dp[i][j]表示前i个(在t=0时刻)已经结束j个的概率
	dp[0]=1;
	int ans=0;
	rep(i,1,c){
		int id=a[i].se,T=1ll*a[i].fi*modpow(v[id],mod-2,mod)%mod;
		int ed=p[id],st=(1-p[id]+mod)%mod,invst=modpow(st,mod-2,mod);
		//printf("i:%d ed:%d st:%d\n",i,ed,st);
		rep(j,0,m){
			if(j)add(dp[j],mod-1ll*dp[j-1]*ed%mod);
			if(st!=1)dp[j]=1ll*dp[j]*invst%mod;//0->1 且=1后不会撤销
			//printf("i:%d j:%d dp:%d\n",i,j,dp[j]);
		}
		//printf("i:%d T:%d(x:%d v:%d) dp:%d\n",i,T,a[i].fi,v[id],dp[m/2]);
		add(ans,1ll*T*dp[m/2]%mod*inv[n]%mod);//T钦定为第m/2+1个
		add(p[id],inv[n]);
		ed=p[id],st=(1-p[id]+mod)%mod;
		per(j,m,0){
			dp[j]=1ll*dp[j]*st%mod;
			if(j)add(dp[j],1ll*dp[j-1]*ed%mod);
		}
	}
	pte(ans);
}
int main(){
	sol();
	return 0;
}
