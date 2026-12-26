#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
typedef long long ll;
int n,k,len,mn;
ll l,r,a[20],sz[20];
double ans,dp[N][N],one,none;

//pre==-1代表没填 等价于前导0
//保证了pre=-1只会搜出pre=1和pre=-1
//pre=1再往下搜才会搜出pre=i 所以底层情况都合法
//满足lim==1的 只有数的18个前缀
ll dfs(int pos,int pre,bool lim)
{
	if(pos==0)return 1;
	if(~sz[pos] && ~pre && !lim)return sz[pos];
	ll ret=0;
	int up=lim?a[pos]:9;
	if(pre==-1)ret+=dfs(pos-1,1,lim&&a[pos]==1)+dfs(pos-1,-1,0);
	else
	{
		for(int i=0;i<=up;++i)
			ret+=dfs(pos-1,i,lim&&(i==up));
	}
	return !lim?sz[pos]=ret:ret;//注意到方案数只受非lim限制不受前导0限制
}

ll part(ll x)
{
	len=0;
	while(x)a[++len]=x%10,x/=10;
	memset(sz,-1,sizeof sz);
	return dfs(len,-1,1);
}

int main()
{
	scanf("%d",&n);
	dp[0][0]=1;
	for(int i=1;i<=n;++i)
	{
		scanf("%lld%lld",&l,&r);
		one=(part(r)-part(l-1))*1.0/(r-l+1.0);
		none=1-one;
		dp[i][0]=dp[i-1][0]*none;
		for(int j=1;j<=i;++j)
		dp[i][j]=dp[i-1][j]*none+dp[i-1][j-1]*one;
	}
	scanf("%d",&k);
	mn=(n*k+99)/100;
	for(int i=mn;i<=n;++i)
	ans+=dp[n][i];
	printf("%.10lf\n",ans);
	return 0;
}
