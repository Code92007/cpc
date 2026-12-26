#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

const int N=505;
const int INF=0x7fffffff;

//a[x][y] 代表x到y连的边数 即割
//无向图 a[y][x]=a[x][y]
//点的编号 1-n
int n,m,u,v,w;
int a[N][N],dis[N];
bool vis[N],d[N];

int StoerWagner(int n)
{
    int p=n,ans=INF,mx,t,s,k,i;
    memset(d,0,sizeof d);
    while (--p>0)
    {
        memset(vis,0,sizeof vis);
        memset(dis,0,sizeof dis);
        i=1;
        while (d[i]) i++;
        vis[i]=1;
        for (int j=1;j<=n;j++)
            if(!d[j] && !vis[j])
            	dis[j]=a[i][j];
        t=s=i;
        for (;i<=n;i++)
        {
            mx=0;
            for (int j=1;j<=n;j++)
                if (!d[j] && !vis[j] && mx<dis[j])
                    mx=dis[k=j];
            if (!mx) break;
            vis[k]=1;
            for(int j=1;j<=n;j++)
                if(!d[j] && !vis[j])
                    dis[j]+=a[k][j];
            s=t;
            t=k;
        }
        if (ans>dis[t]) ans=dis[t];
		if (ans==0) return 0;
        d[t]=1;
        for (int j=1;j<=n;j++)
            if (!d[j])
            {
                a[s][j]+=a[t][j];
                a[j][s]+=a[j][t];
            }
    }
    return ans;//返回无向图最小割
}

int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		memset(a,0,sizeof a);
		for(int i=1;i<=m;++i)
		{
			scanf("%d%d%d",&u,&v,&w);//输入是0到n-1的
			u++;v++;
			a[u][v]+=w;
			a[v][u]+=w;
		}
		printf("%d\n",StoerWagner(n));
	}
 	return 0;
}
