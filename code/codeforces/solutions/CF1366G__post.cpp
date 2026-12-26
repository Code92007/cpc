#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define fi first
#define se second
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define sci(a) scanf("%d",&(a))
const int N=1e4+10,INF=0x3f3f3f3f;
int dp[N][N],to[N],n,m;
char s[N],t[N];
int main(){
    scanf("%s%s",s+1,t+1);
    n=strlen(s+1);m=strlen(t+1);
    rep(i,1,n){
        if(s[i]=='.'){
            to[i]=-1;
            continue;
        }
        int cnt=1;
        rep(j,i+1,n){
            if(s[j]=='.')cnt--;
            else cnt++;
            if(cnt==0){
                to[i]=j;//[i,j]是最短的合法括号序列 其中字母为( .为右
                break;
            }
        }
    }
    memset(dp,INF,sizeof dp);
    dp[0][0]=0;
    rep(i,0,n-1){
        rep(j,0,m){//删掉这位
            dp[i+1][j]=min(dp[i+1][j],dp[i][j]+1);
            if(s[i+1]=='.' && j){
                dp[i+1][j-1]=min(dp[i+1][j-1],dp[i][j]);
            }
            else if(j+1<=m && s[i+1]==t[j+1]){
                dp[i+1][j+1]=min(dp[i+1][j+1],dp[i][j]);
            }
            if(~to[i+1]){//字母区间[i+1,to[i+1]]
                dp[to[i+1]][j]=min(dp[to[i+1]][j],dp[i][j]);
            }
        }
    }
    printf("%d\n",dp[n][m]);
    return 0;
}
