#include <bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
typedef long long ll;
const int N=1e5+10,M=400;
int t,n,m,a[N];
db k,r0,p[N],dp[M+5];
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    cin>>t;
    while(t--){
        cin>>n>>m>>k;
        p[0]=1;
        rep(i,1,M)p[i]=p[i-1]*(1-k);
        cin>>r0;
        memset(dp,0,sizeof dp);
        rep(i,0,n-1)cin>>a[i];
        db ans=0;
        per(i,n-1,0){
            per(j,M,0){
                if(j)dp[j]=max(dp[j],dp[j-1]+k*a[i]*p[j-1]);
                if(i==0 || j==M){
                    if(n-i-j<=m)ans=max(ans,dp[j]+r0*p[j]);
                }
            }
        }
        cout<<fixed<<setprecision(10)<<ans<<endl;
    }
    return 0;
}
/*
r=kpi+(1-k)*r
r=(kpi+(1-k)*(kpj+(1-k)*r0))
=kpi+(1-k)*k*pj+(1-k)^2*r
*/
