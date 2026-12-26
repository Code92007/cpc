#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
class Solution {
    public:
        int dp[10][10];
        bool vis[10][2];
        int key(string &s){
            memset(dp,0,sizeof dp);
            memset(vis,false,sizeof vis);
            int n=s.size(),ans=0;
            for(int i=0;i<n;++i){
                int v=s[i]-'0';
                vis[v][0]=vis[v][1]=true;
                for(int j=0;j<10;++j){
                    if(j==v)continue;
                    dp[v][j]++;
                    if(dp[v][j]<=0){
                        dp[v][j]=1;
                        vis[j][1]=false;//当前不在dp序列中
                    }
                    if(vis[j][1]){
                        ans=max(ans,dp[v][j]);
                    }
                    else if(vis[j][0]){
                        ans=max(ans,dp[v][j]-1);
                    }
                    dp[j][v]--;
                    ans=max(ans,dp[j][v]);
                }
            }
            return ans;
        }
}q;
int main(){
    string ans="1110";
    printf("%d\n",q.key(ans));
    return 0;
}
