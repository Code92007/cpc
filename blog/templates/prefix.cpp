template<int N>
struct Prefix{
    ll s[N];
    void init(ll *a,int n){
        s[0]=0;
        for(int i=1;i<=n;++i){
            s[i]=s[i-1]+a[i];
        }
    }
    ll sum(int l,int r){
        return s[r]-s[l-1];
    }
};
