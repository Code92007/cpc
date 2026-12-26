#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<map>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int maxn=2600;
const int maxm=10*maxn;
int level[maxn],ans[maxn],c;
int head[maxn],cnt;
bool vis[maxn][maxn];
int t,n,m,now[maxn];
int ss,ee;
struct node{int u,v;}f[maxm];
struct edge{int v,nex;ll w;}e[maxm];
vector<int>res;
void init()
{
    cnt=0;
    memset(head,-1,sizeof head);
}
void add(int u,int v,ll w)
{
    e[cnt].v=v;
    e[cnt].w=w;
    e[cnt].nex=head[u];
    head[u]=cnt++;
}
void add2(int u,int v,ll w,bool op)//是否为有向图
{
    add(u,v,w);
    add(v,u,op?0:w);
}
bool bfs(int s,int t)
{
    queue<int>q;
    memset(level,0,sizeof level);
    level[s]=1;
    q.push(s);
    while(!q.empty())
    {
        int x=q.front();
        q.pop();
        if(x==t)return 1;
        for(int u=head[x];~u;u=e[u].nex)
        {
            int v=e[u].v;ll w=e[u].w;
            if(!level[v]&&w)
            {
                level[v]=level[x]+1;
                q.push(v);
            }
        }
    }
    return 0;
}
ll dfs(int u,ll maxf,int t)
{
    if(u==t)return maxf;
    ll ret=0;
    for(int i=head[u];~i;i=e[i].nex)
    {
        int v=e[i].v;ll w=e[i].w;
        if(level[u]+1==level[v]&&w)
        {
            ll MIN=min(maxf-ret,w);
            w=dfs(v,MIN,t);
            e[i].w-=w;
            e[i^1].w+=w;
            ret+=w;
            if(ret==maxf)break;
        }
    }
    if(!ret)level[u]=-1;//优化,防止重搜,说明u这一路不可能有流量了
    return ret;
}
ll Dinic(int s,int t)
{
    ll ans=0;
    while(bfs(s,t))
        ans+=dfs(s,INF,t);
    return ans;
}
int main()
{
    scanf("%d%d",&n,&m);
    ss=n*n+n+1;ee=n*n+n+2;
    for(int j=1;j<=m;++j)
    {
        scanf("%d%d",&f[j].u,&f[j].v);
    }
    for(int i=1;i<=n;++i)
    {
        init();
        memset(vis,0,sizeof vis);
        for(int j=1;j<=n;++j)
        {
            now[j]=n-1;
        }
        for(int j=1;j<=m;++j)
        {
            add2(n*n+f[j].u,ee,1,1);
            //printf("n*n+f[j].u->ee:(%d,%d)\n",f[j].u,ee);
            vis[min(f[j].u,f[j].v)][max(f[j].u,f[j].v)]=1;
            now[f[j].v]--;
        }
        if(!now[i])continue;
        for(int j=1;j<=n;++j)
        {
            if(j!=i)now[j]=min(now[j],now[i]-1);
            if(!now[j])continue;
            add2(ss,n*n+j,now[j],1);
            //printf("ss->n*n+j:(%d,%d)\n",ss,j);
            //printf("i:%d j:%d now:%d\n",i,j,now[j]);
        }
        for(int j=1;j<=n;++j){
            if(j==i){
                for(int k=j+1;k<=n;++k){
                    if(!vis[j][k]){
                        add2(n*n+j,ee,1,1);
                    }
                }
            }
            else{
                for(int k=j+1;k<=n;++k){
                    if(!vis[j][k]){
                        if(k==i){
                            add2(n*n+k,ee,1,1);
                        }
                        else{
                            add2(n*n+j,(j-1)*n+k,1,1);
                            add2(n*n+k,(j-1)*n+k,1,1);
                            add2((j-1)*n+k,ee,1,1);
                        }
                    }
                }
            }
        }
        ll ans=Dinic(ss,ee);
        //printf("i:%d ans:%lld\n",i,ans);
        if(ans==n*(n-1)/2)res.push_back(i);
    }
    int sz=res.size();
    for(int i=0;i<sz;++i){
        printf("%d%c",res[i]," \n"[i==sz-1]);
    }
    return 0;
}
