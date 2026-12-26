#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,ans,now,cnt[N];
char s[N];
bool ok(int x)
{
	for(int i=0;i<x;i++)
	{
		now=0;
		for(int j=i;j<n;j+=x)
		now^=(s[j]=='1');
		if(now)return 0;
	}
	return 1;
}
int main()
{
	scanf("%d",&n);
	scanf("%s",s);
	for(int i=0;i<n;++i)
	cnt[__gcd(i,n)]++;
	for(int i=1;i<=n;++i)
	if(cnt[i])ans+=cnt[i]*ok(i);
	printf("%d\n",ans);
    return 0;
}
