#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3005,mod=998244353;
int n,a[N];
ll fac[N],inv[N],pw[N],y[N],pre[N],suf[N];

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

// 拉格朗日插值模板
ll f(ll *y,int x,int d){
    x%=mod;
    if(x<=d)return y[x];
    pre[0]=suf[d+1]=1;
    for(int i=0;i<=d;++i){
        pre[i+1]=pre[i]*(x-i+mod)%mod;
    }
    for(int i=d;i>=0;--i){
        suf[i]=suf[i+1]*(x-i+mod)%mod;
    }
    ll res=0;
    for(int i=0;i<=d;++i){
        ll v=y[i]*pre[i]%mod*suf[i+1]%mod;
        v=v*inv[i]%mod*inv[d-i]%mod;
        if((d-i)&1)res=(res-v+mod)%mod;
        else res=(res+v)%mod;
    }
    return res;
}

void sol(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    sort(a+1,a+n+1,greater<int>());
    if(n==1 || a[1]==a[2]){
        puts("1");
        return;
    }
    for(int i=0;i<=n;++i){
        pw[i]=1;
    }
    ll ans=0;
    for(int k=1;k<=n;++k){
        y[0]=0;
        for(int j=1;j<k;++j){
            ll v=(j*pw[j]-(j+k-1)*pw[j-1])%mod;
            y[j]=(y[j-1]+v+mod)%mod;
        }
        int l=0,r=a[k]-1;
        if(k<n)l=a[k+1];
        ans=(ans+f(y,r,k-1)-f(y,l,k-1)+mod)%mod; // 情况A
        if(k==n)break;
        int v=a[k+1];
        ans=(ans+modpow(v,k,mod))%mod; // 情况B
        if(k+1<n && a[k+1]==a[k+2])break; // 情况B中出现了两个相同值的情况
        ans=(ans-modpow(v-1,k,mod)+mod)%mod; // 情况B中无相同值的情况
        for(int j=0;j<=n;++j){
            pw[j]=pw[j]*j%mod;
        }
    }
    printf("%lld\n",ans);
}

int main(){
    fac[0]=1;
    for(int i=1;i<N;++i){
        fac[i]=fac[i-1]*i%mod;
    }
    inv[N-1]=modpow(fac[N-1],mod-2,mod);
    for(int i=N-1;i>=1;--i){
        inv[i-1]=inv[i]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
