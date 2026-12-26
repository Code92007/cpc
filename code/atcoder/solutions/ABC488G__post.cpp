#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
const int mod=998244353;
ll a,s;
double rt;
ll root(ll n){
    ll t=(ll)(n*rt);
    i128 v=(i128)a*n*n;
    while((i128)t*t>v){
        --t;
    }
    while((i128)(t+1)*(t+1)<=v){
        ++t;
    }
    return t;
}
// 当前斜率为 (sqrt(a)+p)/q
i128 f(ll n,ll p,ll q){
    ll k=(s+p)/q;
    ll b=k*q-p;
    ll m=(root(n)-n*b)/q;
    i128 ans=(i128)k*n*(n+1)/2;
    if(!m)return ans;
    return ans+n*m-f(m,b,(a-b*b)/q);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        ll n;
        scanf("%lld%lld",&n,&a);
        rt=sqrt((double)a);
        s=root(1);
        printf("%lld\n",(ll)(f(n,0,1)%mod));
    }
    return 0;
}
