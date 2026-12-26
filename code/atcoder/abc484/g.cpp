//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<map>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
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
const int N=2e3+10,M=10,K=(1<<8)+5,mod=998244353;
char s[N],t[2][M];
int n,m[2],dp[N][2][K],ans;
vector<int>can[N][2];
void add(int &x,int y){
    x=(x+y)%mod;
}
void dfs(int j,int i,int p,int c,int v){
    if(c==m[i]){
        can[j][i].pb(v);
        return;
    }
    rep(k,0,1){
        int w=2*v+k;
        char z=k+'0';
        char x=t[i][c];
        if(x!='?' && x!=z)continue;
        char y=s[p];
        if(y!='?' && y!=z)continue;
        dfs(j,i,p+1,c+1,w);
    }
}
int main(){
    scanf("%s%s%s",s,t[0],t[1]);
    n=strlen(s);
    rep(j,0,n-1){
        rep(i,0,1){
            m[i]=strlen(t[i]);
            can[j][i].clear();
            dfs(j,i,j,0,0);
            for(auto &w:can[j][i]){
                printf("j:%d i:%d w:%d\n",j,i,w);
            }
        }
    }
    dp[0][0][0]=1;
    rep(i,0,n-1){
        int up=(1<<8)-1;
        rep(x,0,1){
            rep(j,0,up){
                if(!dp[i][x][j])continue;
                rep(y,0,1){
                    if(x==1 && y==1)continue;
                    int z=m[y];
                    for(auto &w:can[i][y]){
                        //printf("i:%d x:%d j:%d y:%d w:%d\n",i,x,j,y,w);
                        int nj=(j<<z)|w;
                        nj&=up;
                        add(dp[i+z][y][nj],dp[i][x][j]);
                    }
                }
            }
        }
    }
    rep(i,0,1){
        int up=(1<<8)-1;
        rep(j,0,up){
            add(ans,dp[n][i][j]);
        }
    }
    printf("%d\n",ans);
    return 0;
}