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
ll n,ans=1,num=1;//ans为最后的答案 num为因子个数
ll prime[]={1,2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
void dfs(int k,ll now,ll cnt,int last)//当前到第k个数,当前ans,当前num,k的最大因子个数
{
	if(k==17)
	{
		if(cnt>num||cnt==num&&ans>now)//个数尽可能多;个数相同,数尽可能小
		{
			ans=now;
			num=cnt;
		}
		return;
	}
	int t=1;
	for(int i=0;i<=last;++i)//[i,last]个第k个数
	{
	  dfs(k+1,now*t,cnt*(i+1),i);
	  t*=prime[k];
	  if(now*t>n)break;
	}
}
int main()
{
   while(~scanf("%lld",&n))
   {
   dfs(1,1,1,10);
   printf("%lld\n",ans);
   }
   return 0;
}
