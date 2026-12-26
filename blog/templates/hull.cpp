namespace Geo{
    typedef pair<ll,ll> P;
    typedef __int128 I;
    I det(P a,P b,P c){
        I x=(I)(b.first-a.first)*(c.second-a.second);
        I y=(I)(b.second-a.second)*(c.first-a.first);
        return x-y;
    }
    vector<P> hull(vector<P> a){
        sort(a.begin(),a.end());
        a.erase(unique(a.begin(),a.end()),a.end());
        int n=a.size();
        if(n<3)return a;
        vector<P> h;
        for(int t=0;t<2;++t){
            int k=h.size();
            for(auto &p:a){
                int m=h.size();
                while(m>=k+2){
                    if(det(h[m-2],h[m-1],p)>0)break;
                    h.pop_back();
                    --m;
                }
                h.push_back(p);
            }
            h.pop_back();
            reverse(a.begin(),a.end());
        }
        return h;
    }
}
