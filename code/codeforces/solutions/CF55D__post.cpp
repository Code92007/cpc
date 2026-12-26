#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
const int maxn=20;
const int mod=2520;//1到9的lcm
int to[mod+5];
//dp[i][j][k]表示i位 的这些数位 和为j(模mod) 且最小公倍数为k的方案数
int bit[maxn];//把原数拆成每一位
ll dp[maxn][mod][50];//hash之后最后一维只有被mod整除的
void init()
{
	int cnt=0;
	for(int i=1;i<=mod;++i)
	if(mod%i==0)to[i]=cnt++;
}
int GCD(int a,int b)
{
	return b?GCD(b,a%b):a;
}
int LCM(int a,int b)
{
	return a/GCD(a,b)*b;
}
//dfs(当前第pos位,当前数位和,当前数位的最小公倍数,是否自由取值,即不为上界的前缀)
ll dfs(int pos,int sum,int lcm,bool ok)
{
	if(!pos)return sum%lcm==0;
	if(ok&&~dp[pos][sum][to[lcm]])return dp[pos][sum][to[lcm]];
	ll ans=0;
	int mx=ok?9:bit[pos];
	for(int i=0;i<=mx;++i)
	{
		int nowsum=(sum*10+i)%mod;
		int nowlcm=lcm;
		if(i)nowlcm=LCM(nowlcm,i);
		//已经不为上界前缀 或者之前为上界前缀但当前位不为上界 都会导致现在不为上界前缀
		ans+=dfs(pos-1,nowsum,nowlcm,ok||(i!=mx));
	}
	if(ok)dp[pos][sum][to[lcm]]=ans;
	return ans;
}
ll solve(ll x)
{
	bit[0]=0;
	for(;x;x/=10)
	bit[++bit[0]]=x%10;
	return dfs(bit[0],0,1,0);
}
int t;
ll l,r;
int main()
{
	init();
	memset(dp,-1,sizeof dp);
	scanf("%d",&t);
	while(t--)
	{
		scanf("%I64d%I64d",&l,&r);
		printf("%I64d\n",solve(r)-solve(l-1));
	}
	return 0;
}
