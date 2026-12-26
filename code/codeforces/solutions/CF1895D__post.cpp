// Problem: D. XOR Construction
// Contest: Codeforces - Educational Codeforces Round 157 (Rated for Div. 2)
// URL: https://codeforces.com/contest/1895/problem/D
// Memory Limit: 512 MB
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
const int N=2e5+10;
int t,n,a[N],xo;
void sol(){
	sci(n);
	//printf("m:%d\n",m);
	rep(i,1,n-1){
		sci(a[i]);
		a[i]^=a[i-1];
	}
	per(j,20,0){
		int cnt=0;
		rep(i,0,n-1){
			cnt+=(a[i]>>j&1);
		}
		if(cnt>n-cnt)xo|=(1<<j);
	}
}
int main(){
	t=1;
	//(t); // t=1
	while(t--){
		sol();
		rep(i,0,n-1){
			printf("%d%c",a[i]^xo," \n"[i==n-1]);
		}
	}
	return 0;
}
