#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
#include<algorithm>
using namespace std;
typedef unsigned long long ull;
ull n,m;
ull func(ull n)
{
	ull ans=0,r;
	for(ull l=1;l<=n;l=r+1)//枚举区间段 妙啊
	{
		r=n/(n/l);
		ans+=(l+r)*(r-l+1)/2*(n/l);//[l,r]内均出现n/l次
	}
	return ans;
}
int main()
{
   while(~scanf("%llu%llu",&n,&m))
   printf("%llu\n",func(m)-func(n-1));
   return 0;
}
