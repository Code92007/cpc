#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
#include<vector>
const int maxn=1e6+10;
typedef long long ll;
using namespace std;
int n;
ll prime[maxn],cnt,ans;
bool ok[maxn];
vector<ll>pos[maxn];//放的是各素因数出现的位置
void init()
{
	for(ll i=2;i<=maxn;++i)
	{
		if(!ok[i])
		{
		  prime[cnt++]=i;
		  pos[i].push_back(0);//统一操作
	    }
		for(ll j=0;j<cnt;++j)
		{
			if(prime[j]*i>maxn)break;
			ok[prime[j]*i]=1;
			if(i%prime[j]==0)break;
		}
	}
}
void cal(int a,ll x)
{
	for(int i=0;i<cnt;++i)
	{
		if(prime[i]*prime[i]>x)break;//1000以内的质数的复杂度 168
		if(x%prime[i]==0)
		{
		 pos[prime[i]].push_back(a);
		 while(x%prime[i]==0)x/=prime[i];
	    }
	}
	if(x>1)pos[x].push_back(a);//用平方写 有效降复杂度
}
int main()
{
	init();
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		ll x;
		scanf("%lld",&x);
		cal(i,x);
	}
	for(int i=0;i<cnt;++i)//用cnt处理 有效快速
	{
		ll &p=prime[i],len=pos[p].size();
		if(len<=1)continue;//只有0
		/*printf("%lld:",i);
		for(int j=0;j<len;++j)
		printf("%d ",pos[i][j]);
		puts("");*/
		//ans+=pos[p][0]*(n-pos[p][0]+1);
		//塞进去一个0 统一操作
		for(ll j=1;j<len;++j)
		ans+=(pos[p][j]-pos[p][j-1])*(n-pos[p][j]+1);
	}
	printf("%lld\n",ans);
	return 0;
}
