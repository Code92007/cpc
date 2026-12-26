#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
int n,k,v,a[5],four,two,one,mn;
bool ok()
{
	a[2]+=a[3];a[1]+=a[3];//3=2+1 不考虑3
	mn=min(a[4],four);four-=mn;a[4]-=mn;//优先放满4
	a[2]+=2*a[4];//把4人拆成2+2
	two+=four;one+=four;//把4座拆成2+1
	mn=min(a[2],two);two-=mn;a[2]-=mn;
	a[1]+=2*a[2];//把2人拆成1+1
	one+=two;//把2座拆成1
	return one>=a[1];
}
int main()
{
	scanf("%d%d",&n,&k);
	four=n;two=2*n;
	for(int i=1;i<=k;++i)
	{
		scanf("%d",&v);
		a[4]+=v/4;
		if(v%4)a[v%4]++;
	}
	puts(ok()?"YES":"NO");
	return 0;
}
