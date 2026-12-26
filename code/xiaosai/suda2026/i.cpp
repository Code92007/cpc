#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<cmath>
#include<algorithm>
#include<random>
#include<map>
#include<unordered_map>
#include<set>
using namespace std;
typedef long long ll;
const int N=62,mod=998244353;
int t,n,r;
ll b[N],x,mx,ans;
int sol(){
    mx=r=ans=0;
    memset(b,0,sizeof b);
    scanf("%d",&n);
    for(int j=1;j<=n;j++){
        scanf("%lld",&x);
        x=(x<<1)|1;
        for(int i=N-1;i>=0;i--){
            int w=x>>i&1;
            if(!w)continue;
            if(!b[i]){
                b[i]=x;
                r++;
                break;
            }
            x^=b[i];
        }
    }
    for(int i=N-1;i>=0;i--){
        mx=max(mx,mx^b[i]);
    }
    if(mx&1)mx^=1;
    for(int i=N-1;i>=0;i--){
        if(mx>>i&1)mx^=b[i];
    }
    if(!mx){
        ans=1;
        for(int i=1;i<=n-r;++i){
            ans=2ll*ans%mod;
        }
    }
    return ans;
}
int main(){
    scanf("%d",&t);
    while(t--){
        printf("%d\n",sol());
    }
    return 0;
}