#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10,M=100,C=10;
int T,n,dp[N][M],pre[C],p[C];
char s[N];

void sol(){
    memset(pre,0,sizeof pre);
    for(int j=0;j<M;++j){
        dp[0][j]=1;
    }
    ll ans=0;
    for(int i=1;i<=n;++i){
        pre[s[i]-'0']=i;
        for(int j=0;j<C;++j){
            p[j]=pre[j];
        }
        sort(p,p+C,greater<int>());
        for(int j=0;j<M;++j){
            dp[i][j]=i+1;
        }
        for(int k=1;k<C;++k){
            int u=p[k],w=k*k;
            for(int j=w;j<M;++j){
                dp[i][j]=min(dp[i][j],dp[u][j-w]);
            }
        }
        for(int j=0;j<M;++j){
            ans+=dp[i][j]-1;
        }
    }
    printf("%lld\n",ans);
}

int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d%s",&n,s+1);
        sol();
    }
    return 0;
}
