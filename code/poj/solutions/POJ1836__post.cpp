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
int n,ans,len,dp[1005],b[1005],up[1005],down[1005];
double a[1005];
void solve()
{
	len=0;ans=n;
	mem(dp,INF);
	rep(i,0,n-1)
	{
	  *lower_bound(dp,dp+n,b[i])=b[i];
	  up[i]=lower_bound(dp,dp+n,INF)-dp;//以i为结尾的LIS
        }
	reverse(b,b+n);
	mem(dp,INF);
	rep(i,0,n-1)
	{
	  *lower_bound(dp,dp+n,b[i])=b[i];
	  down[n-1-i]=lower_bound(dp,dp+n,INF)-dp;
        }
        len=max(len,down[0]);//只降
        rep(i,0,n-2)len=max(len,up[i]+down[i+1]);
	len=max(len,up[n-1]);//只升
        ans=n-len;
}
int main()
{
   sci(n);
   rep(i,0,n-1)
   {
    sclf(a[i]);
    b[i]=a[i]*100000;
   }
   solve();
   printf("%d\n",ans);
   return 0;
}
