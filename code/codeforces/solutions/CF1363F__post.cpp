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
#define all(a) a.begin(),a.end()
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=2e3+10,M=26,INF=0x3f3f3f3f;
int T,n,dp[N][N],suf[M][N],suf2[M][N];
char s[N],t[N],ss[N],tt[N];
bool no(){
	strcpy(ss+1,s+1);
	strcpy(tt+1,t+1);
	sort(ss+1,ss+n+1);
	sort(tt+1,tt+n+1);
	return strcmp(ss+1,tt+1);
}
int main(){
	sci(T);
	while(T--){
		sci(n);
		scanf("%s%s",s+1,t+1);
		if(no()){
			puts("-1");
			continue;
		}
		rep(i,0,n+1){
			rep(j,0,n+1){
				dp[i][j]=0;
			}
			rep(j,0,3){
				suf[j][i]=suf2[j][i]=0;
			}
		}
		per(i,n,1){
			rep(j,0,25){
				suf[j][i]=suf[j][i+1];
				suf2[j][i]=suf2[j][i+1];
			}
			suf[s[i]-'a'][i]++;
			suf2[t[i]-'a'][i]++;
		}
		rep(i,0,n){
			rep(j,0,n){
				if(i && j && s[i]==t[j]){
					bool ok=1;
					rep(k,0,25){
						ok&=(suf[k][i+1]>=suf2[k][j+1]);
					}
					if(ok)dp[i][j]=max(dp[i][j],dp[i-1][j-1]+1);
				}
				if(j)dp[i][j]=max(dp[i][j],dp[i][j-1]);
				if(i)dp[i][j]=max(dp[i][j],dp[i-1][j]);
			}
		}
		printf("%d\n",n-dp[n][n]);
	}
	return 0;
}
