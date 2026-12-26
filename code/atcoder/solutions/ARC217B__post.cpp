#include<bits/stdc++.h>
using namespace std;
const int N=5e5+10,mod=998244353;
int t,n,k,pw[N];
bool vis[N];

void sol(){
    scanf("%d%d",&n,&k);
    fill(vis+1,vis+n+1,false);
    int mx=0,ans=0;
    for(int i=1;i<=k;++i){
        int x;
        scanf("%d",&x);
        vis[x]=true;
        if(x<mx)ans=(ans+pw[x-1])%mod;//初始前缀的贡献和
        mx=max(mx,x);
    }

    int len=0,ways=1;
    for(int x=n;x>=1;--x){
        if(vis[x])continue;
        int cnt=len+(x<mx);//即题解中的c
        ans=(1ll*ans*(len+1)+1ll*ways*cnt%mod*pw[x-1])%mod;
        ways=1ll*ways*(len+1)%mod;
        ++len;//即题解中的r
    }
    printf("%d\n",ans);
}

int main(){
    pw[0]=1;
    for(int i=1;i<N;++i){
        pw[i]=pw[i-1]*2%mod;
    }
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
