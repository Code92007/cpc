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
const int maxn=1e2+10;
const int mod=1e8;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<int,int>
#define pi acos(-1.0)
#define pb push_back
#define lowbit(x) (x&(-x))
#define sci(x) scanf("%d",&(x))
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int n,m;
char s[15];
int mp[105],cnt;//平原置0 山地H置1 A|B==B等价于A&(!B)==0
int dp[110][105][105];
struct node
{
	int state;//行合法状态对应十进制数
	int num;//炮个数
	node():num(0){
	}
}e[105];
bool disjoint(int a,int b)
{
	return (a&b)==0;
}
bool adjacant(int now)
{
	return disjoint(now,now<<1)&&disjoint(now,now<<2);//显然包括(now<<1)&(now<<2)==0的情况
}
int main()
{
   while(~scanf("%d%d",&n,&m))
   {
   	rep(i,0,n-1)
   	{
   		scanf("%s",s);
   		rep(j,0,m-1)
   		{
   		 mp[i]=(mp[i]<<1)+(s[j]=='H');
   		}
   	}
   	rep(i,0,(1<<m)-1)
   	{
   		if(adjacant(i))
   		{
   			int k=i;
   			while(k)e[cnt].num+=(k&1),k>>=1;
   			e[cnt++].state=i;
   		}
   	}
   	rep(j,0,cnt-1)//特判第一行
   	{
   		int pre=e[j].state;
   		if(!disjoint(pre,mp[0]))continue;//和山地相邻
   		dp[0][j][0]=e[j].num;
   	}
   	rep(j,0,cnt-1)//特判第二行
	{
		int pre=e[j].state;
   		if(!disjoint(pre,mp[1]))continue;
   		rep(k,0,cnt-1)
		{
			int now=e[k].state;
			if(!disjoint(now,mp[0]))continue;
			if(!disjoint(pre,now))continue;
			dp[1][j][k]=max(dp[1][j][k],dp[0][k][0]+e[j].num);
		}
	}
   	rep(i,2,n-1)
   	{
   		rep(j,0,cnt-1)
   		{
   			int now=e[j].state;
   			if(!disjoint(now,mp[i]))continue;
   			rep(k,0,cnt-1)
   			{
   				int pre=e[k].state;
   				if(!disjoint(pre,mp[i-1]))continue;
   				if(!disjoint(pre,now))continue;
   				rep(l,0,cnt-1)
   				{
   					int pp=e[l].state;
   					if(!disjoint(pp,mp[i-2]))continue;
   					if(!disjoint(pp,pre))continue;
   					if(!disjoint(pp,now))continue;
   					dp[i][j][k]=max(dp[i][j][k],dp[i-1][k][l]+e[j].num);
   				}
   			}
   		}
   	}
   	int ans=0;
   	rep(i,0,cnt-1)
   	{
   		rep(j,0,cnt-1)
   		{
   			ans=max(ans,dp[n-1][i][j]);
   		}
   	}
   	printf("%d\n",ans);
   }
   return 0;
}
