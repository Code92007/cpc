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
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=2e3+10,mod=998244353;
int n,m,dp[N][N],sum[N],tp[N];
char s[N][N];
void add(int &x,int y){
	x=(x+y)%mod;
}
int main(){
	sci(n),sci(m);
	rep(i,1,n){
		scanf("%s",s[i]+1);
	}
	rep(j,1,m)tp[j]=n+1;
	rep(i,1,n){
		rep(j,1,m){
			if(s[i][j]=='#'){
				s[i+1][j]='#';
				s[i+1][j+1]='#';
				tp[j]=min(tp[j],i);
			}
		}
	}
	per(j,m,1){
		per(i,tp[j],1){
			if(j==m)dp[i][j]=1;
			else dp[i][j]=sum[i+1];
		}
		memset(sum,0,sizeof sum);
		rep(i,1,n+2){
			sum[i]=(sum[i-1]+dp[i][j])%mod;
		}
	}
	pte(sum[n+1]);
	return 0;
}
/*
8
3 7 4 7 3 3 8 2
*/
