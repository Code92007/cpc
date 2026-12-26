#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10,mod=998244353;
int n,a[N];
ll sum,ans;

// 对 0 <= x < len 求 floor((k*x+b)/m) 之和
ll floorsum(ll len,ll m,ll k,ll b){
    ll res=len*(len-1)/2*(k/m)+len*(b/m);
    k%=m,b%=m;
    ll y=k*len+b;
    if(y<m)return res;
    return res+floorsum(y/m,k,m,y%m);
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    sort(a+1,a+n+1);
    a[n+1]=a[n]+1;
    for(int i=1;i<=n;++i){
        sum+=a[i];
        int len=a[i+1]-a[i];
        if(!len)continue;
        ll b=sum+1ll*(n-i)*a[i];
        ans+=len+floorsum(len,n,n-i,b);
    }
    printf("%lld\n",ans%mod);
    return 0;
}
