#include<bits/stdc++.h>
using namespace std;
const int N=105;
typedef pair<int,int> P;
#define fi first
#define se second
int dp[N][N][26];
char s[3];
int n,m,u,v,w;
vector<P>e[N];
int dfs(int x,int y,int c)
{
	if(~dp[x][y][c])return dp[x][y][c];
	int f=0;
	for(int i=0;i<e[x].size();++i)
	{
		int v=e[x][i].fi,w=e[x][i].se;
		if(w<c)continue;
		if(!dfs(y,v,w))f=1;
	}
	return dp[x][y][c]=f;
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d%s",&u,&v,s);
		w=s[0]-'a';
		e[u].push_back(P(v,w));
	}
	memset(dp,-1,sizeof dp);
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=n;++j)
		{
			printf("%c",dfs(i,j,0)==1?'A':'B');
		}
		puts("");
	}
	return 0;
}
