#include<bits/stdc++.h>
using namespace std;
namespace fastIO
{
    static char buf[100000],*h=buf,*dp=buf;//缓存开大可减少读入时间，看题目给的空间
    #define gc h==dp&&(dp=(h=buf)+fread(buf,1,100000,stdin),h==dp)?EOF:*h++//不能用fread则换成getchar
    template<typename T>
    inline void read(T&x)
    {
        int f = 1;x = 0;
        register char c(gc);
        while(c>'9'||c<'0'){
            if(c == '-') f = -1;
            c=gc;
        }
        while(c<='9'&&c>='0')x=(x<<1)+(x<<3)+(c^48),c=gc;
        x *= f;
    }
    template<typename T>
    void output(T x)
    {
        if(x<0){putchar('-');x=~(x-1);}
        static int s[20],top=0;
        while(x){s[++top]=x%10;x/=10;}
        if(!top)s[++top]=0;
        while(top)putchar(s[top--]+'0');
    }
}
using namespace fastIO;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair<int,int> P;
const int N=1e6+10,mod=998244353;
struct node{
    int lca,pre;
}add[N];
int del[N],c2;
int n,x,v,w[N],c;
int q[N],t,d[N],tong[N];
int ans[N],res;
int head[N],nex[N],to[N],cnt;
int par[N];
bool vis[N],fir[N];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void add_edge(int x,int y){
    nex[++cnt]=head[x];
    to[cnt]=y;
    head[x]=cnt;
}
vector<P>Q[N];
void init(int n){
    for(int i=1;i<=n;++i){
        par[i]=i;
        Q[i].clear();
        vis[i]=0;
    }
}
void unite(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    par[y]=x;
}
void dfs1(int u){
    vis[u]=1;
    for(int i=head[u];i;i=nex[i]){
        int v=to[i];
        dfs1(v);
        unite(u,v);
    }
    for(auto &x:Q[u]){
        int v=x.fi,id=x.se;
        if(!vis[v])continue;
        add[id].lca=find(v);
    }
}
void dfs2(int u){
    vis[u]=1;
    for(int i=head[u];i;i=nex[i]){
        int v=to[i];
        dfs2(v);
        unite(u,v);
    }
    for(auto &x:Q[u]){
        int v=x.fi,id=x.se;
        if(!vis[v])continue;
        del[id]=find(v);
    }
}
void dfs3(int u){
    for(int i=head[u];i;i=nex[i]){
        int v=to[i];
        dfs3(v);
        ans[u]+=ans[v];
    }
    res=(res+(u^(n-ans[u])))%mod;
}
void bfs(int z){
    q[++t]=z;
    d[z]=1;
    int mxl,now,a,v,oth,b;
    for(int s=1;s<=t;++s){
        a=q[s],v=w[a],oth=v^x;
        if(!fir[d[a]]){
            mxl=s-1;
            now=-1;
            fir[d[a]]=1;
        }
        if(tong[oth]>mxl){
            b=q[tong[oth]];
            add[++c]={-1,now};
            Q[a].pb(P(b,c));
            Q[b].pb(P(a,c));
            mxl=tong[oth];
            now=c;
        }
        tong[v]=s;
        for(int i=head[a];i;i=nex[i]){
            int v=to[i];
            if(d[v])continue;
            q[++t]=v;
            d[v]=d[a]+1;
        }
    }
}
int main(){
    read(n),read(x);
    for(int i=2;i<=n;++i){
        read(v);
        add_edge(v,i);
    }
    for(int i=1;i<=n;++i){
        read(w[i]);
        par[i]=i;
    }
    bfs(1);
    dfs1(1);
    init(n);
    for(int i=1;i<=c;++i){
        int lc=add[i].lca,pr=add[i].pre;
        ans[lc]++;
        if(pr!=-1){
            int rc=add[pr].lca;
            ++c2;
            Q[rc].pb(P(lc,c2));
            Q[lc].pb(P(rc,c2));
        }
    }
    dfs2(1);
    for(int i=1;i<=c2;++i){
        ans[del[i]]--;
    }
    dfs3(1);
    printf("%d\n",res);
    return 0;
}
/*
5 0
3 1 5 1
0 0 0 0 0
*/
