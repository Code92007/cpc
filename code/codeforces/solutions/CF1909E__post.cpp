// Problem: E. Multiple Lamps
// Contest: Codeforces - Pinely Round 3 (Div. 1 + Div. 2)
// URL: https://codeforces.com/contest/1909/problem/E
// Memory Limit: 256 MB
// Time Limit: 3000 ms
//
// Powered by CP Editor (https://cpeditor.org)

#include<bits/stdc++.h>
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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=2e5+10,M=21;
int t,n,m,u[N],v[N],lg[1<<M],st,st2;
vector<int>leg[M];
void init(){
	rep(i,1,(1<<M)-1){
		lg[i]=lg[i>>1]+1;
	}
	rep(i,1,19){
		int up=1<<i;
		rep(j,1,up-1){
			int vis=0;
			rep(k,1,i){
				if(j>>(k-1)&1){
					for(int l=k;l<=i;l+=k){
						vis^=(1<<l);
					}
				}
			}
			if(__builtin_popcount(vis)<=i/5){
				leg[i].pb(j);
			}
		}
	}
}
void sol(){
	sci(n),sci(m);
	rep(i,1,m){
		sci(u[i]),sci(v[i]);
		u[i]--,v[i]--;
	}
	if(n>=20){
		printf("%d\n",n);
		rep(i,1,n){
			printf("%d%c",i," \n"[i==n]);
		}
		return;
	}
	for(auto w:leg[n]){
		bool ok=1;
		rep(i,1,m){
			if(w>>u[i]&1 && !(w>>v[i]&1)){
				ok=0;
				break;
			}
		}
		if(ok){
			int sz=__builtin_popcount(w);
			printf("%d\n",sz);
			rep(j,0,sz-1){
				printf("%d%c",lg[w&(-w)]," \n"[j==sz-1]);
				w-=w&(-w);
			}
			return;
		}
	}
	puts("-1");
}
int main(){
	init();
	//sieve();
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
