#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
const int N=1e3+5;
int n,pre[N];
vector<int>ans;
void dfs(int l,int r,int mirror)//是否为镜像
{
	if(l>r)return;
	int R=l+1;//向右找右子左界
	int L=r;//向左找左子右界
	if(!mirror)
	{
		while(R<=r&&pre[R]<pre[l])R++;
		while(L>l&&pre[L]>=pre[l])L--;
	}
	else
	{
		while(R<=r&&pre[R]>=pre[l])R++;
		while(L>l&&pre[L]<pre[l])L--;
	}
	if(L+1!=R)return;
	dfs(l+1,L,mirror);
	dfs(R,r,mirror);
	ans.push_back(pre[l]);
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	scanf("%d",&pre[i]);
	dfs(1,n,0);//非镜像
	if(ans.size()!=n)
	{
		ans.clear();
		dfs(1,n,1);
	}
	if(ans.size()!=n)puts("NO");
	else
	{
		puts("YES");
		for(int i=0;i<n;++i)
		printf("%d%c",ans[i]," \n"[i==n-1]);
	}
	return 0;
}
