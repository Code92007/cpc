#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=25;
const int M=55;
int t,n,m;
ll dp[N][M],ans[M],now;
char a[M],b[M];
bool ok;
vector<int>E[M];
int cx[M*2],cy[M*2],res;
bool vis[M*2];
struct edge{int to,next,w;}e[M*M*2];
void init()
{
    for(int i=1;i<M;++i)
    E[i].clear();
}
void add(int u,int v)
{
    E[u].push_back(v);
}
bool dfs(int u)
{
    for(int i=0;i<E[u].size();++i)
    {
        int v=E[u][i];
        if(!vis[v])
        {
            vis[v]=1;
            if(cy[v]==-1||dfs(cy[v]))
            {
                cx[u]=v;
                cy[v]=u;
                return 1;
            }
        }
    }
    return 0;
}
int hungary(int n)
{
    int res=0;
    memset(cx,-1,sizeof cx);
    memset(cy,-1,sizeof cy);
    for(int u=n;u>=1;--u)
    {
        if(cx[u]==-1)
        {
            memset(vis,0,sizeof vis);
            res+=dfs(u);
        }
    }
    return res;
}
int main()
{
    scanf("%d",&t);
    while(t--)
    {
        ok=1;
        memset(dp,0,sizeof dp);
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i)
        {
            scanf("%s%s",a+1,b+1);
            for(int j=1;j<=m;++j)
            {
                now=0;
                for(int k=1;k<=m;++k)
                {
                    if(a[j]==b[k])
                    dp[i][j]|=(1ll<<k);
                }
            }
        }
        for(int i=1;i<=n;++i)
        {
            for(int j=1;j<=m;++j)
            {
                if(i==1)ans[j]=dp[i][j];
                else ans[j]&=dp[i][j];
                if(!ans[j])ok=0;
            }
        }
        if(!ok){puts("-1");continue;}
        init();
        for(int i=1;i<=m;++i)
        {
            for(int j=1;j<=m;++j)
            if(ans[i]>>j&1)add(i,j);
        }
        res=hungary(m);
        if(res!=m){puts("-1");continue;}
        for(int i=1;i<=m;++i)
        printf("%d%c",cx[i],i==m?'\n':' ');
    }
    return 0;
}
