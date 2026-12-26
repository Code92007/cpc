#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
ll tree[maxn],sum[maxn];
int n,m,b;
int op,x,y;
ll ans;
void add(int x,int y)
{
	for(int i=x;i<=n;i+=i&-i)
	tree[i]+=y;
}
ll query(int x)
{
	ll sum=0;
	for(int i=x;i>0;i-=i&-i)
	sum+=tree[i];
	return sum;
}
int main()
{
	scanf("%d%d",&n,&m);
	b=sqrt(n*log(n));
	while(m--)
	{
		scanf("%d%d%d",&op,&x,&y);
		if(op==1)
		{
			if(x<=b)sum[x]+=y;
			else
			{
				for(int i=x;i<=n;i+=x)
				add(i,y);
			}
		}
		else if(op==2)
		{
			ans=0;
			ans+=query(y)-query(x-1);
			for(int i=1;i<=b;++i)
			ans+=sum[i]*((y/i)-(x-1)/i);
			printf("%lld\n",ans);
		}
	}
	return 0;
}
