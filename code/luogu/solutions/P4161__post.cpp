#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
const int N=1e3+10;
typedef long long ll;
int n,pr[N],d[N],cnt;
ll dp[N];
int main(){
    scanf("%d",&n);
    rep(i,2,n){
        if(!d[i]){
            d[i]=i;
            pr[cnt++]=i;
        }
        for(int j=0,k;(k=pr[j]*i)<=n;++j){
            d[k]=pr[j];
            if(d[i]==pr[j])break;
        }
    }
    dp[0]=1;
    rep(i,0,cnt-1){
        per(j,n,1){
            for(int k=pr[i];k<=j;k*=pr[i]){
                dp[j]+=dp[j-k];
            }
        }
    }
    rep(i,1,n)dp[i]+=dp[i-1];
    printf("%lld\n",dp[n]);
    return 0;
}
