#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
const int N=5e6+10,M=15e6+10,mod=1e9+7;
const int mx=10000000;
ull k1,k2;
int t,n,m,a[N],b[N];
ll ans,now;
ull xorS(){
    ull k3=k1,k4=k2;
    k1=k4;
    k3^=(k3<<23);
    k2=k3^k4^(k3>>17)^(k4>>26);
    return k2+k4;
}
void gen(int n,ull _k1,ull _k2){
    k1=_k1,k2=_k2;
    for(int i=1;i<=n;++i){
        a[i]=xorS()%mx+1;
        b[i]=xorS()%mx+1;
    }
}
int main(){
    while(~scanf("%d%d%llu%llu",&n,&m,&k1,&k2)){
        gen(n,k1,k2);
        for(int i=1;i<=n;++i){
            b[i]=a[i]+b[i];
        }
        sort(a+1,a+n+1,greater<int>());
        sort(b+1,b+n+1,greater<int>());
        ans=a[1];now=a[1];
        int na=1,nb=0;
        for(int i=2;i<=m;++i){
            ll v1=0,v2=0;
            if(na+1<=n){
                v1=now+a[na+1];
            }
            if(na-1>=0 && nb+1<=n){
                v2=now-a[na]+b[nb+1];
            }
            if(v1>v2){
                na++;
                now=v1;
            }
            else{
                na--;
                nb++;
                now=v2;
            }
            ans^=now;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
