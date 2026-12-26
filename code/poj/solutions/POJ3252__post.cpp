#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=35;
//dp[i][j][k] 表示还有i个数可以填 当前0的个数为j个 且1的个数为k个的时候的方案数
int bit[maxn];//把原数拆成二进制下的每一位
int dp[maxn][maxn][maxn];
//dfs(当前第pos位,当前0的个数,当前1的个数,是否自由取值,是否全是前导0)
int dfs(int pos,int num0,int num1,bool ok,bool allzero)
{
	if(!pos)
	{
		if(allzero)return 1;
		return num0>=num1;
	}
	if(!allzero&&ok&&~dp[pos][num0][num1])
	return dp[pos][num0][num1];
	int ans=0;
	int mx=ok?1:bit[pos];
	//有一个是否全是前导0的问题,所以得多开一维
	//只有出现第一个1之后 这个数才是有效的
	for(int i=0;i<=mx;++i)
	{
		if(allzero)
		{
			if(!i)ans+=dfs(pos-1,0,0,ok||(i!=mx),1);//仍然全是前导0
			else ans+=dfs(pos-1,0,1,ok||(i!=mx),0);//出现第一个前导1
		}
		else
		{
			if(!i)ans+=dfs(pos-1,num0+1,num1,ok||(i!=mx),0);
			else ans+=dfs(pos-1,num0,num1+1,ok||(i!=mx),0);
		}
	}
	if(!allzero&&ok)dp[pos][num0][num1]=ans;
	return ans;
}
int solve(int x)
{
	bit[0]=0;
	for(;x;x/=2)
	bit[++bit[0]]=x%2;
	return dfs(bit[0],0,0,0,1);
}
int t;
int l,r;
int main()
{
	memset(dp,-1,sizeof dp);
	while(~scanf("%d%d",&l,&r))
	printf("%d\n",solve(r)-solve(l-1));
	return 0;
}
