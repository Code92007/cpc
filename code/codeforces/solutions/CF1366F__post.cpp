#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e3+10,INF=0x3f3f3f3f,mod=1e9+7,inv2=(mod+1)/2;
int n,m,q,c,dp[N][N],ans[N];//dp[i][j]表示走了i步 此时在j的最大权值
ll res;
struct edge{
    int u,v,w;
}e[N];
struct line{
    ll k,b;
}l[N],stk[N];
bool operator<(line a,line b){
    return a.k<b.k||(a.k==b.k && a.b<b.b);
}
ll f(line a,ll x){
    return (a.k*x+a.b)%mod;
}
int main(){
    scanf("%d%d%d",&n,&m,&q);
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
    }
    memset(dp,-INF,sizeof dp);//注意初始化 起初均不可达
    dp[0][1]=0;
    for(int i=1;i<n;++i){//最少要n-1步可达 图上任意点/边
        for(int j=1;j<=m;++j){
            dp[i][e[j].u]=max(dp[i][e[j].u],dp[i-1][e[j].v]+e[j].w);
            dp[i][e[j].v]=max(dp[i][e[j].v],dp[i-1][e[j].u]+e[j].w);
            ans[i]=max(ans[i],dp[i][e[j].u]);
            ans[i]=max(ans[i],dp[i][e[j].v]);
        }
        res=(res+ans[i])%mod;
    }
    //printf("%lld\n",res);
    for(int j=1;j<=m;++j){
        ll v=-INF;
        for(int i=0;i<n;++i){
            v=max(v,max(dp[i][e[j].u],dp[i][e[j].v])-(ll)i*e[j].w);
        }
        l[j].k=e[j].w;
        l[j].b=v;
    }
    sort(l+1,l+m+1);
    l[0].k=l[0].b=0;
    stk[c=1]=l[0];//放入x轴 第一条线与x轴求交点
    for(int i=1;i<=m;++i){
        while(c>1 && (stk[c].b-l[i].b)*(stk[c].k-stk[c-1].k)<=(stk[c-1].b-stk[c].b)*(l[i].k-stk[c].k))c--;//注意只有第一条线和第二条线一定不平行才可以这么用
        stk[++c]=l[i];
    }
    for(int i=2;i<=c;++i){//考虑直线 在[n,q]中露出哪些点
        ll l=max((ll)n,(stk[i-1].b-stk[i].b)/(stk[i].k-stk[i-1].k)+1);//+1是为了每个区间(l,r]不重不漏 如果上一交点为7.5 显然上次r为7 本次l为8
        ll r=(i==c)?q:min((ll)q,(stk[i].b-stk[i+1].b)/(stk[i+1].k-stk[i].k));//9.5算9
        if(l>r)continue;
        //printf("l:%lld r:%lld\n",l,r);
        res=(res+(f(stk[i],l)+f(stk[i],r))%mod*(r-l+1)%mod*inv2%mod)%mod;
    }
    printf("%lld\n",res);
    return 0;
}
