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
#include <functional>
const int INF=0x3f3f3f3f;
const int maxn=1e4+10;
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
#define lowbit(x) (x&(-x))
#define sci(x) scanf("%d",&(x))
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int n,m,dis[11][11],cnt;
int dp[1<<11][11];
struct node
{
	int x,y,num;
	node(){
	}
	node(int xx,int yy,int nn):x(xx),y(yy),num(nn){
	}
};
node e[15];
int cal(node a,node b)
{
	return abs(a.x-b.x)+abs(a.y-b.y);
}
void init()
{
	mem(dis,INF);
	cnt=0;
}
int main()
{
   while(~scanf("%d%d",&n,&m))
   {
   	init();
   	rep(i,0,n-1)
   	{
   		rep(j,0,m-1)
   		{
   			int num;
   			sci(num);
   			if(num||(i==0&&j==0))
   			{
   			  e[cnt++]=node(i,j,num);
   			}
   		}
   	}
   	rep(i,0,cnt-1)
   	{
   		dis[i][i]=0;
   		rep(j,i+1,cnt-1)
   		{
   			dis[i][j]=dis[j][i]=cal(e[i],e[j]);
   		}
   	}
   	rep(s,0,(1<<cnt)-1)fill(dp[s],dp[s]+cnt,INF);
   	dp[(1<<cnt)-1][0]=0;
   	per(s,(1<<cnt)-2,0)
   	{
   		rep(i,0,cnt-1)//若i不在s里 势必会使答案更大而不影响 并且用只用dp[s|(1<<j)][j]
   		{
   			rep(j,0,cnt-1)
   			{
   				if(!((s>>j)&1))//j还没访问过 去j 现在在i
				 dp[s][i]=min(dp[s][i],dp[s|(1<<j)][j]+dis[i][j]);
   			}
   		}
   	}
   	printf("%d\n",dp[0][0]);
   }
   return 0;
}
