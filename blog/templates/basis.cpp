struct Basis{
    ll a[63];
    void init(){
        memset(a,0,sizeof a);
    }
    bool insert(ll x){
        for(int i=62;i>=0;--i){
            if(!(x>>i&1))continue;
            if(!a[i]){
                a[i]=x;
                return true;
            }
            x^=a[i];
        }
        return false;
    }
    ll query(ll x=0){
        for(int i=62;i>=0;--i){
            x=max(x,x^a[i]);
        }
        return x;
    }
};
