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
using namespace std;
const int N=1e3+10,M=56*N,mod=998244353;
int n,x,m,f[26],g[M];
void add(int &x,int y){
    x=(x+y)%mod;
}
void init(){
    rep(i,1,25){
        if(i==1 || i==2)f[i]=1;
        else f[i]=f[i-1]+f[i-2];
    }
    rep(i,1,M-1){
        g[i]=i;
        if(i<=3)g[i]=1;
        else{
            per(j,25,1){
                if(i>=f[j]){
                    g[i]=g[i-f[j]]+1;
                    break;
                }
            }
        }
    }
}
int sol(){
    vector<vector<int>>dp(n+1,vector<int>(n*f[x]+1,0));
    dp[0][0]=1;//dp[j][k]表示（考虑前i个数）取了j个和为k的方案数
    rep(i,1,x){
        int up=n*f[i];
        rep(j,1,n){
            rep(k,f[i],up){
                add(dp[j][k],dp[j-1][k-f[i]]);
            }
        }
    }
    int ans=0,up=n*f[x];
    //printf("up:%d\n",up);
    rep(k,1,up){
        if(g[k]==m){
            //printf("k:%d dp:%d\n",k,dp[n][k]);
            add(ans,dp[n][k]);
        }
    }
    return ans;
}
int main(){
    init();
    scanf("%d%d%d",&n,&x,&m);
    pte(sol());
    return 0;
}
