#include <iostream>
#include <algorithm>
#include <string>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <stack>
#include <queue>
#include <bitset>
const int INF=0x3f3f3f3f;
const int mod=1e9+7;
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
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
double dp[100005];
int num[100005];
void init()
{
	rep(i,1,100000)
	{
		if(i-1)dp[i]=(dp[i]+num[i]+1)/num[i];
		for(int j=2*i;j<=100000;j+=i)//注意枚举倍数
		{
			dp[j]+=dp[i];
			num[j]++;
		}
	}
}
int main()
{
	init();
	int t;
	sci(t);
	rep(k,1,t)
	{
		int n;
		sci(n);
		printf("Case %d: %.7f\n",k,dp[n]);
	}
   	return 0;
}
