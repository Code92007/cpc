#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n>>=1,x=1ll*x*x%mod)
        if(n&1)res=1ll*res*x%mod;
    return res;
}
int inv(int x){
    return modpow(x,mod-2,mod);
}
int n,m,ans,sum;
int main(){
    scanf("%d%d",&n,&m);
    ans=(1ll*n*inv(m+1)+1)%mod;
    for(int i=1;i<=n;++i){
        sum=(sum+inv(i))%mod;
    }
    sum=(1ll*sum*m+1)%mod;
    printf("%d\n",1ll*ans*sum%mod);
    return 0;
}
