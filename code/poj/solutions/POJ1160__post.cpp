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
const int maxn=300+10;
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
//dp[i][j]代表前i个村庄 需要j个邮局的最小花费
//
int n,p,a[maxn],sum[maxn],dis[maxn][maxn],dp[maxn][maxn];
int main()
{
   while(~scanf("%d%d",&n,&p))
   {
   rep(i,1,n)sci(a[i]);
   sort(a+1,a+n+1);
   sum[0]=0;
   rep(i,1,n)sum[i]=sum[i-1]+a[i];
   rep(i,1,n)
   {
   	dis[i][i]=0;
   	rep(j,i+1,n)
   	{
   		int mid=(i+j)/2;
   		//画图可证明 坐标零点挪动为a[mid]的前缀和 可理解成每个相加 最后提出a[mid]
   	    //sum[j]-sum[mid]为[mid+1,j]的求和,sum[mid-1]-sum[i-1]为[i,mid-1]的求和
   		dis[i][j]=(sum[j]-sum[mid])-(j-mid)*a[mid]+(mid-i)*a[mid]-(sum[mid-1]-sum[i-1]);
   	}
   }
   mem(dp,INF);
   rep(i,1,n)dp[i][1]=dis[1][i];
   rep(j,2,p)
   {
   		per(i,n,1)
		{
   		rep(k,1,i-1)
   		{
   			//前k个用j-1个邮局 k+1到i用1个邮局
   		   dp[i][j]=min(dp[k][j-1]+dis[k+1][i],dp[i][j]);
   		}
   	    }
   	}
   printf("%d\n",dp[n][p]);//前n个用p个邮局
   }
   return 0;
}
