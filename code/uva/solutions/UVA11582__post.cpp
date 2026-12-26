#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
typedef unsigned long long ull;
//const int maxn=1e6+10;
//const int maxm=1e3+10;
/*打表循环节
int vis[maxm][maxm];
int f[maxn];
void init(int n)
{
	memset(vis,0,sizeof vis);
	f[0]=0;f[1]=1;
	int res=0;
	for(int i=0;i<maxn-2;++i)
	{
		f[i+2]=(f[i+1]+f[i])%n;
		if(vis[f[i]][f[i+1]])
		{
		 res=max(res,i-vis[f[i]][f[i+1]]);
		 break;
	    }
		else vis[f[i]][f[i+1]]=i;
	}
	printf("%d:%d\n",n,res);
}
void test()
{
	for(int i=2;i<=1000;++i)
	init(i);
}*/
ull a,b;
int t,n;
int f[1010][3010];
vector<int>res[1010];
int ans[1010];
void getloop(int n)
{
	f[n][0]=0;
	f[n][1]=1%n;
	res[n].push_back(f[n][0]);
	res[n].push_back(f[n][1]);
	for(int i=2;;++i)
	{
		f[n][i]=(f[n][i-1]+f[n][i-2])%n;
		res[n].push_back(f[n][i]);
		if(res[n][i]==1&&res[n][i-1]==0)
		{
			ans[n]=i-1;
			break;
		}
	}
}
void init()
{
	for(int i=2;i<=1000;++i)
	getloop(i);
}
int modpow(ull x,ull n,int mod)//a^b mod M
{
	int cal=1;
	for(;n;n/=2,x=x*x%mod)
	if(n&1)cal=(int)(cal*x%mod);
	return cal;
}
int main()
{
	//test();
	init();
	scanf("%d",&t);
	while(t--)
	{
		scanf("%llu%llu%d",&a,&b,&n);
		//printf("%u:%u\n",n,a);
		if(a==0||n==1)puts("0");
		else printf("%d\n",f[n][modpow(a%ans[n],b,ans[n])]);
	}
	return 0;
}
