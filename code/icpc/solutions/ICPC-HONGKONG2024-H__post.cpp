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
const int N=1e5+10,M=3,K=7e3+10;//3^6
int t,n,a[N],dp[K],lim[10],pw[10],step[10],cnt[10],now[K];
vector<int>pos[10],ask[N];
void dfs(int x,int mn,int chs){
	//printf("x:%d mn:%d chs:%d\n",x,mn,chs);
	if(x==7){
		lim[7]=step[5]+step[6];
		lim[8]=step[6];
		int nhs=chs;
		rep(y,7,8){
			if(SZ(pos[y])<lim[y])return;
			if(lim[y]){
				int sz=SZ(pos[y]);
				mn=min(mn,pos[y][sz-lim[y]]-1);
				int cur=(nhs%pw[y+1])/pw[y];
				int nex=((cur-lim[y])%3+3)%3;
				nhs-=cur*pw[y];
				nhs+=nex*pw[y];
			}
		}
		//printf("mn:%d nhs:%d\n",mn,nhs);
		ask[mn].pb(nhs);
		return;
	}
	rep(i,0,2){
		step[x]=i;
		lim[x]=step[x];
		if(x>1)lim[x]+=step[x-1];
		if(x>2)lim[x]+=step[x-2];
		//printf("x:%d i:%d lim:%d\n",x,i,lim[x]);
		if(SZ(pos[x])<lim[x])break;
		//printf("x2:%d i:%d lim:%d sz:%d\n",x,i,lim[x],SZ(pos[x]));
		int nhs=chs;
		if(lim[x]){
			int sz=SZ(pos[x]);
			mn=min(mn,pos[x][sz-lim[x]]-1);
			int cur=(nhs%pw[x+1])/pw[x];
			int nex=((cur-lim[x])%3+3)%3;
			//printf("x:%d i:%d cur:%d nex:%d lim:%d\n",x,i,cur,nex,lim[x]);
			nhs-=cur*pw[x];
			nhs+=nex*pw[x];
		}
		dfs(x+1,mn,nhs);
	}
}
void sol(){
	sci(n);
	memset(dp,0,sizeof dp);
	memset(cnt,0,sizeof cnt);
	memset(now,0,sizeof now);
	int hs=0;
	rep(i,1,n){
		sci(a[i]);
		cnt[a[i]]++;
		cnt[a[i]]%=3;
		if(!cnt[a[i]])hs-=2*pw[a[i]];
		else hs+=pw[a[i]];
		//printf("i:%d hs:%d\n",i,hs);
		pos[a[i]].pb(i);
		dfs(1,i-1,hs);
	}
	memset(now,0,sizeof now);
	memset(cnt,0,sizeof cnt);
	hs=0;
	now[0]=1;
	ll ans=0;
	rep(i,0,n){
		if(i){
			cnt[a[i]]++;
			cnt[a[i]]%=3;
			if(!cnt[a[i]])hs-=2*pw[a[i]];
			else hs+=pw[a[i]];
			now[hs]++;
		}
		for(auto &x:ask[i]){
			ans+=now[x];
		}
		ask[i].clear();
	}
	printf("%lld\n",ans);
	rep(i,1,8){
		pos[i].clear();
	}
}
int main(){
	pw[1]=1;
	rep(i,2,9)pw[i]=pw[i-1]*3;
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
