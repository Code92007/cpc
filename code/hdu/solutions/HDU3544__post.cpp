#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
int t,n,x,y;
ll a,b;
int main()
{
	scanf("%d",&t);
	for(int k=1;k<=t;++k)
	{
		scanf("%d",&n);
		a=b=0;
		for(int i=0;i<n;++i)
		{
			scanf("%d%d",&x,&y);
			while(x>1&&y>1)x/=2,y/=2;
			if(y==1)a+=(x-1);
			if(x==1)b+=(y-1);
		}
		printf("Case %d: ",k);
		puts(a>b?"Alice":"Bob");
	}
	return 0;
}
