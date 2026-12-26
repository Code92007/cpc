#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=510;
int n;
ll dis[maxn][maxn],ans[maxn];
bool ok[maxn];//是否已经在点集中
int del[maxn];
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	{
		for(int j=0;j<n;++j)
		scanf("%I64d",&dis[i][j]);
	}
	for(int i=0;i<n;++i)
	scanf("%d",&del[i]);
	//假设点都在 加点是加所有边的过程 逆向加点
	//枚举u为中间点,模拟floyd中最短路编号不超过k的过程
	for(int k=n-1;k>=0;--k)
	{
		int u=del[k];
		ok[--u]=1;
		for(int i=0;i<n;++i)
		{
			for(int j=0;j<n;++j)
			{
				if(i==j)continue;
				if(dis[i][u]+dis[u][j]<dis[i][j])dis[i][j]=dis[i][u]+dis[u][j];//i->j的路径只会出现这一次
				//i和j都在当前图中,i->j的最短路应该被统计
				//如果是当前图的路径就加上 否则就为以后做铺垫
				if(ok[i]&&ok[j])ans[k]+=dis[i][j];
			}
		}
	}
	for(int i=0;i<n;++i)
	printf("%I64d%c",ans[i],i==n-1?'\n':' ');
	return 0;
}
