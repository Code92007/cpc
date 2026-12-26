#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
typedef long long ll;
const int INF=0x3f3f3f3f;
const int N=2e5+5;
int n,fa,rt,a[N];
ll dp[N][2],tmp[2];//dp[i][0/1] i的子树(含i)共选了 偶数/奇数 个
vector<int>E[N];
void add(int u,int v)
{
	E[u].push_back(v);
}
void dfs(int u)
{
	dp[u][0]=0;
	dp[u][1]=-INF;
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i];
		dfs(v);
		tmp[0]=dp[u][0],tmp[1]=dp[u][1];
		dp[u][0]=max(tmp[0]+dp[v][0],tmp[1]+dp[v][1]);
		dp[u][1]=max(tmp[0]+dp[v][1],tmp[1]+dp[v][0]);
	}
	dp[u][1]=max(dp[u][1],dp[u][0]+a[u]);
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%d%d",&fa,&a[i]);
		if(fa==-1)rt=i;
		else add(fa,i);
	}
	dfs(rt);
	printf("%lld\n",max(dp[rt][0],dp[rt][1]));
	return 0;
}
