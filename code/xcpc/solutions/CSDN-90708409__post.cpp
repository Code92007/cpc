#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll dp[15][110][110],n;
int t,a[15],mod,cnt;
ll dfs(int pos,int sum,int remain,bool limit)
{
    if(!pos)return sum==mod&&remain==0;
    if(!limit&&~dp[pos][sum][remain])return dp[pos][sum][remain];
    ll ans=0;
    int up=limit?a[pos]:9;
    for(int i=0;i<=up;++i)
    {
        if(sum+i>mod)break;//如果当前数位和已超 剪枝
        ans+=dfs(pos-1,sum+i,(remain*10+i)%mod,limit&&i==up);
    }
    if(!limit)dp[pos][sum][remain]=ans;
    return ans;
}
ll solve(ll n)
{
    ll ans=0;
	cnt=0;
    while(n)
    {
        a[++cnt]=n%10;
        n/=10;
    }
    for(int i=1;i<=9*cnt;++i)//枚举数位和mod=i
    {
        mod=i;
        memset(dp,-1,sizeof dp);
        ans+=dfs(cnt,0,0,1);
    }
    return ans;
}
int main()
{
    scanf("%d",&t);
    for(int i=1;i<=t;++i)
    {
        scanf("%lld",&n);
        printf("Case %d: %lld\n",i,solve(n));
    }
    return 0;
}
