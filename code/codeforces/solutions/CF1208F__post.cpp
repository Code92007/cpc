#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10,M=2e6+10;
#define fi first
#define se second
typedef pair<int,int> P;
int n,v,ans,a[N];
P dp[M];
//dp[i}:表示i的超集(即子集中包含i)的最大位置和次大位置
void merge(P &a,int x){
    if(x>a.fi){
        a.se=a.fi;
        a.fi=x;
    }
    else if(x>a.se && x!=a.fi){
        a.se=x;
    }
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        scanf("%d",&a[i]);
        merge(dp[a[i]],i);
    }
    for(int i=20;i>=0;--i){
        for(int j=M-1;j>=0;--j){
            if(j>>i&1){//去掉1位的子集 每个向相邻的子集下放答案
                merge(dp[j^(1<<i)],dp[j].fi);
                merge(dp[j^(1<<i)],dp[j].se);
            }
        }
    }
    for(int i=0;i<n-2;++i){//i,n-2,n-1
        int s=0;
        for(int j=20;j>=0;--j){
            if(!(a[i]>>j&1) && dp[s|(1<<j)].fi>i && dp[s|(1<<j)].se>i){
                s|=(1<<j);
            }
        }
        ans=max(ans,a[i]|s);
    }
    printf("%d\n",ans);
    return 0;
}
