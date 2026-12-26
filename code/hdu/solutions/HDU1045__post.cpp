#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <stack>
#include <queue>
const int INF=0x3f3f3f3f;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<int,int>
#define pi acos(-1.0)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define lowbit(x) (x&(-x))
#define sci(x) scanf("%d",&(x))
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int n,cnt,num,head[20],link[20],r[10][10],c[10][10];
int dx[]={1,0,-1,0},dy[]={0,1,0,-1};
char maze[10][10];
bool vis[20];
struct edge{int to,next,w;}e[400];
void init()
{
	mem(maze,0);
	mem(r,-1);
	mem(c,-1);
	mem(link,-1);
	mem(head,-1);
	cnt=0;
	num=0;
}
void add(int u,int v)
{
	e[cnt].to=v;
	e[cnt].next=head[u];
	head[u]=cnt++;
}
bool dfs(int u)
{
	for(int i=head[u];~i;i=e[i].next)
	{
		int v=e[i].to;
		if(!vis[v])
		{
			vis[v]=1;
			if(link[v]==-1||dfs(link[v]))
			{
				link[v]=u;
				return 1;
			}
		}
	}
	return 0;
}
int hungary()
{
	int res=0;
	mem(vis,0);
	mem(link,-1);
	rep(u,0,num-1)
	{
		mem(vis,0);
		res+=dfs(u);
	}
	return res/2;
}
int main()
{
	int n;
	while(~scanf("%d",&n)&&n)
	{
		init();
		rep(i,0,n-1)scanf("%s",maze[i]);
		rep(i,0,n-1)
		{
			rep(j,0,n-1)
			{
				if(r[i][j]==-1&&maze[i][j]=='.')//找到左起第一个未标记的.
				{
					while(j<n&&maze[i][j]=='.')
					{
						r[i][j]=num;//对行映射
						j++;
					}
					num++;
				}
			}
		}
		rep(j,0,n-1)
		{
			rep(i,0,n-1)
			{
				if(c[i][j]==-1&&maze[i][j]=='.')//考虑到num=0影响结果 故初始化为-1
				{
					while(i<n&&maze[i][j]=='.')
					{
						c[i][j]=num;//对列映射
						i++;
					}
					num++;
				}
			}
		}
		rep(i,0,n-1)
		{
			rep(j,0,n-1)
			{
			    add(r[i][j],c[i][j]);//寻找交叉点
			    add(c[i][j],r[i][j]);//无向图
			}
		}
		printf("%d\n",hungary());
	}
	return 0;
}
