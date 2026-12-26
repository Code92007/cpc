#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=21,INF=0x3f3f3f3f3f3f3f3fll;
typedef long long ll;
int n,k,a[N],cnt[N],nl,nr;
//dp[i][j]表示i段只考虑[1,j]时的最小代价和
ll dp[M][N],now;
ll cal(int l,int r){
    while(nl<l)now-=(cnt[a[nl]]-1),cnt[a[nl]]--,nl++;
    while(nl>l)nl--,now+=cnt[a[nl]],cnt[a[nl]]++;
    while(nr<r)nr++,now+=cnt[a[nr]],cnt[a[nr]]++;
    while(nr>r)now-=(cnt[a[nr]]-1),cnt[a[nr]]--,nr--;
    return now;
}
//要解决dp[l][k]到dp[r][k]的问题 当前最优决策点[pl,pr] 先解决dp[mid][k] 并确定mid的决策点
void cdq(int x,int l,int r,int pl,int pr){
    int mid=(l+r)/2,up=min(mid,pr),pos=1;
    for(int i=pl;i<=up;++i){
        ll v=cal(i,mid);
        if(dp[x][mid]>dp[x-1][i-1]+v){
            dp[x][mid]=dp[x-1][i-1]+v;
            pos=i;
        }
    }
    if(l<=mid-1)cdq(x,l,mid-1,pl,pos);
    if(mid+1<=r)cdq(x,mid+1,r,pos,pr);
}
int main(){
    memset(dp,INF,sizeof dp);
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    dp[1][0]=0;
    for(int i=1;i<=n;++i){
        dp[1][i]=dp[1][i-1]+cnt[a[i]];
        cnt[a[i]]++;
    }
    nl=1;nr=n;now=dp[1][n];
    for(int i=2;i<=k;++i){
        dp[i][0]=0;
        cdq(i,1,n,1,n);
    }
    printf("%lld\n",dp[k][n]);
	return 0;
}
