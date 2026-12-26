#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=300*666*2+1;
const int mod=1e8+7;
const int off=300*666;
int n,a[maxn];
ll dp[2][maxn];
int now,last;
int main()
{
    scanf("%d",&n);
    for(int i=1;i<=n;++i)
    scanf("%d",&a[i]);
    now=0;last=1;
    dp[now][off]=1;
    for(int i=1;i<=n;++i)
    {
        swap(now,last);
        for(int j=0;j<maxn;++j)
        dp[now][j]=0;
        for(int j=0;j<maxn;++j)
        {
            if(j==off+666)continue;
            (dp[now][j]+=dp[last][2*off-j])%=mod;
            if(j-a[i]>=0&&j-a[i]<maxn)(dp[now][j]+=dp[last][j-a[i]])%=mod;
        }
    }
    printf("%lld\n",dp[now][off-666]);
    return 0;
}
