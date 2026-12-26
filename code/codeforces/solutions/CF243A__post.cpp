#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
const int maxm=1<<20;
int n,a[maxn],ans;
//注意到ans不会超过maxm
bool vis[maxm];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	scanf("%d",&a[i]);
	for(int i=1;i<=n;++i)
	{
		int fir=a[i],sec=0;
		vis[fir]=1;
		for(int j=i+1;j<=n;++j)
		{
			fir|=a[j];sec|=a[j];
			//printf("fir:%d\n",fir);
			vis[fir]=1;
			if(fir==sec)break;
		}
	}
	for(int i=0;i<maxm;++i)
	if(vis[i])ans++;
	printf("%d\n",ans);
	return 0;
}
