#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1e4+10;
int n,x[maxn],y[maxn];
int ans,mid;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	scanf("%d%d",&x[i],&y[i]);
	sort(x+1,x+n+1);
	for(int i=1;i<=n;++i)
	x[i]=x[i]-i+1;
	sort(x+1,x+n+1);
	sort(y+1,y+n+1);
	mid=(n+1)/2;
	for(int i=1;i<mid;++i)
	ans+=x[mid]-x[i],ans+=y[mid]-y[i];
	for(int i=mid+1;i<=n;++i)
	ans+=x[i]-x[mid],ans+=y[i]-y[mid];
	printf("%d\n",ans);
	return 0;
}
