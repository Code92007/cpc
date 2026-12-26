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
const int N=55,M=25,INF=0x3f3f3f3f;
int t,n,m,k,a[N][N],dp[N][N][M][M];//当前位于(i,j)换出去了k个换进来了l个的最大权值
void upd(int &x,int y){
	x=max(x,y);
}
void sol(){
	sci(n),sci(m),sci(k);
	k=min(k,n+m-1);
	memset(dp,-1,sizeof dp);
	rep(i,1,n){
		rep(j,1,m){
			sci(a[i][j]);
		}
	}
	dp[1][1][0][0]=a[1][1];
	rep(i,1,n){
		rep(j,1,m){
			per(x,k-1,0){
				rep(y,0,k){
					if(dp[i][j][x][y]<0)continue;
					upd(dp[i][j][x+1][y],dp[i][j][x][y]-a[i][j]);
				}
			}
			//(i,j)->(i+1,j)
			if(i+1<=n){
				vector<int>b;
				rep(x,j+1,m){
					b.pb(a[i][x]);
				}
				rep(x,1,j-1){
					b.pb(a[i+1][x]);
				}
				sort(b.begin(),b.end(),greater<int>());
				rep(x,0,k){
					rep(y,0,k){
						if(dp[i][j][x][y]<0)continue;
						for(int z=0,sum=0;y+z<=k;sum+=b[z],++z){
							upd(dp[i+1][j][x][y+z],dp[i][j][x][y]+sum+a[i+1][j]);
							if(z==SZ(b))break;
						}
					}
				}
			}
			//(i,j)->(i,j+1)
			if(j+1<=m){
				vector<int>b;
				// rep(x,i+1,n){
					// b.pb(a[x][j]);
				// }
				// rep(x,1,i-1){
					// b.pb(a[x][j+1]);
				// }
				// sort(b.begin(),b.end(),greater<int>());
				rep(x,0,k){
					rep(y,0,k){
						if(dp[i][j][x][y]<0)continue;
						for(int z=0,sum=0;y+z<=k;sum+=b[z],++z){
							upd(dp[i][j+1][x][y+z],dp[i][j][x][y]+sum+a[i][j+1]);
							if(z==SZ(b))break;
						}
					}
				}
			}
		}
	}
	int ans=dp[n][m][0][0];
	rep(i,1,k){
		upd(ans,dp[n][m][i][i]);
	}
	printf("%d\n",ans);
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
/*
1
5 5 2
9 9 9 0 0
0 0 9 0 0
0 0 0 0 0
0 0 9 0 0
10 0 9 9 9
(1,1)->(1,2)会带上这个10
(4,3)->(5,3)又会带上这个10
导致10被算两次 所以只能有一次转移算上
*/
