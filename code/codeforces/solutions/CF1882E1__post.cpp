#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=2510;
int n,m,a[N],b[N],pos[N];
vector<int>swp(int *c,int k){
	vector<int>ans;
	rep(i,1,k)pos[c[i]]=i;
	rep(i,1,k){
		if(pos[i]==i)continue;
		int x=i,y=pos[i],v=c[i];
		ans.pb(x);
		ans.pb(y-x);
		ans.pb(k-y+1);
		pos[v]=y;
		c[y]=v;
	}
	return ans;
}
void sol(){
	vector<int>l=swp(a,n),r=swp(b,m);
	int u=n%2,v=m%2,w=(SZ(r)-SZ(l))%2;
	if(w){
		if(!u && !v)return (void)puts("-1");
		if(u)rep(i,1,n)l.pb(1);
		else if(v)rep(i,1,m)r.pb(1);
	}
	while(SZ(l)<SZ(r))l.pb(1),l.pb(n);
	while(SZ(r)<SZ(l))r.pb(1),r.pb(m);
	int k=SZ(l);
	pte(k);
	rep(i,0,k-1){
		printf("%d %d\n",l[i],r[i]);
	}
}
int main(){
	sci(n),sci(m);
	rep(i,1,n)sci(a[i]);
	rep(i,1,m)sci(b[i]);
	sol();
	return 0;
}
