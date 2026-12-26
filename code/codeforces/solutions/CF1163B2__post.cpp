#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;++i)
#define sci(n) scanf("%d",&(n));
using namespace std;
const int N=1e5+10;
int n,cnt[N],num[N],v;

int mx,ans;
bool ok;
int main()
{
	sci(n);
	rep(i,1,n)
	{
		sci(v);
		cnt[num[v]]--;
		num[v]++;
		cnt[num[v]]++;
		mx=max(mx,num[v]);
		ok=0;
		if(cnt[1]==i)ok=1;
		if(mx==i)ok=1;
		if(cnt[1]==1&&cnt[mx]*mx==i-1)ok=1;
		if(cnt[mx]==1&&cnt[mx-1]*(mx-1)==i-mx)ok=1;
		if(ok)ans=i;
	}
	printf("%d\n",ans);
	return 0;
}
