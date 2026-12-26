#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
int tr[N],a[N],x[N],h[N],dp[N],dep[N],pos[N],mx,n,m;
bool in[N];
void upd(int x,int v){for(int i=x;i<=m;i+=i&-i)tr[i]=max(tr[i],v);}
int ask(int x){int ans=0;for(int i=x;i;i-=i&-i)ans=max(ans,tr[i]);return ans;}
int main()
{
    scanf("%d",&n);
    for(int i=1;i<=n;++i)
    {
        scanf("%d",&h[i]);
        x[i]=h[i];
    }
    sort(x+1,x+n+1);
    m=unique(x+1,x+n+1)-(x+1);
    for(int i=1;i<=n;++i)
    {
        h[i]=lower_bound(x+1,x+m+1,h[i])-x;
        dp[i]=ask(h[i])+1;
        upd(h[i],dp[i]);
        mx=max(mx,dp[i]);
    }
    pos[mx+1]=1<<30;
    for(int i=n;i>=1;--i)
    {
        if(pos[dp[i]+1]>=h[i])
        {
            dep[dp[i]]++;
            in[i]=1;
            pos[dp[i]]=max(pos[dp[i]],h[i]);
        }
    }
    for(int i=1;i<=n;++i)
    printf("%d%c",mx-(in[i]&&dep[dp[i]]==1)," \n"[i==n]);
    return 0;
}
