#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
const int N=64*64+5,off=300;
//dp[i][j][k]表示选i个点 sumx=j sumy=k时 的 最大的平方项代价之和
int t,n,d,dp[9][610][610],ans[9][32],c;
struct node{
    int d,x,y;
    bool operator<(node &x)const{
        return d<x.d;
    }
}e[N];
int main(){
    for(int x=-32;x<=32;++x){
        for(int y=-32;y<=32;++y){
            e[++c]=node{x*x+y*y,x,y};
        }
    }
    sort(e+1,e+c+1);
    memset(dp,128,sizeof dp);
    dp[0][off][off]=0;
    int now=1;
    for(int r=1;r<=30;++r){
        while(now<=c && e[now].d<=r*r){
            for(int i=1;i<=8;++i){
                for(int j=-r*i;j<=r*i;++j){//i个点 abs(sumx) 不可能超过i*r
                    for(int k=-r*i;k<=r*i;++k){
                        dp[i][j+off][k+off]=max(dp[i][j+off][k+off],dp[i-1][j-e[now].x+off][k-e[now].y+off]+e[now].d);
                    }
                }
            }
            now++;
        }
        for(int i=1;i<=8;++i){
            for(int j=-r*i;j<=r*i;++j){
                for(int k=-r*i;k<=r*i;++k){
                    if(dp[i][j+off][k+off]>0){
                        ans[i][r]=max(ans[i][r],dp[i][j+off][k+off]*i-j*j-k*k);
                    }
                }
            }
        }
    }
    scanf("%d",&t);
    while(t--){
        scanf("%d%d",&n,&d);
        printf("%d\n",ans[n][d]);
    }
    return 0;
}
