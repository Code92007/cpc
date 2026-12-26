#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
#include<vector>
const int maxn=1e6+10;
typedef unsigned long long ull;
using namespace std;
//dp[i][0] i位数 不包含49
//dp[i][1] i位数 以9开头 不包含49
//dp[i][2] i位数 包含49
int t;
ull dp[20][3],a[20];
void init()
{
	dp[0][0]=1;
	for(int i=1;i<=18;++i)
	{
		for(int j=0;j<=9;++j)
		{
			dp[i][0]=dp[i-1][0]*10-dp[i-1][1];//dp[i-1][0]前填0-9 减去其中以9开头前填4的情况
			dp[i][1]=dp[i-1][0];//dp[i-1][0]前填9即可
			dp[i][2]=dp[i-1][2]*10+dp[i-1][1];//dp[i-1][2]已经包含49前填0-9 加上以9开头前填4的情况
		}
	}
}
ull cal(ull x)
{
	ull ans=0;
	a[0]=0;
	while(x)
	{
		a[++a[0]]=x%10;
		x/=10;
    }
    a[a[0]+1]=0;//保证a[0]的上一位不为4
    bool flag=0;//是否已出现49
	for(int i=a[0];i>=1;--i)//从高到低统计
	{
		ans+=dp[i-1][2]*a[i];//这位可以填0-(a[i]-1)随便填 反正后面有49
		if(flag)ans+=dp[i-1][0]*a[i];//这一位随便填 反正前有49
		else if(a[i]>4)ans+=dp[i-1][1];//这一位可以填4 和后面的9开头的凑出49
		if(a[i+1]==4&&a[i]==9)flag=1;//出现49了
	}
	return ans;
}
int main()
{
	init();
	scanf("%d",&t);
	while(t--)
	{
		ull x;
		scanf("%llu",&x);
		printf("%llu\n",cal(x+1));
	}
	return 0;
}
