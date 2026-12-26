int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}
