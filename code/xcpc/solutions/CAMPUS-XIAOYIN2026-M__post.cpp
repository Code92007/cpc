#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=1e5+10,M=N*22;
int n,q,m,cnt,a[N],b[N],fa[N],sz[N],dfn[N],id[N],rt[N];
ll ans[N];
vector<int> g[N];
vector<P> ask[N];

struct segtree{
    struct node{
        int l,r,ls,rs,sum;
    }e[M];
    int cnt;
    #define l(p) e[p].l
    #define r(p) e[p].r

    int build(int l,int r){
        int p=++cnt;
        l(p)=l,r(p)=r;
        if(l==r)return p;
        int mid=(l+r)/2;
        e[p].ls=build(l,mid);
        e[p].rs=build(mid+1,r);
        return p;
    }

    int update(int p,int x){
        int u=++cnt;
        e[u]=e[p];
        ++e[u].sum;
        if(l(p)==r(p))return u;
        int mid=(l(p)+r(p))/2;
        if(x<=mid)e[u].ls=update(e[p].ls,x);
        else e[u].rs=update(e[p].rs,x);
        return u;
    }

    int query(int x,int y,int z,int k){
        if(l(x)==r(x))return b[l(x)];
        int u=e[x].ls,v=e[y].ls,w=e[z].ls;
        int sum=e[u].sum+e[v].sum-e[w].sum;
        if(k<=sum)return query(u,v,w,k);
        return query(e[x].rs,e[y].rs,e[z].rs,k-sum);
    }
}tr;

int size(int x,int y){
    return fa[y]==x?sz[y]:n-sz[x];
}

void dfs(int u,int p){
    fa[u]=p;
    dfn[u]=++cnt;
    id[cnt]=u;
    sz[u]=1;
    for(int &v:g[u]){
        if(v==p)continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
}

void init(){
    cnt=0;
    dfs(1,0);
    sort(b+1,b+n+1);
    m=unique(b+1,b+n+1)-b-1;
    rt[0]=tr.build(1,m);
    for(int i=1;i<=n;++i){
        int x=lower_bound(b+1,b+m+1,a[id[i]])-b;
        rt[i]=tr.update(rt[i-1],x);
    }
}

void sol(int x){
    sort(g[x].begin(),g[x].end(),[&](int u,int v){
        return size(x,u)>size(x,v);
    });
    sort(ask[x].begin(),ask[x].end());
    int last=0;
    ll res=0;
    for(auto &[k,p]:ask[x]){
        if(k!=last){
            last=k;
            res=0;
            for(int &v:g[x]){
                if(size(x,v)<k)break;
                if(fa[v]==x){
                    int l=dfn[v],r=l+sz[v]-1;
                    res+=tr.query(rt[r],rt[0],rt[l-1],k); // 子树情况，统计[l,r]
                }
                else{
                    int l=dfn[x],r=l+sz[x]-1;
                    res+=tr.query(rt[n],rt[l-1],rt[r],k); // 补集情况，统计[1,n]\[l,r]，即[1,l-1]U[r+1,n]
                }
            }
        }
        ans[p]=res;
    }
}

int main(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        b[i]=a[i];
    }
    for(int i=1;i<n;++i){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i=1;i<=q;++i){
        int x,k;
        scanf("%d%d",&x,&k);
        ask[x].push_back({k,i});
    }
    init();
    for(int i=1;i<=n;++i){
        if(!ask[i].empty())sol(i);
    }
    for(int i=1;i<=q;++i){
        printf("%lld\n",ans[i]);
    }
    return 0;
}
