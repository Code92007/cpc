#include<bits/stdc++.h>
using namespace std;
const int N=3e3+10,mod=998244353;
int n,m,dp[N][N];
char s[N],t[N];
bool ok(char x,char y){
	return y=='?'||(x==y);
}
void add(int &x,int y){
	x+=y;
	if(x>=mod)x-=mod;
}
int main(){
	scanf("%s%s",s,t);
	n=strlen(s),m=strlen(t);
	for(int i=m;i<n;++i)t[i]='?';//后面的位置通配
	for(int i=0;i<n;++i){
		dp[i][i]=ok(s[0],t[i])?2:0;
	}
	for(int len=2;len<=n;++len){
		for(int l=0;l+len-1<n;++l){
			int r=l+len-1;
			if(ok(s[len-1],t[l]))add(dp[l][r],dp[l+1][r]);
			if(ok(s[len-1],t[r]))add(dp[l][r],dp[l][r-1]);
		}
	}
	int ans=0;
	for(int i=m-1;i<n;++i){
		add(ans,dp[0][i]);
	}
	printf("%d\n",ans);
	return 0;
}
