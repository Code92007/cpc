#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<cmath>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=12;
const int mod=1e7+7;
int n,m;
ll a[maxn];
struct mat
{
	ll a[maxn][maxn];
	mat()
	{
		memset(a,0,sizeof a);
	}
	void clear()
	{
		memset(a,0,sizeof a);
	}
};
mat operator*(mat a,mat b)
{
	mat c;
	for(int i=0;i<=n+1;++i)
	{
		for(int j=0;j<=n+1;++j)
		{
			for(int k=0;k<=n+1;++k)
			{
				c.a[i][j]+=a.a[i][k]*b.a[k][j]%mod;
				if(c.a[i][j]>=mod)c.a[i][j]%=mod;
			}
		}
	}
	return c;
}
mat modpow(mat x,int p)
{
	mat res;
	for(int i=0;i<=n+1;++i)
	res.a[i][i]=1;
	for(;p;x=x*x,p/=2)
	if(p&1)res=res*x;
	return res;
}
int main()
{
	while(~scanf("%d%d",&n,&m))
	{
		for(int i=1;i<=n;++i)
		scanf("%lld",&a[i]);
		a[0]=233;a[n+1]=3;
		if(n==0&&m==0)
		{
			puts("0");
			continue;
		}
		//if(!n)m--;
		mat ans;
		ans.a[0][0]=10;
		ans.a[0][n+1]=1;
		ans.a[n+1][n+1]=1;
		for(int i=1;i<=n;++i)
		{
			for(int j=0;j<=i;++j)
			ans.a[i][j]=1;
		}
		ans=modpow(ans,m);
		ll res=0;
		for(int i=0;i<=n+1;++i)
		{
		 res+=ans.a[n][i]*a[i]%mod;
		 if(res>=mod)res%=mod;
	    }
	    printf("%lld\n",res);
	}
	return 0;
}
