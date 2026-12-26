ll divsum(ll n){
    ll ans=0;
    for(ll l=1,r;l<=n;l=r+1){
        ll v=n/l;
        r=n/v;
        ans+=(r-l+1)*v;
    }
    return ans;
}
