#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
#define fi first
#define se second
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=3e3+10,M=2*N,mod=998244353;
int n,dp[M][M],sum[M][M];
char s[M];
void add(int &x,int y){
	x=(x+y)%mod;
}
int main(){
	sci(n);
	scanf("%s",s+1);
	dp[0][N]=1;
	int m=n*2;
	rep(i,1,m){
		if(s[i]=='+'){
			rep(j,N-i,N+i){
				add(dp[i][j],dp[i-1][j-1]);
				add(sum[i][j],sum[i-1][j-1]);
			}
		}
		else if(s[i]=='-'){
			rep(j,N-i,N+i){
				add(dp[i][j],dp[i-1][j+1]);
				add(sum[i][j],sum[i-1][j+1]);
			}
		}
		else{
			rep(j,N-i,N+i){
				add(dp[i][j],(dp[i-1][j+1]+dp[i-1][j-1])%mod);
				add(sum[i][j],(sum[i-1][j+1]+sum[i-1][j-1])%mod);
			}
		}
		rep(j,N-i,N+i){
			add(sum[i][j],1ll*dp[i][j]*abs(j-N)%mod);
		}
		// rep(j,0,i){
		// 	printf("i:%d j:%d dp:%d sum:%d\n",i,j,dp[i][j],sum[i][j]);
		// }
	}
	pt(sum[m][N]);
	return 0;
}
