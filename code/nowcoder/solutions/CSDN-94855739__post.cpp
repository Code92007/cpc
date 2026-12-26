#include<bits/stdc++.h>
using namespace std;
const int N=15;
const int M=1<<N;
int n,m,k,now,v,sum;
int a[N+5],cnt[M],dp[M];//cnt[i]记录i在二进制下有几个1
bool vis[M];
int main()
{
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i)
    scanf("%d",&a[i]);
    sort(a+1,a+n+1,greater<int>());
    for(int i=1;i<=m;++i)
    {
        scanf("%d",&k);
        now=0;
        while(k--)
        {
            scanf("%d",&v);
            now|=(1<<(v-1));
        }
        vis[now]=1;
    }
    for(int i=1;i<M;++i)
    cnt[i]=cnt[i&(i-1)]+1;//从i-lowbit(i)转移
    for(int i=0;i<M;++i)
    {
        if(vis[i])dp[i]=max(dp[i],a[cnt[i]]);
        for(int j=i;j;j=(j-1)&i)//i的子集j
        {
            int x=i^j;//j关于i的补集x
            if(!vis[x])continue;//用x来免第cnt[i]大的价格
            dp[i]=max(dp[i],dp[j]+a[cnt[i]]);
        }
        for(int j=0;j<n;++j)//最多浪费一个 保证(1<<n)-1被更新到
        dp[i|(1<<j)]=max(dp[i|(1<<j)],dp[i]);
    }
    for(int i=1;i<=n;++i)
    sum+=a[i];
    printf("%d\n",sum-dp[(1<<n)-1]);
    return 0;
}
