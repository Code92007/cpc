#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,v;
vector<int>now;
ll gao(int dep,vector<int>q)
{
	if(dep<0)return 0;
	int cnt[2]={0};
	for(int i=0;i<q.size();++i)
	cnt[q[i]>>dep&1]++;
	if(!cnt[0]||!cnt[1])return gao(dep-1,q);
	else
	{
		vector<int>nex[2];
		for(int i=0;i<q.size();++i)
		nex[q[i]>>dep&1].push_back(q[i]);
		return (1<<dep)|min(gao(dep-1,nex[0]),gao(dep-1,nex[1]));
	}
}
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	{
		scanf("%d",&v);
		now.push_back(v);
	}
	printf("%lld\n",gao(30,now));
	return 0;
}
