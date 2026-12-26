#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t;
ll n,m,dp[64][65][2][2];
ll dfs(int x,int trail,bool one,bool lim){
	if(x==-1){
		return one==1 && !lim;
	}
	if(~dp[x][trail][one][lim])return dp[x][trail][one][lim];
	ll &ans=dp[x][trail][one][lim];ans=0;
	int bit=n>>x&1,up=lim?(m>>x&1):1;
	for(int i=0;i<=up;++i){
		int w=bit+i;
		if(!w)ans+=dfs(x-1,0,one,lim && (i==up));
		else if(w==1)ans+=dfs(x-1,trail+1,one^1^i,lim && (i==up));
		else if(w==2)ans+=dfs(x-1,0,one^((trail-1)&1)^1,lim && (i==up));
	}
	//printf("dp[%d][%d][%1d][%1d]:%lld\n",x,trail,one,lim,dp[x][trail][one][lim]);
	return ans;
}
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%lld%lld",&n,&m);
		memset(dp,-1,sizeof dp);
		printf("%lld\n",dfs(63,0,0,1));
	}
	return 0;
}
