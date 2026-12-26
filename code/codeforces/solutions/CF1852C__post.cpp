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
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=2e5+10;
int T,n,k,a[N];
priority_queue<int,vector<int>,greater<int> >q;
int main(){
	sci(T);
	while(T--){
		while(!q.empty())q.pop();
		sci(n),sci(k);
		ll ans=0;
		rep(i,1,n){
			sci(a[i]);
			a[i]%=k;
			if(a[i]>=a[i-1]){
				q.push(a[i]-a[i-1]);
				ans+=q.top();
				q.pop();
			}
			else{
				q.push(k+a[i]-a[i-1]);
			}
		}
		ptlle(ans);
	}
	return 0;
}
