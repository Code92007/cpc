#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<queue>
#include<vector>
using namespace std;
const int maxn=1e5+10;
typedef long long ll;
struct node
{
	int v,w;
	node(){
	}
	node(int vv,int ww):v(vv),w(ww){
	}
};
bool cmp(node a,node b)
{
	return a.w>b.w;
}
vector<node>E[maxn];
priority_queue<int>q;
int T,N,Q;
int u,v,w,x;
ll ans;
//先搜大的边 询问更大的才能在这个点留下 否则搜不到这个点
void dfs(int u,int fa,int maxw)//假设1有虚父亲之间有-1的边 不然无法处理留在1节点的边权询问
{
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i].v,w=E[u][i].w;
		if(v==fa)continue;
		dfs(v,u,max(w,maxw));
	}
	while(!q.empty()&&q.top()>maxw)//说明最大的会留在这里,或是叶子,或是砍掉上一个最大之后的叶子
	{
		//printf("maxw:%d left:%d node:%d\n",maxw,q.size(),u);
		ans+=u;
		q.pop();
	}
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d%d",&N,&Q);
		for(int i=1;i<=N;++i)
		E[i].clear();
		while(!q.empty())q.pop();
		for(int i=1;i<N;++i)
		{
			scanf("%d%d%d",&u,&v,&w);
			//边是双向的 但可以在dfs时转化为有根树
			E[u].push_back(node(v,w));
			E[v].push_back(node(u,w));
		}
		for(int i=1;i<=N;++i)//先搜权值大的
		sort(E[i].begin(),E[i].end(),cmp);
		for(int i=1;i<=Q;++i)
		{
			scanf("%d",&x);
			q.push(x);
		}
		ans=0;
		dfs(1,-1,-1);//dfs(当前节点,当前最大边权值)
		printf("%lld\n",ans);
	}
	return 0;
}
