template<int N,int mod>
struct Comb{
    int fac[N],inv[N],g[N];
    void init(int n){
        fac[0]=g[0]=1;
        if(!n)return;
        inv[1]=1;
        for(int i=2;i<=n;++i){
            inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
        }
        for(int i=1;i<=n;++i){
            fac[i]=1ll*fac[i-1]*i%mod;
            g[i]=1ll*g[i-1]*inv[i]%mod;
        }
    }
    int C(int n,int m){
        if(m<0 || m>n)return 0;
        return 1ll*fac[n]*g[m]%mod*g[n-m]%mod;
    }
};
