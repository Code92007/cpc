#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
typedef long long ll;
#define sci(a) scanf("%d",&(a))
#define ptlle(a) printf("%lld\n",a)
const int N=803;
int n,c[N],x[N];
ll dp[N][N];
void upd(ll &x,ll y){
    x=min(x,y);
}
int main(){
    sci(n);
    rep(i,1,n){
        sci(c[i]);
        c[i+n]=c[i];
    }
    rep(i,1,n)sci(x[i]);
    rep(len,1,n){
        rep(l,1,2*n-len+1){
            int r=l+len-1;
            dp[l][r]=dp[l+1][r]+1+x[c[l]];
            rep(k,l+1,r){
                if(c[k]==c[l]){
                    upd(dp[l][r],dp[l+1][k-1]+dp[k][r]+k-l);
                }
            }
        }
    }
    ll ans=dp[1][n];
    rep(i,2,n){
        upd(ans,dp[i][i+n-1]);
    }
    ptlle(ans);
    return 0;
}
