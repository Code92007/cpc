#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb push_back
const int N=2e5+10,M=5e5+10;
int h[N],x[N],sz;
int n,m,q,u,v,w,k,par[N],tot;
int in[N],out[N],dfn;
int tr[N][2],a[N],fa[N][20];//节点的两个儿子tr[0]和tr[1],节点的权值a,倍增fa数组
struct zx_tree{
	int ls[N*50],rs[N*50],rt[N*50],tot=0,sum[N*50];
	inline void upd(int &root,int pre,int l,int r,int pos){
		root=++tot;ls[root]=ls[pre],rs[root]=rs[pre],sum[root]=sum[pre]+1;
		if(l==r)return ;
		int mid=(l+r)/2;
		if(pos<=mid)upd(ls[root],ls[pre],l,mid,pos);
		else upd(rs[root],rs[pre],mid+1,r,pos);
	}
    inline int query(int root,int pre,int l,int r,int k){//区间第k小
        if(l==r)return l;
        int mid=(l+r)/2;int num=sum[ls[root]]-sum[ls[pre]];
        if(k<=num)return query(ls[root],ls[pre],l,mid,k);
        else return query(rs[root],rs[pre],mid+1,r,k-num);
    }
}T;
struct edge{
    int u,v,w;
    bool operator<(const edge &x){
        return w<x.w;
    }
}e[M];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void merge(int x,int y,int w){
    x=find(x),y=find(y);
    if(x==y)return;
    ++tot;//建虚点tot，tot是x和y的父亲 权值设为其间权值w
    par[x]=par[y]=fa[x][0]=fa[y][0]=tot;
    tr[tot][0]=x;tr[tot][1]=y;
    a[tot]=w;
}
void Kruskal(){
    sort(e+1,e+m+1);
    tot=n;//从n+1开始建虚点tot
    for(int i=1;i<=m;++i){
        u=find(e[i].u),v=find(e[i].v),w=e[i].w;
        merge(u,v,w);
        if(tot==2*n-1){
            break;
        }
    }
}
void init(int n){
    dfn=sz=0;
    fa[0][0]=0;
    for(int i=1;i<=2*n;++i){
        par[i]=i;
        in[i]=out[i]=0;
        fa[i][0]=0;
        a[i]=0;
        tr[i][0]=tr[i][1]=0;
    }
}
void discrete(int n){
    for(int i=1;i<=n;++i){
        scanf("%d",&h[i]);
        x[++sz]=h[i];
    }
    sort(x+1,x+sz+1);
    sz=unique(x+1,x+sz+1)-(x+1);
    for(int i=1;i<=n;++i){
        h[i]=lower_bound(x+1,x+sz+1,h[i])-x;
    }
}
void dfs(int u){
    for(int i=1;(1<<i)<=n;++i){
        fa[u][i]=fa[fa[u][i-1]][i-1];
    }
    in[u]=++dfn;
    if(u<=n){
        T.upd(T.rt[dfn],T.rt[dfn-1],1,sz,h[u]);
    }
    else{
        T.rt[dfn]=T.rt[dfn-1];
    }
    for(int i=0;i<2;++i){
        int v=tr[u][i];
        if(v){
            dfs(v);
        }
    }
    out[u]=dfn;
}
int main(){
    scanf("%d%d%d",&n,&m,&q);
    //两两合并 最多多建n个虚点
    init(n);
    discrete(n);
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&u,&v,&w);
        e[i]={u,v,w};
    }
    Kruskal();
    for(int i=1;i<=tot;++i){
        if(find(i)!=i)continue;
        dfs(i);
    }
    while(q--){
        scanf("%d%d%d",&u,&w,&k);
        for(int i=18;i>=0;--i){
            if(fa[u][i] && a[fa[u][i]]<=w){
                u=fa[u][i];
            }
        }
        int L=T.rt[in[u]-1],R=T.rt[out[u]];
        int num=T.sum[R]-T.sum[L],ans=-1;
        if(num>=k){
            ans=x[T.query(R,L,1,sz,num+1-k)];
        }
        printf("%d\n",ans);
    }
    return 0;
}
