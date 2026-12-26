#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
int n,m,inv;
unordered_map<int,int> dp;

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int f(int x){
    auto it=dp.find(x);
    if(it!=dp.end())return it->second;

    int sum=n;
    for(int l=2,r;l<=min(n,x);l=r+1){
        int q=x/l;
        r=min(n,x/q);
        sum=(sum+1ll*(r-l+1)*f(q))%mod;
    }
    return dp[x]=1ll*sum*inv%mod;
}

int main(){
    scanf("%d%d",&n,&m);
    inv=modpow(n-1,mod-2,mod);
    printf("%d\n",f(m));
    return 0;
}
