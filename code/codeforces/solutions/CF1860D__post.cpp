#include<bits/stdc++.h>
// #include<iostream>
// #include<vector>
// #include<queue>
// #include<map>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
//std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
//ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=105,INF=0x3f3f3f3f;
int n,dp[2][N][N*N],cnt0,cnt1;
char s[N];
void upd(int &x,int y){
    x=min(x,y);
}
int main(){
    scanf("%s",s);
    n=strlen(s);
    memset(dp,INF,sizeof dp);
    dp[0][0][0]=0;
    rep(i,0,n-1){
        int v=s[i]-'0',cur=i&1,nex=cur^1;
        memset(dp[nex],INF,sizeof dp[nex]);
        cnt0+=(v==0);
        rep(j,0,n){
            rep(k,0,n*n){
                if(dp[cur][j][k]==INF)continue;
                rep(l,0,1){
                    upd(dp[nex][j+(l==0)][k+j*(l==1)],dp[cur][j][k]+(v!=l));
                }
            }
        }
    }
    cnt1=n-cnt0;
    printf("%d\n",dp[n&1][cnt0][cnt0*cnt1/2]/2);
	return 0;
}
