#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<cmath>
#include<set>
using namespace std;
typedef pair<int,int> P;
const int N=1e5+10,M=2e5+10;
vector<P>e[N];
bool vis[M],used[N];
int ans[M],in[N],out[N],cnt;
int op,n,m,u,v;
void dfs(int u)
{
	used[u]=1;
	while(!e[u].empty())
	{
        P x=e[u].back();e[u].pop_back();
		int v=x.first,id=x.second,fid=abs(id);
		if(vis[fid])continue;
		vis[fid]=1;
		dfs(v);
		ans[++cnt]=id;
	}
}
bool ok()
{
	if(m==0)return 1;//特判没边的情形
	int pos=1;
	if(op==2)
	{
		for(int i=1;i<=n;++i)
		if(in[i]!=out[i])return 0;
		else if(in[i])pos=i;
	}
	else
	{
		for(int i=1;i<=n;++i)
		if((in[i]+out[i])%2)return 0;
		else if(in[i]+out[i])pos=i;
	}
	dfs(pos);
	for(int i=1;i<=n;++i)
	if((in[i]||out[i])&&!used[i])return 0;
	return 1;
}
int main()
{
	scanf("%d",&op);
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d",&u,&v);
		e[u].push_back(P(v,i));
		if(op==1)e[v].push_back(P(u,-i));
		in[v]++;out[u]++;
	}
	if(!ok())puts("NO");
	else
	{
		puts("YES");
		for(int i=cnt;i>=1;--i)
		{
			if(op==2)ans[i]=abs(ans[i]);
			printf("%d%c",ans[i],i==1?'\n':' ');
		}
	}
	return 0;
}
