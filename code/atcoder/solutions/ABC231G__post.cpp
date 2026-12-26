#include<bits/stdc++.h>+
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
using namespace std;
const int N=1e3+10,mod=998244353;
int n,k,a[N],dp[N][N],f[N],inv,ans;
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
void add(int &x,int y){
    x=(x+y)%mod;
}
int main(){
    scanf("%d%d",&n,&k);
    rep(i,1,n){
        scanf("%d",&a[i]);
    }
    dp[0][0]=1;
    rep(i,0,n-1){
        rep(j,0,i){
            add(dp[i+1][j],dp[i][j]);
            add(dp[i+1][j+1],1ll*dp[i][j]*a[i+1]%mod);
        }
    }
    inv=modpow(n,mod-2,mod);
    rep(i,0,n){
        //printf("i:%d dpni:%d\n",i,dp[n][i]);
        if(i==0)f[i]=1;
        else f[i]=1ll*f[i-1]*inv%mod*(k+1-i)%mod;
        add(ans,1ll*dp[n][n-i]*f[i]%mod);
    }
    printf("%d\n",ans);
    return 0;
}
