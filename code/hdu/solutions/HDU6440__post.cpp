#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
using namespace std;
int T;
int p;
//重写加法和乘法 使得m^p+n^p==(m+n)^p
//0到p-1
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d",&p);
		for(int i=0;i<p;++i)
		{
			for(int j=0;j<p;++j)
			{
				printf("%lld%c",(i+j)%p,j==p-1?'\n':' ');
			}
		}
		for(int i=0;i<p;++i)
		{
			for(int j=0;j<p;++j)
			{
				printf("%lld%c",(i*j)%p,j==p-1?'\n':' ');
			}
		}
	}
	return 0;
}
