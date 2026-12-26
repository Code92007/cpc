#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=505;
double P,p[N],dp[N][N];
//dp[i][j] 表示前i场 最大连续W 不超过j场的概率
int n;
int main(){
    while(~scanf("%d%lf",&n,&P) && n){
        p[0]=1;
        for(int i=1;i<=n;++i){
            p[i]=p[i-1]*P;
        }
        for(int i=0;i<=n;++i){
            dp[0][i]=1;
        }
        for(int i=1;i<=n;++i){
            for(int j=0;j<=n;++j){//循环到n 因为dp[i-1-(j+1)][j]可能j会超范围
                dp[i][j]=dp[i-1][j];
                if(j==i-1)dp[i][j]-=p[j+1];
                else if(j<i-1)dp[i][j]-=dp[i-1-(j+1)][j]*(1.0-P)*p[j+1];
            }
        }
        double ans=0;
        for(int i=1;i<=n;++i){
            ans+=i*(dp[n][i]-dp[n][i-1]);
        }
        printf("%.6lf\n",ans);
    }
    return 0;
}
