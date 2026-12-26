#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
int n,v,pos[N],len,rt;
stack<int>q;
vector<int>son[N];
int main()
{
	while(~scanf("%d",&n))
	{
		while(!q.empty())q.pop();
		for(int i=1;i<=n;++i)
		{
			son[i].clear();
			scanf("%d",&v);
			pos[v]=i;
		}
		scanf("%d",&rt);
		q.push(rt);
		for(int i=2;i<=n;++i)
		{
			scanf("%d",&v);
			while(q.top()!=rt&&pos[v]<=pos[q.top()]+1)q.pop();
			son[q.top()].push_back(v);
			q.push(v);
		}
		for(int i=1;i<=n;++i)
		{
			printf("%d:",i);
			len=son[i].size();
			for(int j=0;j<len;++j)
			printf(" %d",son[i][j]);
			puts("");
		}
	}
	return 0;
}
