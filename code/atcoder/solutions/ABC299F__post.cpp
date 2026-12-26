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
const int N=110,M=26,mod=998244353;
int n,nex[N][M],dp[N][N],ans;
char s[N];
void add(int &x,int y){
	x=(x+y)%mod;
}
int main(){
	scanf("%s",s+1);
	n=strlen(s+1);
	rep(i,0,M-1)nex[n+1][i]=n+1;
	per(i,n,0){
		rep(j,0,M-1){
			nex[i][j]=nex[i+1][j];
		}
		nex[i][s[i]-'a']=i;
	}
	rep(i,0,n){
		rep(j,0,M-1){
			nex[i][j]=nex[i+1][j];
			//printf("i:%d j:%d nex:%d\n",i,j,nex[i][j]);
		}
	}
	rep(r,1,n){
		memset(dp,0,sizeof dp);
		rep(k,0,M-1){
			if(nex[0][k]>r || nex[r][k]>n)continue;
			dp[nex[0][k]][nex[r][k]]=1;
			//printf("r:%d k:%d fi:%d se:%d\n",r,k,nex[0][k],nex[r][k]);
		}
		rep(i,1,r){
			rep(j,r+1,n){
				if(!dp[i][j])continue;
				rep(k,0,M-1){
					//printf("r:%d i:%d j:%d k:%d nexik:%d nexjk:%d\n",r,i,j,k,nex[i][k],nex[j][k]);
					if(nex[i][k]>r || nex[j][k]>n)continue;
					add(dp[nex[i][k]][nex[j][k]],dp[i][j]);
				}
			}
		}
		rep(j,r+1,n){
			//printf("r:%d j:%d dp:%d\n",r,j,dp[r][j]);
			add(ans,dp[r][j]);
		}
	}
	pte(ans);
	return 0;
}
/*
8
3 7 4 7 3 3 8 2
*/
