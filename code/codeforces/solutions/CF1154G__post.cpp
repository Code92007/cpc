#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cmath>
using namespace std;
typedef long long ll;
const int maxn=1e7+10;
int n,v;
int pos[maxn];//每个值出现的位置
ll ans;
int ai,aj;
int main()
{
	scanf("%d",&n);
	ans=1e18;
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&v);
		if(pos[v]&&ans>v)
		ans=v,ai=pos[v],aj=i;
		pos[v]=i;
	}
	for(ll i=1;i<maxn;++i)
	{
		ll first=-1;
		for(ll j=i;j<maxn;j+=i)
		{
			if(pos[j])
			{
				if(first==-1)first=j;//第一个值ai
				else //第二个值aj
				{
				   if(ans>first*j/i)
		           ans=first*j/i,ai=pos[first],aj=pos[j];
				   break;//找到最小的两个 满足gcd(ai,aj)==i;
				}
			}
		}
	}
	if(ai>aj)swap(ai,aj);
	printf("%d %d\n",ai,aj);
	return 0;
}
