#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int M=20;
const int N=4e5+10;
const ll INF=0x3f3f3f3f3f3f3f3fll;
int n,v,mx;
ll cost[M][M],dp[1<<20];
//cost[i][j]:i全在j前的代价
vector<int>pos[M],in,out;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&v);
		v--;
		pos[v].push_back(i);
	}
	for(int i=0;i<20;++i)
	{
		for(int j=0;j<20;++j)
		{
			if(i==j)continue;
			if(pos[i].size()==0||pos[j].size()==0)continue;
			int l=0,r=0;
			while(l<pos[i].size())
			{
				while(r<pos[j].size()&&pos[i][l]>pos[j][r])r++;
				cost[i][j]+=r;
				l++;
			}
		}
	}
	mx=(1<<20);
	memset(dp,INF,sizeof dp);
	dp[0]=0;
	for(int i=0;i<mx;++i)
	{
		in.clear();out.clear();
		for(int j=0;j<20;++j)
		if(i>>j&1)in.push_back(j);
		else out.push_back(j);
		for(int j:out)
		{
			ll sum=0;
			for(int k:in)
			sum+=cost[k][j];
			dp[i|(1<<j)]=min(dp[i|(1<<j)],dp[i]+sum);
		}
	}
	printf("%I64d\n",dp[mx-1]);
	return 0;
}
