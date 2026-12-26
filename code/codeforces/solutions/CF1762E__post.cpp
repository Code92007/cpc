#include<iostream>
#include<cstdio>
using namespace std;
typedef long long ll;
const int N=5e5+10,mod=998244353;
int n,ans,fac[N],finv[N];
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n>>=1,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int C(int n,int m){
    if(n<0 || m<0 || n<m)return 0;
    return 1ll*fac[n]*finv[m]%mod*finv[n-m]%mod;
}
int tree(int x){
    if(x==1)return x;
    return modpow(x,x-2,mod);
}
int main(){
    cin>>n;
    fac[0]=fac[1]=finv[0]=finv[1]=1;
    for(int i=2;i<=n;++i){
        finv[i]=1ll*(mod-mod/i)*finv[mod%i]%mod;
    }
    for(int i=2;i<=n;++i){
        fac[i]=1ll*i*fac[i-1]%mod;
        finv[i]=1ll*finv[i]*finv[i-1]%mod;
    }
    for(int i=1;i<n;++i){
        int v=1ll*C(n-2,i-1)*tree(i)%mod*tree(n-i)%mod*i%mod*(n-i)%mod;
        int sg=(i&1)?-1:1;
        ans=(ans+sg*v)%mod;
        ans=(ans+mod)%mod;
    }
    cout<<ans<<endl;
    return 0;
}
