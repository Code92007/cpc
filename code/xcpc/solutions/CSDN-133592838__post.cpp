#include<bits/stdc++.h>
//#include<iostream>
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
const int N=1e3+10,M=200,W=205,mod=998244353;
int t,n,a[N][3],dp[2][3][W][W],id[3][2];
void upd(int &x,int y){
    x=max(x,y);
}
int main(){
    //freopen("jinan.in","r",stdin);
    //freopen("jinan.out","w",stdout);
    rep(j,0,2){
        int c=0;
        rep(k,0,2){
            if(j==k)continue;
            id[j][c++]=k;
        }
    }
    sci(t);
    while(t--){
        sci(n);
        rep(i,0,n-1){
            rep(j,0,2){
                sci(a[i][j]);
            }
        }
        memset(dp,128,sizeof dp);
        rep(j,0,2){
            rep(k,0,1){
                rep(l,0,1){
                    dp[0][j][k][l]=a[0][j]-k-l;
                }
            }
        }
        rep(i,0,n-2){
            int cur=i&1,nex=cur^1;
            memset(dp[nex],128,sizeof dp[nex]);
            rep(j,0,2){
                int f=id[j][0],s=id[j][1];
                rep(k,0,M){
                    rep(l,0,M){
                        //printf("i:%d j:%d k:%d l:%d dp:%d\n",i,j,k,l,dp[cur][j][k][l]);
                        rep(m,0,2){
                            int nf=id[m][0],ns=id[m][1];
                            int vf=(nf==j?1:(nf==f?k+(k>0):l+(l>0)));
                            int vs=(ns==j?1:(ns==f?k+(k>0):l+(l>0)));
                            upd(dp[nex][m][vf][vs],dp[cur][j][k][l]+a[i+1][m]-vf-vs);
                        }
                    }
                }
            }
        }
        int ans=0;
        rep(j,0,2){
            rep(k,0,M){
                rep(l,0,M){
                    upd(ans,dp[(n-1)&1][j][k][l]);
                }
            }
        }
        pte(ans);
    }
    return 0;
}
