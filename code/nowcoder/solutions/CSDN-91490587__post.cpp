#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=1e6;
int T;
map<ll,ll>ans;
ll f[maxn+5],n;
void init()
{
    for(ll i=2;i<=maxn;++i)
	f[i]=f[i/2]+f[i-i/2]+(i-i/2*2);
}
ll dfs(ll x)
{
    if(x<=maxn)return f[x];
    if(ans.count(x))return ans[x];
    return ans[x]=dfs(x/2)+dfs(x-x/2)+(x-x/2*2);
}
int main()
{
    init();
    scanf("%d",&T);
    while(T--)
    {
        scanf("%lld",&n);
        printf("%lld\n",dfs(n));
    }
    return 0;
}
