#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb push_back
const int N=2e6+10;
vector<int>E[N];
struct node{
    int op,a,b,rt1,rt2,add,fa,pre,del;
    //rt1和rt2(unite之前的两个根x和y) add(unite是否令rank+1) fa(在删之前的id[a]的父亲) pre(在删之前的id[a]) del(本次是否删除了a)
    node(){
        a=b=rt1=rt2=fa=pre=-1;//不存在
        add=del=0;
    }
}e[N];
int n,m,fa;
int par[N],sz[N],id[N],rk[N],c;
int ans[N];
bool non[N];//non[i]=1表示i已经被删了
void init(int n){
    for(int i=1;i<=n;++i){
        par[i]=id[i]=i;
        sz[i]=rk[i]=1;
    }
    c=n;
}
int find(int x){
    return par[x]==x?x:find(par[x]);
}
void chg(int i,int x){
    int fa=find(id[x]);
    sz[fa]--;
    e[i].fa=fa;
    e[i].pre=id[x];
    id[x]=++c;
    par[c]=c;
    if(e[i].op==2 && non[x]==0)non[x]=1,e[i].del=1;
    sz[c]=rk[c]=1;
}
void unite(int i,int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    if(rk[x]<rk[y])swap(x,y);
    par[y]=x;
    sz[x]+=sz[y];
    if(rk[x]==rk[y])rk[x]++,e[i].add=1;
    e[i].rt1=x;e[i].rt2=y;
}
bool same(int x,int y){
    x=find(x),y=find(y);
    return x==y;
}
void apply(int i){
    int &op=e[i].op,&a=e[i].a,&b=e[i].b;
    if(op==1){
        if(non[a]||non[b])return;
        if(same(id[a],id[b]))return;
        unite(i,id[a],id[b]);
    }
    else if(op==2){
        if(non[a])return;
        chg(i,a);
    }
    else if(op==3){
        if(non[a]||non[b])return;
        if(same(id[a],id[b]))return;
        chg(i,a);
        unite(i,id[a],id[b]);
    }
    else if(op==4){
        if(non[a]||non[b])return;
        ans[i]=same(id[a],id[b]);
    }
    else if(op==5){
        if(non[a])return;
        ans[i]=sz[find(id[a])];
    }
}
void cancel(int i){
    int &op=e[i].op,&a=e[i].a,&b=e[i].b;
    int &rt1=e[i].rt1,&rt2=e[i].rt2,&fa=e[i].fa,&pre=e[i].pre,&add=e[i].add;
    if(op==1){
        if(non[a]||non[b])return;
        if(rt1==-1)return;
        if(add)rk[rt1]--;
        par[rt2]=rt2;
        sz[rt1]-=sz[rt2];
    }
    else if(op==2){
        if(non[a] && e[i].del==0)return;
        if(fa==-1)return;
        id[a]=pre;
        sz[fa]++;
        if(non[a] && e[i].del==1)non[a]=0;
    }
    else if(op==3){
        if(non[a]||non[b])return;
        if(rt1==-1||fa==-1)return;
        if(add)rk[rt1]--;
        par[rt2]=rt2;
        sz[rt1]-=sz[rt2];
        id[a]=pre;
        sz[fa]++;
    }
}
void dfs(int u){
    apply(u);
    for(int v:E[u]){
        dfs(v);
    }
    cancel(u);
}
int main(){
    scanf("%d%d",&n,&m);
    init(n);
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&e[i].op,&fa,&e[i].a);
        if(e[i].op!=2 && e[i].op!=5){
            scanf("%d",&e[i].b);
        }
        E[fa].pb(i);
    }
    dfs(0);
    for(int i=1;i<=m;++i){
        if(e[i].op==4){
            puts(ans[i]?"Yes":"No");
        }
        else if(e[i].op==5){
            printf("%d\n",ans[i]);
        }
    }
    return 0;
}
