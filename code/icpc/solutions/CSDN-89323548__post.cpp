#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
typedef long long ll;
int T;
ll n,m,k;
ll a[1005],dp[1005][10][2];
char s[15];
ll cal(ll x,char op,ll y)
{
    if(op=='+')return x+y;
    if(op=='-')return x-y;
    if(op=='*')return x*y;
    if(op=='/')return x/y;
}
int main()
{
    scanf("%d",&T);
    while(T--)
    {
        scanf("%lld%lld%lld",&n,&m,&k);
        for(int i=0;i<=n;++i)
        {
         if(i)scanf("%lld",&a[i]);
         dp[i][0][0]=dp[i][0][1]=k;
         for(int j=1;j<=m;++j)
         {
             dp[i][j][0]=-1e18;//max
             dp[i][j][1]=1e18;//min
         }
        }
        scanf("%s",s+1);
        for(ll i=1;i<=n;++i)
        {
            for(ll j=1;j<=m;++j)
            {
            	if(j>i)break;
                dp[i][j][0]=max(dp[i-1][j][0],cal(dp[i-1][j-1][0],s[j],a[i]));
                dp[i][j][0]=max(dp[i][j][0],cal(dp[i-1][j-1][1],s[j],a[i]));
                dp[i][j][1]=min(dp[i-1][j][1],cal(dp[i-1][j-1][0],s[j],a[i]));
                dp[i][j][1]=min(dp[i][j][1],cal(dp[i-1][j-1][1],s[j],a[i]));
            }
        }
        printf("%lld\n",dp[n][m][0]);
    }
    return 0;
}
