​
#include <bits/stdc++.h>
using namespace std;
const int N=5e5+10;
int cost;
vector<int>dfn;
struct node
{
	int l,r;
}e[N];
int dfs(int i)
{
	int &l=e[i].l,&r=e[i].r,a=i,b=i;
	if(l)a=dfs(l);
	if(r)b=dfs(r);
	if(a>b)swap(l,r),cost++;
	return min(a,b);
}
void tra(int i)
{
	int &l=e[i].l,&r=e[i].r;
	if(l)tra(l);
	dfn.push_back(i);
	if(r)tra(r);
}
int main()
{
	int n,rt,l,r;
	scanf("%d%d",&n,&rt);
	for(int i=1;i<=n;++i)
	{
		scanf("%d%d",&l,&r);
		e[i].l=l;e[i].r=r;
	}
	dfs(rt);tra(rt);
	printf("%d\n",cost);
	for(int v:dfn)
	printf("%d ",v);
	return 0;
}

​
