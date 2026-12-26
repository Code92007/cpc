#include<bits/stdc++.h>
using namespace std;
const int N=5e3+10;
int n,k,v,a[N],sum;
bool dp[N][N];
vector<int>e[2];
bool ok(){
    if(sum<v)return 0;
    dp[0][0]=1;
    for(int i=1;i<=n;++i){
        for(int j=0;j<k;++j){
            dp[i][j]|=dp[i-1][((j-a[i])%k+k)%k];
            dp[i][j]|=dp[i-1][j];
        }
    }
    if(!dp[n][v%k])return 0;
    int now=v%k;
    //找到一组方案 使得e[0]内的数之和x%k 和v%k 同余
    for(int i=n;i>=1;--i){
        if(dp[i-1][((now-a[i])%k+k)%k]){
            e[0].push_back(i);
            now=((now-a[i])%k+k)%k;
        }
        else{
            e[1].push_back(i);
        }
    }
    return 1;
}
int main(){
    memset(dp,0,sizeof dp);
    scanf("%d%d%d",&n,&k,&v);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        sum+=a[i];
    }
    if(!ok())puts("NO");
    else{
        puts("YES");
        int now=0;
        for(int i=0;i<e[0].size();++i){
            now+=a[e[0][i]];
        }
        for(int i=1;i<e[0].size();++i){
            printf("%d %d %d\n",100000,e[0][i],e[0][0]);//e[0][i]->e[0][0]
        }
        for(int i=1;i<e[1].size();++i){
            printf("%d %d %d\n",100000,e[1][i],e[1][0]);//e[0][i]->e[0][0]
        }
        if(!e[0].size())e[0].push_back((e[1].back()));//除v%k==0情况外 不可能出现!e[0].size()的情形 但v%k==0时0<v 也需要凑齐体积为v的水 找到一个空水箱存储答案
        if(!e[1].size())e[1].push_back((e[0].back()));//所有水箱都用上了 那随便找个放多余水的空水箱
        if(now<v)printf("%d %d %d\n",(v-now)/k,e[1][0],e[0][0]);
        if(now>v)printf("%d %d %d\n",(now-v)/k,e[0][0],e[1][0]);
    }
    return 0;
}
