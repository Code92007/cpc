#include<bits/stdc++.h>
using namespace std;
const int N=305;
char s[N];
int n,k,dp[N][N];
int dfs(int l,int r){
	if(l>r)return 0;
	int &ans=dp[l][r];
	if(~ans)return ans;
	if(l==r)return ans=1;
	ans=min(r-l+1,1+dfs(l+1,r));
	if(s[l]=='o'){
		for(int i=l+1;i<=r;++i){
			if(s[i]=='f' && dfs(l+1,i-1)==0){
				ans=min(ans,dfs(i+1,r)-k);
			}
		}
		ans=max(ans,0);
	}
	return ans;
}
int main(){
	memset(dp,-1,sizeof dp);
	scanf("%s",s+1);
	n=strlen(s+1);
	scanf("%d",&k);
	printf("%d\n",dfs(1,n));
	return 0;
}
