#include<bits/stdc++.h>
using namespace std;
const int N=105,INF=0x3f3f3f3f;
int t,n,m,dp[N][N],a[N][N],mn[N][N],now[N];
int main(){
    scanf("%d",&t);
    for(int ca=1;ca<=t;++ca){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i){
            for(int j=1;j<=m;++j){
                scanf("%d",&a[i][j]);
            }
        }
        memset(mn,0,sizeof mn);
        for(int l=1;l<=n;++l){
            memset(now,INF,sizeof now);
            for(int r=l;r<=n;++r){
                for(int j=1;j<=m;++j){
                    now[j]=min(now[j],a[r][j]);
                    mn[l][r]+=now[j];
                }
            }
        }
        for(int i=1;i<=n;++i){
            dp[i][i]=2*mn[i][i];
        }
        for(int len=2;len<=n;++len){
            for(int l=1;l+len-1<=n;++l){
                int r=l+len-1;
                dp[l][r]=INF;
                for(int k=l;k+1<=r;++k){
                    dp[l][r]=min(dp[l][r],dp[l][k]+dp[k+1][r]-2*mn[l][r]);
                }
            }
        }
        printf("Case #%d: %d\n",ca,dp[1][n]);
    }
    return 0;
}
