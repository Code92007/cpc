template<int N>
struct Dijkstra{
    typedef pair<ll,int> P;
    static constexpr ll INF=0x3f3f3f3f3f3f3f3fll;
    vector<pair<int,int>> e[N];
    ll dis[N];
    void init(int n){
        for(int i=1;i<=n;++i){
            e[i].clear();
        }
    }
    void add(int u,int v,int w){
        e[u].push_back({v,w});
    }
    void run(int s){
        priority_queue<P,vector<P>,greater<P>> q;
        memset(dis,(int)INF,sizeof dis);
        dis[s]=0;
        q.push({0,s});
        while(!q.empty()){
            auto [d,u]=q.top();
            q.pop();
            if(dis[u]!=d)continue;
            for(auto &[v,w]:e[u]){
                if(dis[v]<=d+w)continue;
                dis[v]=d+w;
                q.push({dis[v],v});
            }
        }
    }
};
