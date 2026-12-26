#include <bits/stdc++.h>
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
using namespace std;
using namespace std;
typedef long long ll;
const int mod=998244353;
struct mat {
    static const int MAXN=65;
    ll c[MAXN][MAXN];
    int m, n;
    mat(){
    	memset(c, 0, sizeof(c));
    	m=n=MAXN;
    }
    mat(int a, int b) : m(a), n(b) {
        memset(c, 0, sizeof(c));
    }
    void clear(){
		memset(c, 0, sizeof(c));
    }
    mat operator * (const mat& temp) {
        mat ans(m, temp.n);
        for (int i = 0; i < m; i ++)
            for (int j = 0; j < temp.n; j ++){
                for (int k = 0; k < n; k ++){
                    ans.c[i][j] += c[i][k] * temp.c[k][j];
                    ans.c[i][j]%=mod;
                }
            }
        return ans;
    }
    mat operator ^(ll n){
        mat M(*this),ans(M.m, M.m);
    	for (int i = 0; i < M.m; i ++)
        ans.c[i][i] = 1;
   		while (n > 0) {
            if (n & 1) ans = ans * M;
            M = M * M;
            n >>= 1;
    	}
        return ans;
	}
}b;
ll n;
int m,a[10]={2,3,5,7,11,13};
int c[17][10],ans;
int has;
int main(){
    scanf("%lld%d",&n,&m);
    rep(i,0,5){
        rep(j,1,m){
            int p=j;
            while(p%a[i]==0)p/=a[i],c[j][i]++;
        }
    }
    rep(i,1,m){
        rep(x,0,63){
            rep(y,0,63){//y->x
                if((y&x)!=y)continue;
                int xs=1;
                rep(z,0,5){
                    int u=x>>z&1,v=y>>z&1;
                    if(!u)continue;
                    if(!v)xs=1ll*xs*c[i][z]%mod;
                }
                b.c[y][x]+=xs;
            }
        }
    }
    b.c[63][64]=1;
    b.c[64][64]=1;
    b=b^(n+1);
    rep(i,0,63){
        ans=(ans+b.c[i][64])%mod;
    }
    ans=(ans+mod-1)%mod;
    pte(ans);
    return 0;
}
