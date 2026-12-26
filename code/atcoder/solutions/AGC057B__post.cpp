#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
const int N=1e5+10;
int n;
ll x,a[N];
P b[N];

ll sol(){
    ll mx=*max_element(a+1,a+n+1);
    for(int i=1;i<=n;++i){
        ll l=a[i],r=a[i];
        while(2*l<=mx){
            l*=2;
            r=2*r+x;
        }
        b[i]={l,r};
    }
    sort(b+1,b+n+1);

    ll mn=mx,ans=mx;
    for(int i=n;i>=1;--i){
        if(i<n && b[i].first<b[i+1].first){
            ans=min(ans,2*b[i].first-mn);
        }
        mn=min(mn,b[i].second);
    }
    ans=min(ans,mx-mn);
    return ans<x?0:ans;
}

int main(){
    scanf("%d%lld",&n,&x);
    for(int i=1;i<=n;++i){
        scanf("%lld",&a[i]);
    }
    printf("%lld\n",sol());
    return 0;
}
