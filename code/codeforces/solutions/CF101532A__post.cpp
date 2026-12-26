#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
int t,n;
int pos[21][maxn];
ll ans;
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		memset(pos,0,sizeof(pos));
		ans=0;
		scanf("%d",&n);
		for(int i=0;i<n;++i)
		{
			int x,cnt=0;
			scanf("%d",&x);
			while(x)
			{
				if(x&1)pos[cnt][i]=1;
				cnt++,x>>=1;
			}
		}
		for(int i=0;i<20;++i)
		{
			ll now=0;
			for(int j=0;j<=n;++j)//多一个,清最后的
			{
				if(pos[i][j]==1)now++;
				else
				{
					ans+=now*(now+1)/2*(1ll<<i);
					now=0;
				}
			}
		}
		printf("%lld\n",ans);
	}
	return 0;
}
