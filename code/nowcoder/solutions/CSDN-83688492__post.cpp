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
const int maxn=1e5+10;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<double,int>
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
int head[4005],cnt,n,m,cx[2005],cy[2005];
bool vis[4005];
char tmp[2005];
struct edge{int to,nex,w;}e[200005];
vector<int>x,y;
void init()
{
	cnt=0;
	mem(head,-1);
}
void add(int u,int v)
{
	e[cnt].to=v;
	e[cnt].nex=head[u];
	head[u]=cnt++;
}
bool dfs(int u)
{
	vis[u]=1;
	for(int i=head[u];~i;i=e[i].nex)
	{
		int v=e[i].to;
		if(!vis[v])
		{
			vis[v]=1;
			if(cy[v-n]==-1||dfs(cy[v-n]))
			{
				cx[u]=v-n;
				cy[v-n]=u;
				return 1;
			}
		}
	}
	return 0;
}
void mincover()
{
	mem(vis,0);
	rep(i,0,n-1)if(cx[i]==-1)dfs(i);
	rep(i,0,n-1)if(!vis[i])x.push_back(i);
	rep(i,n,n+m-1)if(vis[i])y.push_back(i-n);
}
int hungary()
{
	int res=0;
	mem(vis,0);
	mem(cx,-1);
	mem(cy,-1);
	rep(u,0,n-1)
	{
		mem(vis,0);
		res+=dfs(u);
	}
	return res;
}
void output()
{
    int len1=x.size(),len2=y.size();
    printf("%d",len1);
    rep(i,0,len1-1)printf(" %d",1+x[i]);
    puts("");
    printf("%d",len2);
    rep(i,0,len2-1)printf(" %d",1+y[i]);
}
int main()
{
    init();
    sci(n),sci(m);
    rep(i,0,n-1)
    {
    	scanf("%s",tmp);
    	rep(j,0,m-1)
    	{
    		if(tmp[j]=='*')
    		{
    			add(i,n+j);
    			add(n+j,i);
    		}
    	}
    }
    int ans=hungary();
    printf("%d\n",ans);
    mincover();
    output();
	return 0;
}
