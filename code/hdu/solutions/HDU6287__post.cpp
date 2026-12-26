#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
const int maxn=1e5+10;
typedef long long ll;
int T;
int n,m,a[maxn];
int prime[maxn],cnt,len[maxn];
bool ok[maxn];
vector<ll>ans[maxn],res[maxn];
void init()
{
	memset(len,-1,sizeof(len));
	for(ll i=2;i<maxn;++i)
	{
		if(!ok[maxn])prime[cnt++]=i;
		for(int j=0;i*prime[j]<maxn;++j)
		{
			ll k=i*prime[j];
			ok[i*prime[j]]=1;
			if(i%prime[j]==0)break;
		}
	}
	for(int i=2;i<maxn;++i)
	{
		int tmp=i,tmp2=i;
		for(int j=0;j<cnt;++j)
		{
			if(prime[j]*prime[j]>tmp)break;
			while(tmp%prime[j]==0)
			{
				res[tmp2].push_back(prime[j]);
				tmp/=prime[j];
			}
		}
		if(tmp>1)res[tmp2].push_back(tmp);
	}
}
void init2()
{
	for(int i=0;i<cnt;++i)
	{
		ans[prime[i]].clear();
	}
}
int main()
{
	init();
	scanf("%d",&T);
	while(T--)
	{
		 init2();
		 scanf("%d%d",&n,&m);
		 for(int i=1;i<=n;++i)
		 {
		  scanf("%d",&a[i]);
		  int tmp=(len[a[i]]==-1?len[a[i]]=res[a[i]].size():len[a[i]]);
		  for(int j=0;j<tmp;++j)ans[res[a[i]][j]].push_back(i);
	     }
		 while(m--)
		 {
		 	int l,r,d;
			scanf("%d%d%d",&l,&r,&d);
			int sz=(len[d]==-1?len[d]=res[d].size():len[d]);
			//for(int j=0;j<sz;++j)
			//printf("%d: ",res[d][j]);
			int now=0;bool flag=1;
			for(int j=0;j<sz;++j)
			{
				now++;//一定要加
				if(j==sz-1||res[d][j]!=res[d][j+1])//和下一个不等 要清零
				{
					int num=upper_bound(ans[res[d][j]].begin(),ans[res[d][j]].end(),r)-lower_bound(ans[res[d][j]].begin(),ans[res[d][j]].end(),l);
					//printf("%d:%d %d\n",res[d][j],num,now);
					if(num<now)
					{
						flag=0;
						break;
					}
					now=0;
				}
			}
			if(!flag)puts("No");
			else puts("Yes");
		 }
	}
	return 0;
}
