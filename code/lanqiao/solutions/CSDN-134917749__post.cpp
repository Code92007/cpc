#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,ll> P;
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
const int N=1e5+10;
const ll INF=8e18;
int t,n,k,p[N],v[N];
P a[N];
ll b[N];
bool ok(int T){
	rep(i,1,n){
		a[i]=P(p[i],1ll*v[i]*T+p[i]);
	}
	sort(a+1,a+n+1);
	fill(b,b+n+1,INF);
	rep(i,1,n){
		ll x=a[i].se;
		//printf("T:%d i:%d x:%lld\n",T,i,x);
		(*lower_bound(b,b+n+1,x))=x;
	}
	int p=lower_bound(b,b+n+1,INF)-b;
	//printf("T:%d p:%d\n",T,p);
	return p>=n-k;
}
void sol(){
	sci(n),sci(k);
	rep(i,1,n){
		sci(p[i]),sci(v[i]);
	}
	int l=1,r=2e9+1;
	while(l<=r){
		int mid=l+(r-l)/2;
		if(ok(mid))l=mid+1;
		else r=mid-1;
	}
	if(r<=2e9)pte(r);
  else puts("-1");
}
int main(){
	t=1;
	//sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
