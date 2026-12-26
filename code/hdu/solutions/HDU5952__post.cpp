#include<bits/stdc++.h>
using namespace std;
const int maxn=105;
const int maxm=1e3+5;
typedef pair<int,int> P;
int t,n,m,s;
int u,v;
int mp[maxn][maxn];
int step[15],ans;
vector<int>E[maxn];
bool flag;
void dfs(int now,int u)
{
	step[now]=u;
	if(now==s)
	{
		ans++;
		return;
	}
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i];
		flag=1;
		for(int j=1;j<=now&&flag;++j)
		if(!mp[step[j]][v])flag=0;
		if(!flag)continue;
		dfs(now+1,v);
	}
}
void work()
{
	ans=0;
	memset(mp,0,sizeof mp);
	for(int i=1;i<=n;++i)
	E[i].clear();
	scanf("%d%d%d",&n,&m,&s);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d",&u,&v);
		if(u>v)swap(u,v);
		mp[u][v]=1;
		E[u].push_back(v);
	}
	for(int i=1;i<=n;++i)
	dfs(1,i);
	printf("%d\n",ans);
}
int main()
{
	scanf("%d",&t);
	while(t--)work();
	return 0;
}
