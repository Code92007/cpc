#include<iostream>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
const int maxn=1e4+10;
int t,a,b,ans[maxn];
int S,L,d,num;
int gcd(int a,int b)
{
	return b?gcd(b,a%b):a;
}
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%d%d",&a,&b);
		S=9*b;L=2*b-a;
		if(L<0||5*L>S)
		{
			puts("0");
			continue;
	    }
	    d=gcd(S,L);
		S/=d,L/=d;
		num=L;
		for(int i=1;i<=L;++i)ans[i]=5;
		S-=5*L;
		for(int i=1;i<=L;++i)
		{
			int v=min(S,4);
			ans[i]+=v;
			S-=v;
		}
		while(S)
		{
			int v=min(S,4);
			ans[++num]=v;
			S-=v;
		}
		for(int i=num;i>=1;--i)
		printf("%d",ans[i]);
		puts("");
	}
	return 0;
}
