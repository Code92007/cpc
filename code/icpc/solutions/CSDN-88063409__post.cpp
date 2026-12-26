#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
const int maxn=2e7+10;
ll ok[maxn],cnt;
int t,n;
bool vis[maxn];
ll ans;
void init()
{
	ok[cnt++]=1;
	for(ll i=2;i<maxn;++i)//O(2e7*log(log(2e7)))
	{
		if(!vis[i])ok[cnt++]=i;
		ll now=i*i;
		for(ll j=now;j<maxn;j+=now)
		vis[j]=1;
	}
}
int main()
{
	init();
	scanf("%d",&t);
	//for(int i=0;i<20;++i)printf("%d ",ok[i]);puts("");
	while(t--)
	{
		ans=0;
		scanf("%d",&n);
		int l=0,r=cnt;
		while(l<=r)
		{
			int mid=(l+r)>>1;
			if(ok[mid]*ok[mid]>n)r=mid-1;//O(T*sqrt(n))
			else l=mid+1;
		}
		for(int i=0;i<=r;++i)
		{
			ans++;//[i,i]
			int L=0,R=cnt;
			while(L<=R)
			{
				int mid=(L+R)>>1;
				if(ok[i]*ok[mid]>n)R=mid-1;
				else L=mid+1;
			}
			//printf("[0,%d]:%d\n",r,2*R);
			ans+=2*(R-i);//i与[i+1,R]两次
		}
		printf("%lld\n",ans);
	}
   	return 0;
}
