#include<vector>
#include<map>
#include<array>
#include<algorithm>
#include<queue>
#include<set>
#include<map>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
const int N=11,M=105,K=(1<<10)+5,mod=998244353;
int n,m,ans[K];
char s[N];
void add(int &x,int y){
    x=(x+y)%mod;
}
void sol(){
    int up=1<<n;
    vector<int>dp(up,0);
    dp[0]=1;
    rep(i,1,m){
        auto ndp=dp;
        fill(ndp.begin(),ndp.end(),0);
        rep(k,0,up-1){
            if(!dp[k])continue;
            vector<int>f(n+1,0);
            rep(l,0,n-1){
                f[l+1]=f[l]+(k>>l&1);
            }
            rep(j,0,25){
                auto g=f;
                rep(l,0,n-1){//dp[i][j]=max(dp[i-1][j],dp[i][j-1],dp[i-1][j-1]+1) 状压dp[i-1]
                    int w=s[l]-'a';
                    g[l+1]=max(g[l+1],f[l]+(j==w));//dp[i][j]=dp[i-1][j-1]+1
                    g[l+1]=max(g[l+1],g[l]);//dp[i][j]=max(dp[i-1][j],dp[i][j-1])
                }
                int s=0;
                rep(l,0,n-1){
                    int v=g[l+1]-g[l];
                    if(v)s|=(1<<l);
                }
                //printf("k:%d s:%d dp:%d\n",k,s,dp[k]);
                add(ndp[s],dp[k]);
            }
        }
        dp=ndp;
    }
    rep(i,0,up-1){
        add(ans[__builtin_popcount(i)],dp[i]);
    }
    rep(i,0,n){
        printf("%d%c",ans[i]," \n"[i==n]);
    }
}
int main(){
    scanf("%d%d%s",&n,&m,s);
    sol();
    return 0;
}
