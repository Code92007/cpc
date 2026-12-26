#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
const int mod=1e9+7;
int t,n,m,v,dp[maxn];
bitset<maxn>np;
bool ok()
{
    for(int i=maxn-2;i>=1;--i)
        dp[i]+=dp[i+1];
    for(int i=2;i<maxn;++i)
    {
        if(np[i])continue;
        ll num=0;
        for(ll now=i;now<maxn;now*=i)
        {
            for(int j=now;j<maxn;j+=now)
                num+=dp[j];
        }
        if(num)return 0;
    }
    return 1;
}
int main()
{
    scanf("%d",&t);
    for(int i=2;i<maxn;++i)
    for(int j=i+i;j<maxn;j+=i)
        np[j]=1;
    while(t--)
    {
        for(int i=1;i<maxn;++i)
        dp[i]=0;
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i)
        {
          scanf("%d",&v);
          dp[v]++;
        }
        for(int i=1;i<=m;++i)
        {
            scanf("%d",&v);
            dp[v]--;
        }
        puts(ok()?"equal":"unequal");
    }
    return 0;
}
