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
const int N=22,S=(1<<22)+5;
int n;
ll c,a[N],b[N],dp[S];
void upd(ll &x,ll y){
	x=min(x,y);
}
bool has(int i,int j){
	return i>>j&1;
}
int main(){
	sci(n),scll(c);
	rep(i,0,n-1){
		scll(a[i]);
	}
	rep(i,0,n-1){
		scll(b[i]);
	}
	memset(dp,0x3f,sizeof dp);
	int up=(1<<n)-1;
	dp[0]=0;
	rep(i,0,up-1){
		int bit=0;
		rep(j,0,n-1){
			if(i>>j&1)bit++;
		}
		rep(j,0,n-1){
			if(!has(i,j)){
				ll v=dp[i]+c;
				int nex=i,x=0;
				while(j+x<n && !has(i,j+x)){
					v+=abs(b[j+x]-a[bit+x]);
					nex|=(1<<(j+x));
					upd(dp[nex],v);
					x++;
				}
			}
		}
	}
	ptlle(dp[up]-c);
	return 0;
}
