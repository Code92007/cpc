#include<cstring>
#include<cstdio>
#include<cmath>
#include<algorithm>
#define ll unsigned long long

using namespace std;

//sigma i=1到n [(ai+b)/c]下取整
bool f(ll a,ll b,ll c,ll n){
    if(a==0){
        return (((n+1)&1)*(b/c))&1;//%mod;
    }
    if(a<c && b<c){
        ll m=(a*n+b)/c;
        if(m==0)return 0;
        return ((n*m)^f(c,c-b-1,a,m-1))&1;//+mod)%mod;
    }
    return ((b/c)*(n+1)+n*(n+1)/2*(a/c)+f(a%c,b%c,c,n))&1;//%mod;
}

ll n,l,r,mn,a,b,ans;

ll solve(ll a,ll b,ll n){
    ll ret=0;
    if(n<=10000){//暴力
        for(int i=0;i<=n;++i){
            ret^=b;b+=a;
        }
    }
    else{//类欧
        for(int i=0;i<40;++i){
            ret^=((ll)f(a,b,1ll<<i,n))<<i;
        }
    }
    return ret;
}
int main(){
    int t;
    scanf("%d",&t);
    for(int i=1;i<=t;i++){
        ans=0;
        scanf("%llu",&n);
        for(l=1;l<=n;l=r+1){
            r=n/(n/l);//[l,r]这一段
            ans^=solve(n/l,n%r,r-l);
        }
        printf("%llu\n",ans);
    }
    return 0;
}
