#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=2e5+10;
char s[2][N];
int n,one,dp[N][2];
int solve(int x,int y){
    if(x>=n-1)return 0;
    if(~dp[x][y])return dp[x][y];
    int &ans=dp[x][y];ans=0;
    if(s[y^1][x] && s[y][x+1])ans=min(solve(x+1,y),solve(x+2,y^1))+1;
    else if(s[y^1][x])ans=min(solve(x+1,y)+1,solve(x+2,y^1));
    else ans=solve(x+1,y);
    return ans;
}
int main(){
    cin>>n;
    for(int i=0;i<2;++i){
        cin>>s[i];
        for(int j=0;j<n;++j){
            one+=(s[i][j]=='1');
            s[i][j]-='0';
        }
    }
    memset(dp,-1,sizeof dp);
    cout<<one-solve(0,0)<<endl;
    return 0;
}
/*
9
010011001
001001010
*/
