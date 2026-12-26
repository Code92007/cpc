#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,fa[N],f[N],q[N];
vector<int> e[N];
//rt记录第一个需要重新定根的点
int dfs(int s,int &rt){
    int cnt=1;
    q[1]=s;
    fa[s]=0;
    for(int i=1;i<=cnt;++i){
        int u=q[i];
        for(int v:e[u]){
            if(v==fa[u])continue;
            fa[v]=u;
            q[++cnt]=v;
        }
    }
    //倒序即后序，先处理儿子
    for(int i=cnt;i>=1;--i){
        int u=q[i],x=-1,y=-1;
        bool ok=1;
        for(int v:e[u]){
            if(fa[v]!=u)continue;
            if(f[v]==-1){
                ok=0;
                continue;
            }
            int d=f[v]+1;
            if(d==x||d==y)continue;
            if(x==-1)x=d;
            else if(y==-1)y=d;
            else ok=0;
        }
        if(!ok)f[u]=-1;
        else if(y==-1)f[u]=(x==-1?0:x);
        else if(u==s)f[u]=x+y;
        else{
            if(rt==-1)rt=u;
            f[u]=-1;
        }
    }
    return f[s];
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<n;++i){
        int u,v;
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int rt=-1,ans=dfs(1,rt);
    if(ans==-1&&rt!=-1){
        int tmp=-1;
        ans=dfs(rt,tmp);
    }
    if(ans==-1){
        puts("-1");
        return 0;
    }
    while(ans>0&&ans%2==0)ans/=2;
    printf("%d\n",ans);
    return 0;
}
