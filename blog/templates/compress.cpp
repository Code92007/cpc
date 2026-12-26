template<int N>
struct Ranks{
    ll b[N];
    int m;
    void init(ll *a,int n){
        copy(a+1,a+n+1,b+1);
        sort(b+1,b+n+1);
        m=unique(b+1,b+n+1)-b-1;
    }
    int id(ll x){
        return lower_bound(b+1,b+m+1,x)-b;
    }
};
