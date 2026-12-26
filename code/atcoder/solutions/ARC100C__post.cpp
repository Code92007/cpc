#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
const int maxn=2e5+10;
int n,a[maxn],b;
ll ans;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&a[i]);
		a[i]-=i;
	}
	sort(a+1,a+n+1);
	b=a[(n+1)/2];
	for(int i=1;i<=n;++i)
	ans+=abs(a[i]-b);
	printf("%lld\n",ans);
	return 0;
}
