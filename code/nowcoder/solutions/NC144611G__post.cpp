#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
typedef long long ll;
const int N=2e5+10,M=32,mod=1e9+7;
int n,a[N];
ll ans;
bool ok(ll x){
    ll now=0,up=1ll<<60;
    for(int i=1;i<=n;++i){
        if(a[i]>x)return 0;
        ll q=x/a[i];
        int p=63-__builtin_clzll(q);
        ll w=1ll<<(60-p);
        now=(now+w-1)/w*w+w;
        if(now>up)return 0;
    }
    return 1;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    ll l=1,r=2e18;
    while(l<=r){
        ll mid=(l+r)/2;
        if(ok(mid))ans=mid,r=mid-1;
        else l=mid+1;
    }
    ans%=mod;
    printf("%lld\n",ans);
    return 0;
}
