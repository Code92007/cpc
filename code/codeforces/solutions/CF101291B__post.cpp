#include <iostream>
#include <algorithm>
#include <string>
#include <cstring>
#include <cstdio>
#include <set>
typedef long long ll;
using namespace std;
int n,m,tmp;
ll a[15],b[15];
set<ll>ans;
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;++i)scanf("%lld",&a[i]);
	for(int i=0;i<m;++i)scanf("%lld",&b[i]);
	tmp=1;
	for(int i=1;i<=m;++i)
	tmp*=3;//m这么小懒得ksm了
	for(int i=0;i<tmp;++i)
	{
		int t=i,cnt=0;
		ll sum1=0,sum2=0;
		while(t)
		{
			if(t%3==1)sum1+=b[cnt];
			else if(t%3==2)sum2+=b[cnt];
			cnt++,t/=3;
		}
		if(sum1==sum2)
		for(int j=0;j<n;++j)
		ans.insert(a[j]+sum1+sum2);
	}
	for(set<ll>::iterator it=ans.begin();it!=ans.end();++it)
	printf("%lld\n",*it);
	return 0;
}
