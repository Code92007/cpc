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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=20,M=180,K=10;
int t,c,sum,a[N];
ll l,r,dp[N][M][M][K];
ll dfs(int n,int lsum,int mn,bool lim){
	if(n==0){
		if(lsum!=sum)return 0;
		return mn;
	}
	if(!lim && ~dp[n][sum][lsum][mn])return dp[n][sum][lsum][mn];
	ll ans=0;
	int lb=max(0,sum-lsum-9*(n-1));
	int ub=lim?a[n]:9;
	if(lb>ub || mn==0)ans=0;
	else{
		rep(i,lb,ub){
			if(lsum+i>sum)break;
			ans+=dfs(n-1,lsum+i,min(mn,abs(2*(lsum+i)-sum)),lim && i==ub);
		}
	}
	if(!lim)dp[n][sum][lsum][mn]=ans;
	return ans;
}
ll sol(ll x){
	c=0;
	for(;x;x/=10){
		a[++c]=x%10;
	}
	int up=9*c;
	ll ans=0;
	rep(i,0,up){
		sum=i;
		//memset(dp,-1,sizeof dp);
		ans+=dfs(c,0,9,1);
	}
	return ans;
}
int main(){
	memset(dp,-1,sizeof dp);
	sci(t); // t=1
	while(t--){
		scanf("%lld%lld",&l,&r);
		printf("%lld\n",sol(r)-sol(l-1));
	}
	return 0;
}
