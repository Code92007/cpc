#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define SZ(a) (int)(a.size())
#define fi first
#define se second
typedef pair<int,int> P;
const int N=5e3+10;
int t,n,a[N];
P stk[N];
int main(){
	cin>>t;
	while(t--){
		cin>>n;
		rep(i,1,n)cin>>a[i];
		ll ans=0;
		rep(i,1,n){
			int c=0,mx=a[i],sum=0;
			rep(j,i,n){
				int cur=0;
				while(c && stk[c].fi>a[j]){
					mx=max(mx,stk[c].fi);
					cur+=stk[c].se+1;
					sum-=stk[c--].se;
				}
				sum+=cur;
				mx=max(mx,a[j]);
				stk[++c]=P(mx,cur);
				ans+=sum;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
