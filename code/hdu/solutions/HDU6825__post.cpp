#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e6+10,mod=998244353;
int t,n,fac[N],finv[N],ans[N],pw[N],two;
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n>>=1,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int C(int n,int m){
    if(n-m<0 || n<0 || m<0)return 0;
    return 1ll*fac[n]*finv[m]%mod*finv[n-m]%mod;
}
int main(){
    pw[0]=fac[0]=finv[0]=1;
    two=modpow(2,mod-2,mod);
    for(int i=1;i<N;++i){
        fac[i]=1ll*fac[i-1]*i%mod;
        pw[i]=1ll*pw[i-1]*two%mod;
    }
    finv[N-1]=modpow(fac[N-1],mod-2,mod);
    for(int i=N-2;i>=1;--i){
        finv[i]=1ll*finv[i+1]*(i+1)%mod;
    }
    scanf("%d",&t);
    while(t--){
        scanf("%d",&n);
        int sum=0;
        for(int i=1;i<=n;++i){
            if(i-1<n-i){
                ans[i]=0;
                continue;
            }
            int left=2*i-n-1,half=left/2;
            ans[i]=1ll*C(i-1,n-i)*fac[n-i]%mod*fac[left]%mod*pw[half]%mod*finv[half]%mod;
            sum=(sum+ans[i])%mod;
        }
        sum=modpow(sum,mod-2,mod);
        for(int i=1;i<=n;++i){
            printf("%d%c",1ll*ans[i]*sum%mod," \n"[i==n]);
        }
    }
    return 0;
}
