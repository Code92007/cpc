#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10,mod=1e9+7;
int n,dp[N][N],sum[N][N];
int main(){
    scanf("%d",&n);
    dp[1][1]=sum[1][1]=1;
    for(int i=2;i<=n;++i){
        for(int j=1;j<=i;++j){
            if(i%2==0){
                dp[i][j]=(sum[i-1][i-1]-sum[i-1][j-1]+mod)%mod;//上一位置rank[j,i-1]
            }
            else{
                dp[i][j]=sum[i-1][j-1];//上一位置rank[1,j-1]
            }
            sum[i][j]=(sum[i][j-1]+dp[i][j])%mod;
        }
    }
    printf("%d\n",sum[n][n]);
    return 0;
}
