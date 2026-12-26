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
#define scll(x) scanf("%I64d",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int t,n,v[maxn],vmax;
double dp[maxn],p[maxn],pmax;
//dp[i]记录偷i价值时不被抓的概率 只要大于上界就是可偷的
int main()
{
   sci(t);
   while(t--)
   {
   	 sclf(pmax);pmax=1-pmax;//不被抓的概率
	 sci(n);
	 vmax=0;
   	 rep(i,0,n-1)
   	 {
   	 	sci(v[i]);
   	 	vmax+=v[i];
   	 	sclf(p[i]);
   	 	p[i]=1-p[i];//不被抓的概率
   	 }
   	 mem(dp,0);//初始认为偷了必被抓
   	 dp[0]=1;//不偷不被抓
   	 rep(i,0,n-1)
   	 {
   	 	per(j,vmax,v[i])
   	 	{
			dp[j]=max(dp[j],dp[j-v[i]]*p[i]);//偷相同不被抓概率增大 显然更优
   	 	}
   	 }
   	 int ans=0;
   	 per(j,vmax,0)
   	 {
   	 	if(dp[j]>=pmax)
   	 	{
   	 		ans=j;
   	 		break;
   	 	}
   	 }
   	 printf("%d\n",ans);
   }
   return 0;
}
