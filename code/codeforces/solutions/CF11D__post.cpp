#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb push_back
const int N=19,M=1<<19;
ll dp[M][N],ans;//dp[i][j]表示当前从lowbit(i)出发，访问了i内的点，且到达j的简单路径数
int n,m,u,v;
vector<int>e[N];
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;++i){
        scanf("%d%d",&u,&v);
        u--;v--;
        e[u].pb(v);e[v].pb(u);
    }
    for(int i=0;i<n;++i){
        dp[1<<i][i]=1;
    }
    int up=1<<n;
    for(int i=1;i<up;++i){
        for(int j=0;j<n;++j){
            if(!dp[i][j])continue;
            for(int k=0;k<e[j].size();++k){
                int v=e[j][k];
                if((i&(-i))>(1<<v))continue;//刷后继 为保证无后效性 不能中途变更起点
                if(i&(1<<v)){
                    if((i&(-i))==(1<<v)){
                        ans+=dp[i][j];
                    }
                }
                else{
                    dp[i|(1<<v)][v]+=dp[i][j];//此时v不是i|1<<v最小的 因此保证了起始点不变
                }
            }
        }
    }
    //无向图 每条边正反建 长度为2的环会被dp[12][2]在2->1拓展时统计一次 共m条边
    //此外 dp[123][3] 3->1 和dp[123][2] 2->1 是一个环 顺时针逆时针各一次 每个简单环统计两次
    printf("%lld\n",(ans-m)/2);
    return 0;
}
