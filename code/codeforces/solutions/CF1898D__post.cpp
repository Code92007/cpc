// Problem: D. Absolute Beauty
// Contest: Codeforces - Codeforces Round 910 (Div. 2)
// URL: https://codeforces.com/contest/1898/problem/D
// Memory Limit: 256 MB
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
int t,n,a[N],b[N],p[4];
ll c[4];
void sol(){
	sci(n);
	ll ans=0;
	rep(i,1,n){
		sci(a[i]);
	}
	rep(i,1,n){
		sci(b[i]);
		ans+=abs(a[i]-b[i]);
	}
	int mx=-2e9,mn=2e9;
	rep(i,1,n){
		mx=max(mx,min(a[i],b[i]));
		mn=min(mn,max(a[i],b[i]));
	}
	ptlle(ans+2ll*max(0,mx-mn));
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
