template<int N>
struct BIT{
    int n;
    ll tr[N];
    void init(int m){
        n=m;
        memset(tr,0,(n+1)*sizeof *tr);
    }
    void add(int x,ll v){
        for(;x<=n;x+=x&-x){
            tr[x]+=v;
        }
    }
    ll sum(int x){
        ll res=0;
        for(;x;x-=x&-x){
            res+=tr[x];
        }
        return res;
    }
    int kth(ll k){
        int x=0;
        for(int i=1<<(31-__builtin_clz(n));i;i>>=1){
            if(x+i<=n && tr[x+i]<k){
                x+=i;
                k-=tr[x];
            }
        }
        return x+1;
    }
};
