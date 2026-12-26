#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define sci(a) scanf("%d",&(a))
typedef long long ll;
const int N=1e5+10;
ll lcm(ll x,ll y){
    return x/__gcd(x,y)*y;
}
int n;
ll a[N],suf[N],ans;
int main(){
    sci(n);
    rep(i,1,n){
        scanf("%lld",&a[i]);
    }
    suf[n]=a[n];
    per(i,n-1,1){
        suf[i]=__gcd(suf[i+1],a[i]);
    }
    ans=lcm(a[1],suf[2]);
    rep(i,2,n-1){
        ans=__gcd(ans,lcm(a[i],suf[i+1]));
    }
    printf("%lld\n",ans);
    return 0;
}
