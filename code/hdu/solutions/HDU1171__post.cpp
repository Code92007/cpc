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
const int mod=1e9;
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
int n,num[55],v[55],dp[250005],tot,cap;
void init()
{
	mem(num,0);
	mem(v,0);
	mem(dp,0);
	tot=0;
}
int main()
{
   while(~scanf("%d",&n)&&n>0)
   {
   	init();
   	rep(i,0,n-1)
   	{
   		sci(v[i]);
		sci(num[i]);
		tot+=v[i]*num[i];
   	}
   	cap=tot/2;//背包容量
   	rep(i,0,n-1)
   	{
   		rep(k,0,num[i]-1)
   		{
   			per(j,cap,v[i])
   			dp[j]=max(dp[j],dp[j-v[i]]+v[i]);
   		}
   	}
   	printf("%d %d\n",tot-dp[cap],dp[cap]);
   }
   return 0;
}
