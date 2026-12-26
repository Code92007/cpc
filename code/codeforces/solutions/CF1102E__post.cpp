#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=2e5+5;
const int mod=998244353;
int n,a[maxn],b[maxn],num,mx[maxn];
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)scanf("%d",&a[i]),b[i]=a[i];
	sort(b,b+n);
	for(int i=0;i<n;++i)a[i]=lower_bound(b,b+n,a[i])-b;//用rank来离散化
	for(int i=0;i<n;++i)mx[a[i]]=i;//a[i]出现的最大位置
	int nowr=0;
	ll ans=1;
	for(int i=0;i<n;++i)
	{
	 if(i>nowr)num++;//没到 新开一个区间 注意b1==0恒成立 被b1吞并的都得为0
	 nowr=max(nowr,mx[a[i]]);//开的多个区间 都能吞并nowr以左的数
	}
	for(int i=0;i<num;++i)
	{
		ans*=2;
		if(ans>=mod)ans%=mod;
	}
	printf("%I64d\n",ans);
	return 0;
}
