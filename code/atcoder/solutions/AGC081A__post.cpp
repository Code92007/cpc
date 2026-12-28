#include<bits/stdc++.h>
using namespace std;

const int N=1005,mod=998244353;
int d,m,c[N],fac[N];

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int main(){
    scanf("%d",&d);
    for(int i=0;i<d;++i){
        scanf("%d",&c[i]);
        m=max(m,c[i]);
    }
    c[d]=c[0]-1;
    fac[0]=1;
    for(int i=1;i<=2*m;++i){
        fac[i]=1ll*fac[i-1]*i%mod;
    }
    int a=1,b=c[0];
    for(int i=0;i<d;++i){
        int x=c[i],y=c[i+1];
        a=1ll*a*fac[x+y-1]%mod;
        b=1ll*b*fac[x-1]%mod*fac[y]%mod;
    }
    printf("%lld\n",1ll*a*modpow(b,mod-2,mod)%mod);
    return 0;
}
