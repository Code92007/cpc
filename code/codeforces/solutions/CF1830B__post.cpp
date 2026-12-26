#include<bits/stdc++.h>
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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=2e5+10;
int t,n;
void sol(){
	sci(n);
	vector<P>a(n);
	rep(i,0,n-1)sci(a[i].fi);
	rep(i,0,n-1)sci(a[i].se);
	sort(a.begin(),a.end());
	ll ans=0;
	vector<int>cnt(n+1,0);
	for(int s=1;s*s<=2*n;++s){
		cnt.assign(n+1,0);
		for(auto [x,y]:a){
			int b=s*x-y;
			if(1<=b && b<=n){
				ans+=cnt[b];
			}
			if(x==s){
				cnt[y]++;
			}
		}
	}
	ptlle(ans);
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
