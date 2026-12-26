#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<vector>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=1e4+10;
typedef pair<int,int> P;
int N,I,H,R;
int l,r;
int d[maxn];
map<P,bool>vis;
int main()
{
	scanf("%d%d%d%d",&N,&I,&H,&R);
	//区间修改 最后每个单点的查询 必用差分
	for(int i=1;i<=R;++i)
	{
		scanf("%d%d",&l,&r);
		if(l>r)swap(l,r);
		if(vis[P(l,r)])continue;//每个[l,r]只会减1
		vis[P(l,r)]=1;//对[l+1,r-1]减1 且区间不会相交,只会包含
		d[l+1]--;d[r]++;
	}
	for(int i=1;i<=N;++i)
	d[i]+=d[i-1];//前缀和数组
	for(int i=1;i<=N;++i)
	printf("%d\n",H+d[i]);
	return 0;
}
