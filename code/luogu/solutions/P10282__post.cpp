#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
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
const int N=505,mod=1e9+7;
int n,a[N],b[N],sum[N],sum2[N],dp[N][N];
vector<int>p[N],q[N];
void add(int &x,int y){
    x=(x+y)%mod;
}
int main(){
    sci(n);
    rep(i,1,n){
        sci(a[i]);
        sum[i]=sum[i-1]+a[i];
    }
    rep(i,1,n){
        rep(j,i,n){
            p[i].pb(j);
        }
        sort(p[i].begin(),p[i].end(),[&](int x,int y){
            return 1ll*(sum[x]-sum[i-1])*(y-i+1)>1ll*(sum[y]-sum[i-1])*(x-i+1);//[i,x] [i,y]
        });
    }
    rep(i,1,n){
        sci(b[i]);
        sum2[i]=sum2[i-1]+b[i];
        rep(j,0,i-1){
            q[i].pb(j);
        }
        sort(q[i].begin(),q[i].end(),[&](int x,int y){
            return 1ll*(sum2[i]-sum2[x])*(i-y)>1ll*(sum2[i]-sum2[y])*(i-x);//(x,i] (y,i] 1ll*(sum[i]-sum[x])/(i-x)<1ll*(sum[i]-sum[y])/(i-y)
        });
    }
    dp[0][0]=1;
    rep(i,1,n){
        rep(j,1,n){//(i,j) 对于固定y i伸出去一段 用于固定左端点 j缩进来一段 dp值已知
            int p1=0,p2=0,now=0;
            while(p1<SZ(p[i]) && p2<SZ(q[j])){
                int x=p[i][p1],y=q[j][p2];
                if(1ll*(sum[x]-sum[i-1])*(j-y)<=1ll*(sum2[j]-sum2[y])*(x-i+1)){//[i,x] [y+1,j] 固定i和j
                    add(now,dp[i-1][y]);
                    p2++;
                }
                else{
                    add(dp[x][j],now);
                    p1++;
                }
                //printf("i:%d j:%d now:%d p1:%d p2:%d x:%d y:%d\n",i,j,now,p1,p2,x,y);
            }
            while(p1<SZ(p[i])){
                int x=p[i][p1];
                add(dp[x][j],now);
                p1++;
            }
            //printf("i:%d j:%d dp:%d\n",i,j,dp[i][j]);
        }
    }
    pte(dp[n][n]);
    return 0;
}
