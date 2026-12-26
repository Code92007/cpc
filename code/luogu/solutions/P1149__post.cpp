#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e3+5;
int n,a[]={6,2,5,5,4,5,6,3,7,6};
int cnt[N],s,ans;
void dfs(int x,int num)
{
	if(x==1)
	{
		for(int i=0;i+s<N;++i)
		if(cnt[i]+cnt[i+s]+4==num)ans++;
		return;
	}
	else
	{
		for(int i=0;i<N;++i)
		{
			if(cnt[i]>num)continue;
			s=i;
			dfs(x+1,num-cnt[i]);
		}
	}
}
int main()
{
	for(int i=0;i<N;++i)
	{
		if(i<10)cnt[i]=a[i];
		else cnt[i]=cnt[i/10]+cnt[i%10];
	}
	scanf("%d",&n);
	dfs(0,n);
	printf("%d\n",ans);
	return 0;
}
