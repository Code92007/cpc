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
int t,n,m;
ll b[maxn],dp[maxn];
int ans[55],cnt;
void init()
{
	mem(dp,0);
	mem(ans,0);
	cnt=0;
}
int main()
{
   sci(t);
   while(t--)
   {
   	init();
   	sci(n),sci(m);
   	rep(i,0,m)scll(b[i]);
   	dp[0]=1;
   	rep(i,1,m)
   	{
   		if(!b[i])continue;
   		if(cnt==n)break;
   		ll num=b[i]-dp[i];//i这个数有多少个
   		rep(j,1,num)
   		{
   			ans[cnt++]=i;
   			per(k,m,i)//dp[j][k]=dp[j-1][k]+dp[j-1][k-i],故逆序dp[k]=dp[k]+dp[k-i]
			   dp[k]+=dp[k-i];
   		}
   	}
   	rep(i,0,cnt-1)
   	printf("%d%c",ans[i],i==cnt-1?'\n':' ');
   }
   return 0;
}
