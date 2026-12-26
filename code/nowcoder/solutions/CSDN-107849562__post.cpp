#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
int c[N][N],pw[N][N];
int t,mod,n,res[N],dp[N],sum[N],ans;
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int main(){
    scanf("%d%d",&t,&mod);
    c[0][0]=1;
    for(int i=1;i<N;++i){
        c[i][0]=pw[i][0]=1;
        for(int j=1;j<=i;++j){
            c[i][j]=(c[i-1][j-1]+c[i-1][j])%mod;
            pw[i][j]=1ll*pw[i][j-1]*i%mod;
        }
    }
    dp[0]=dp[1]=1;
    for(int i=2;i<N;++i){
        for(int j=1;j<=i;++j){
            dp[i]=(dp[i]+1ll*dp[i-j]*c[i-1][j-1]%mod*(j==1?1:pw[j][j-2])%mod)%mod;
        }
    }
    sum[0]=sum[1]=0;
    for(int j=2;j<N;++j){
        for(int d=1;d<=j-1;++d){
            sum[j]=(sum[j]+1ll*d*d%mod*c[j-2][d-1]%mod*pw[j-1][j-2-(d-1)]%mod)%mod;
        }
    }
    for(int i=1;i<N;++i){
        for(int j=1;j<=i;++j){
            res[i]=(res[i]+1ll*dp[i-j]*c[i-1][j-1]%mod*sum[j]%mod)%mod;
        }
        res[i]=1ll*i*res[i]%mod;
    }
    while(t--){
        scanf("%d",&n);
        printf("%d\n",res[n]);
    }
    return 0;
}
