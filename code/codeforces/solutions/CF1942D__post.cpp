#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
#include<queue>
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
const int N=1e3+10,M=5e3+10,INF=0x3f3f3f3f;
int t,n,k;
int a[N][N],dp[N][M];//dp[i][j]表示考虑[1,i-1] i强制不取时 前j大的分数和
struct node{
	int v,pos,rk;
};
bool operator<(node c,node d){
	return c.v<d.v;
}
int main(){
    sci(t);
    while(t--){
        sci(n),sci(k);
        rep(i,1,n){
            rep(j,i,n){
                sci(a[i][j]);
            }
        }
        rep(i,0,n+1){
            rep(j,0,k){
                dp[i][j]=-INF;
            }
        }
        dp[0][1]=0;
        rep(i,1,n+1){
            priority_queue<node>q;
            per(j,i-1,0){
                q.push({dp[j][1]+a[j+1][i-1],j,1});//j+1>i-1时表示不考虑选i 恰好统一
            }
            rep(j,1,k){
                if(q.empty())break;
                node x=q.top();q.pop();
                dp[i][j]=x.v;
                int v=x.v,p=x.pos,rk=x.rk;
                if(rk+1<=k && dp[p][rk+1]>-INF)q.push({dp[p][rk+1]+a[p+1][i-1],p,rk+1});
            }
        }
        rep(i,1,k){
            printf("%d%c",dp[n+1][i]," \n"[i==k]);
        }
	}
	return 0;
}
