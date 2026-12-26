#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=205;
int t,n,m,a[N],b[N],v[N],dp[N][N][N];
int dfs(int l,int r,int lx){
	int &ans=dp[l][r][lx];
	if(~ans)return ans;
	int all=b[r]+lx;
	if(l==r){
		return ans=all*all;
	}
	ans=0;
	ans=max(ans,dfs(l,r-1,0)+all*all);
	for(int i=l;i<r;++i){
		if(v[i]==v[r]){
			ans=max(ans,dfs(i+1,r-1,0)+dfs(l,i,all));
		}
	}
	return ans;
}
int main(){
	scanf("%d",&t);
	for(int ca=1;ca<=t;++ca){
		memset(dp,-1,sizeof dp);
		scanf("%d",&n);
		m=0;
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			if(a[i]!=a[i-1])b[++m]=1,v[m]=a[i];
			else b[m]++;
		}
		printf("Case %d: %d\n",ca,dfs(1,m,0));
	}
	return 0;
}
