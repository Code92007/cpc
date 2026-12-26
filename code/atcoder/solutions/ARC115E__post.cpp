#include<iostream>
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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=5e5+10,mod=998244353;
int n,a[N],dp[N][2],sum[N][2],stk[N],c,ans;
// dp[i][j&1]+=dp[p][j&1]+sum dp[k][j&1^1]*a[i],p为小于ai的最大位置
void add(int &x,int y){
    x=(x+y)%mod;
}
int cal(int l,int r,int v){
    if(l==0)return sum[r][v];
    return (sum[r][v]-sum[l-1][v]+mod)%mod;
}
int main(){
    sci(n);
    dp[0][0]=sum[0][0]=1;
    rep(i,1,n){
        sci(a[i]);
        while(c && a[stk[c]]>=a[i]){
            c--;
        }
        rep(j,0,1){
            if(c)dp[i][j]=(dp[stk[c]][j]+1ll*cal(stk[c],i-1,j^1)*a[i]%mod)%mod;
            else dp[i][j]=1ll*cal(0,i-1,j^1)*a[i]%mod;
            sum[i][j]=(sum[i-1][j]+dp[i][j])%mod;
        }
        stk[++c]=i;
        //printf("i:%d dp:(%d,%d)\n",i,dp[i][0],dp[i][1]);
    }
    if(n&1)ans=(dp[n][1]-dp[n][0]+mod)%mod;
    else ans=(dp[n][0]-dp[n][1]+mod)%mod;
    printf("%d\n",ans);
	return 0;
}
