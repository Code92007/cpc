#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
int n,k,v;
int num[maxn];//[i,j](sum[j]-sum[i-1])%k==0
ll sum[maxn],ans;
int main()
{
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&v);
		sum[i]=(sum[i-1]+v)%k;
	}
	for(int i=0;i<=n;++i)
	{
		ans+=num[sum[i]];
		num[sum[i]]++;
	}
	printf("%lld\n",ans);
	return 0;
}
