#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <stack>
#include <queue>
#include <functional>
const int INF=0x3f3f3f3f;
const int maxn=405;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<int,int>
#define pi acos(-1.0)
#define pb push_back
#define mp make_pair
#define lowbit(x) (x&(-x))
#define sci(x) scanf("%d",&(x))
#define scll(x) scanf("%I64d",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof0(a))
using namespace std;
int n,m,a[maxn];
int dp[maxn][maxn][maxn];
//dp[i][j][k]代表从i到j需要k次加油的最大距离的最小值
int main()
{
	sci(n),sci(m);
	rep(i,1,n)sci(a[i]);
	rep(i,1,n)rep(j,i,n)dp[i][j][0]=a[j]-a[i];
	rep(k,1,n)
	{
     rep(i,1,n)
	 {
	 	int w=i;
	 	rep(j,i,n)
	 	{
	 		while(w<j&&max(dp[i][w][k-1],a[j]-a[w])>max(dp[i][w+1][k-1],a[j]-a[w+1]))w++;
	 		dp[i][j][k]=max(dp[i][w][k-1],a[j]-a[w]);
	 	}
	 }
	}
	ll ans=0;
	rep(i,1,m)
	{
		int s,f,r;ll c;
		sci(s),sci(f),scll(c),sci(r);
		ans=max(ans,dp[s][f][r]*(ll)c);
	}
	printf("%I64d\n",ans);
	return 0;
}
