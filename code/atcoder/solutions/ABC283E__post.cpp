#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10,INF=0x3f3f3f3f;
//dp[i][j][k]:考虑到第i行，第i-1行翻/没翻，第i行翻/没翻的前i-1行均合法的最小操作次数
int n,m,a[N][N],dp[N][2][2];
int main(){
    cin>>n>>m;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            cin>>a[i][j];
        }
    }
    memset(dp,INF,sizeof dp);
    dp[1][0][0]=0;dp[1][0][1]=1;
    for(int i=1;i<=n;++i){
        for(int p=0;p<2;++p){//pre
            for(int c=0;c<2;++c){//cur
                for(int s=0;s<2;++s){//suf
                    bool ok=1;
                    for(int j=1;j<=m;++j){
                        bool ok2=0;
                        if(i-1>=1 && (a[i-1][j]^p)==(a[i][j]^c))ok2=1;
                        if(i+1<=n && (a[i+1][j]^s)==(a[i][j]^c))ok2=1;
                        if(j-1>=1 && (a[i][j-1]^c)==(a[i][j]^c))ok2=1;
                        if(j+1<=m && (a[i][j+1]^c)==(a[i][j]^c))ok2=1;
                        if(!ok2)ok=0;
                    }
                    if(ok)dp[i+1][c][s]=min(dp[i+1][c][s],dp[i][p][c]+s);
                }
            }
        }
    }
    int ans=min(dp[n+1][0][0],dp[n+1][1][0]);
    if(ans==INF)ans=-1;
    cout<<ans<<endl;
    return 0;
}
