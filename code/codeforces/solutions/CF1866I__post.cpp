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
#define all(a) a.begin(),a.end()
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=2e5+10,INF=0x3f3f3f3f;
int n,m,k,x,y,r[N],c[N];
bool sol(){
	sci(n),sci(m),sci(k);
	rep(i,1,k){
		sci(x),sci(y);
		r[x]=max(r[x],y);
		c[y]=max(c[y],x);
	}
	for(x=n,y=m;x>=1 && y>=1;){
		if(y<=r[x] && x<=c[y])x--,y--;
		else if(y<=r[x])x--;
		else if(x<=c[y])y--;
		else{
			if(x==1 && y==1)return 0;
			x--,y--;
		}
		//printf("x:%d y:%d\n",x,y);
	}
	return 1;
}
int main(){
	puts(sol()?"Chaneka":"Bhinneka");
	return 0;
}
