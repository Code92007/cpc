#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int T,n,m;
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d%d",&n,&m);
        int ans=1;
        for(int i=1;i<=n;++i){
            int b;
            scanf("%d",&b);
            ans=1ll*ans*min(i,m-b+1)%mod;
        }
        printf("%d\n",ans);
    }
}
