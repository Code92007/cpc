template<int N>
struct segtree{
    struct node{
        int l,r;
        ll sum,tag;
    }e[N<<2];
    void pushup(int p){
        e[p].sum=e[p<<1].sum+e[p<<1|1].sum;
    }
    void add(int p,ll v){
        node &u=e[p];
        u.sum+=(u.r-u.l+1)*v;
        u.tag+=v;
    }
    void pushdown(int p){
        ll v=e[p].tag;
        if(!v)return;
        add(p<<1,v);
        add(p<<1|1,v);
        e[p].tag=0;
    }
    void build(int p,int l,int r,ll *a){
        e[p]={l,r,0,0};
        if(l==r){
            e[p].sum=a[l];
            return;
        }
        int m=(l+r)/2;
        build(p<<1,l,m,a);
        build(p<<1|1,m+1,r,a);
        pushup(p);
    }
    void update(int p,int l,int r,ll v){
        node &u=e[p];
        if(l<=u.l && u.r<=r){
            add(p,v);
            return;
        }
        pushdown(p);
        int m=(u.l+u.r)/2;
        if(l<=m)update(p<<1,l,r,v);
        if(r>m)update(p<<1|1,l,r,v);
        pushup(p);
    }
    ll query(int p,int l,int r){
        node &u=e[p];
        if(l<=u.l && u.r<=r)return u.sum;
        pushdown(p);
        int m=(u.l+u.r)/2;
        ll ans=0;
        if(l<=m)ans+=query(p<<1,l,r);
        if(r>m)ans+=query(p<<1|1,l,r);
        return ans;
    }
};
