struct CHT{
    typedef __int128 I;
    struct line{
        ll k,b;
        I f(ll x){
            return (I)k*x+b;
        }
    };
    deque<line> q;
    bool bad(line a,line b,line c){
        I x=(I)(b.b-a.b)*(b.k-c.k);
        I y=(I)(c.b-b.b)*(a.k-b.k);
        return x>=y;
    }
    void add(ll k,ll b){
        if(!q.empty() && q.back().k==k){
            if(q.back().b<=b)return;
            q.pop_back();
        }
        line t={k,b};
        int n=q.size();
        while(n>=2 && bad(q[n-2],q[n-1],t)){
            q.pop_back();
            --n;
        }
        q.push_back(t);
    }
    I query(ll x){
        while(q.size()>1 && q[0].f(x)>=q[1].f(x)){
            q.pop_front();
        }
        return q.front().f(x);
    }
};
