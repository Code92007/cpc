// Problem: D. Flipping Range
// Contest: Codeforces - Codeforces Round 768 (Div. 1)
// URL: https://codeforces.com/contest/1630/problem/D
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
const int N=1e6+10;
int t,n,m,g,v,a[N];
ll dp[N][2];
//考虑等价类 当前等价类内被翻了奇/偶次 只有每个等价类翻的次数奇偶性相同才合法
//翻1-k和翻2-k+1可以起到翻(1,k+1)效果 类似地 可以翻(i,i+x*k)
void sol(){
	sci(n),sci(m);
	ll all=0;
	rep(i,0,n-1){
		sci(a[i]);
		all+=abs(a[i]);
	}
	int g=0;
	rep(i,1,m){
		sci(v);
		g=__gcd(g,v);
	}
	ll sum1=0,sum2=0;
	rep(i,0,g-1){
		int mn=2e9,cnt=0;
		for(int j=i;j<n;j+=g){
			mn=min(mn,abs(a[j]));
			cnt+=(a[j]<0);
		}
		if(cnt&1)sum1+=mn;
		else sum2+=mn;
	}
	printf("%lld\n",all-2ll*min(sum1,sum2));
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
