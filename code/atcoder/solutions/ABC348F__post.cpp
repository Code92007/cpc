// Problem: F - Oddly Similar
// Contest: AtCoder - Toyota Programming Contest 2024#4（AtCoder Beginner Contest 348）
// URL: https://atcoder.jp/contests/abc348/tasks/abc348_f
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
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
const int N=2e3+5,M=1e3+5;
int n,m,a[N][N],sum;
bitset<N>ans[N];
void sol(){
	sci(n),sci(m);
	rep(i,1,n){
		rep(j,1,m){
			sci(a[i][j]);
		}
	}
	rep(j,1,m){
		bitset<N>b[M];
		rep(i,1,n){
			ans[i]^=b[a[i][j]];
			b[a[i][j]][i]=1;
		}
	}
	rep(i,1,n){
		sum+=ans[i].count();
	}
	printf("%d\n",sum);
}
int main(){
	sol();
	return 0;
}
