#include<bits/stdc++.h>
using namespace std;
const int N=505,mod=1024523;
int n,m,dp[2][N][N];
char s[N],t[N];
void add(int &x,int y){
    x+=y;
    x%=mod;
}
int main(){
    dp[0][0][0]=1;
    scanf("%d%d",&n,&m);
    scanf("%s%s",s+1,t+1);
    for(int i=0,f=0;i<n+m;++i,f^=1){
        for(int j=0;j<=min(i,n);++j){
            for(int k=0;k<=min(i,n);++k){
                if(s[j+1]==s[k+1])add(dp[f^1][j+1][k+1],dp[f][j][k]);
                if(s[j+1]==t[i+1-k])add(dp[f^1][j+1][k],dp[f][j][k]);
                if(t[i+1-j]==s[k+1])add(dp[f^1][j][k+1],dp[f][j][k]);
                if(t[i+1-j]==t[i+1-k])add(dp[f^1][j][k],dp[f][j][k]);
                dp[f][j][k]=0;
            }
        }
    }
    printf("%d\n",dp[(n+m)&1][n][n]);
    return 0;
}
