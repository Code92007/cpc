#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb push_back
const int Q=13,up=1<<13,N=1e3+10;
typedef long long ll;
int n,h[N],cnt;//映射下标
vector<int>ask[Q];
ll res[N],ans[Q];
ll query(vector<int>&q){
    printf("? %d",(int)q.size());
    for(auto x:q){
        printf(" %d",x);
    }
    printf("\n");
    fflush(stdout);
    ll v;
    scanf("%lld",&v);
    return v;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<up;++i){
        if(__builtin_popcount(i)!=6)continue;
        h[++cnt]=i;
        for(int j=0;j<Q;++j){
            if(!(i>>j&1)){//第cnt个映射的这一位为0 就得问第cnt个 求第cnt位没有的方案
                ask[j].pb(cnt);
            }
        }
        if(cnt==n)break;
    }
    for(int j=0;j<Q;++j){
        if(!ask[j].size())continue;
        ans[j]=query(ask[j]);
    }
    //由于任意两个 一个都不是另一个的子集
    //故 对于任意数j来说 必存在i的数中的一位1<<k j里没有1<<k 就覆盖到了j
    for(int i=1;i<=n;++i){
        for(int j=0;j<Q;++j){
            if(h[i]>>j&1){//如果映射在这一位有 就应或上别的在这一位没有值的答案
                res[i]|=ans[j];
            }
        }
    }
    printf("!");
    for(int i=1;i<=n;++i){
        printf(" %lld",res[i]);
    }
    return 0;
}
