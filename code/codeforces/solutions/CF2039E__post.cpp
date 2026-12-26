#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
const int N=1e6+10,mod=998244353;
int t,n,f[N],sum,pre[N];
int main(){
    int up=1e6;
    rep(i,3,up){
        f[i]=1ll*i*(i-3)/2%mod;
        f[i]=(f[i]+sum)%mod;
        sum=(sum+1ll*f[i]*i%mod)%mod;
        pre[i]=(pre[i-1]+f[i])%mod;
    }
    scanf("%d",&t);
    while(t--){
        scanf("%d",&n);
        if(n==2)puts("1");
        else{
            int ans=(pre[n]+n-1)%mod;
            printf("%d\n",ans);
        }
    }
    return 0;
}
