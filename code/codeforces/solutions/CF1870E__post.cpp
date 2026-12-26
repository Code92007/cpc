//#include<bits/stdc++.h>
#include<iostream>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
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
typedef unsigned ui;
//typedef __uint128_t L;
const int N=5e3+10;
int t,n,a[N],mex[N][N],pos[N];
bool vis[N];
int main(){
	sci(t);
	while(t--){
		sci(n);
        rep(i,1,n){
            sci(a[i]);
            pos[i]=n+1;
        }
        rep(i,1,n){
            rep(j,0,n)vis[j]=0;
            int now=0;
            rep(j,i,n){
                vis[a[j]]=1;
                while(vis[now])now++;
                mex[i][j]=now;
            }
        }
        rep(r,1,n){
            rep(l,1,r){
                if(mex[l][r] && mex[l][r]!=mex[l+1][r] && mex[l][r]!=mex[l][r-1]){
                    rep(k,0,n){
                        if(pos[k]<l){
                            pos[k^mex[l][r]]=min(pos[k^mex[l][r]],r);
                        }
                    }
                }
            }
        }
        per(i,n,0){
            if(pos[i]<=n){
                printf("%d\n",i);
                break;
            }
        }
	}
	return 0;
}
