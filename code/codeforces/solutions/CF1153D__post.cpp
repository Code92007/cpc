#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10;
const int INF=0x3f3f3f3f;
//dp[i]:最好情况下 i能取到i的这棵子树的从大到小第x值
int n,num,op[N],dp[N],fa;
vector<int>E[N];
void dfs(int u,int fa)
{
	if(!E[u].size())//叶
	{
		dp[u]=1;
		num++;
		return;
	}
	if(op[u]==1)dp[u]=INF;//mx
	for(int v:E[u])
	{
		dfs(v,u);
		if(op[u]==1)dp[u]=min(dp[u],dp[v]);//mx
		else dp[u]+=dp[v];//mn
	}
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	scanf("%d",&op[i]);
	for(int i=2;i<=n;++i)
	{
		scanf("%d",&fa);
		E[fa].push_back(i);
	}
	dfs(1,-1);
	printf("%d\n",num+1-dp[1]);
	return 0;
}
