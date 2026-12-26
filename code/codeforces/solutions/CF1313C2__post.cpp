#include<bits/stdc++.h>
using namespace std;
const int N=5e5+10;
typedef pair<int,int> P;
typedef long long ll;
#define fi first
#define se second
#define sci(x) scanf("%d",&(x))
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
int n,c,pos;
ll a[N],l[N],r[N],res[N],now,ans;
P stk[N];//(v,num)
bool upd(ll &x,ll y){
	if(x<y){
		x=y;
		return 1;
	}
	return 0;
}
int main(){
	sci(n);
	rep(i,1,n){
		scanf("%lld",&a[i]);
	}
	now=c=0;
	rep(i,1,n){
		int add=1;
		while(c && stk[c].fi>a[i]){
			add+=stk[c].se;
			now-=1ll*stk[c].se*stk[c].fi;
			c--;
		}
		now+=1ll*a[i]*add;
		stk[++c]=P(a[i],add);
		l[i]=now;
	}
	now=c=0;
	per(i,n,1){
		int add=1;
		while(c && stk[c].fi>a[i]){
			add+=stk[c].se;
			now-=1ll*stk[c].se*stk[c].fi;
			c--;
		}
		now+=1ll*a[i]*add;
		stk[++c]=P(a[i],add);
		r[i]=now;
	}
	rep(i,1,n){
		if(upd(ans,l[i]+r[i]-a[i])){
			pos=i;
		}
	}
	now=a[pos];
	rep(i,pos,n){
		now=min(now,a[i]);
		res[i]=now;
	}
	now=a[pos];
	per(i,pos,1){
		now=min(now,a[i]);
		res[i]=now;
	}
	rep(i,1,n){
		printf("%lld%c",res[i]," \n"[i==n]);
	}
	return 0;
}
