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
const double INF=0x3f3f3f3f;
const int maxn=1e5+10;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<double,int>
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
int t,n,m,a[2005],b[2005],c[2005];
bool vis[2005];
int main()
{
	sci(t);
	while(t--)
	{
		mem(vis,0);
		mem(a,0);
		mem(b,0);
		mem(c,0);
		bool flag=1;
		sci(n),sci(m);
		rep(i,1,n)sci(a[i]);
		rep(i,1,n)sci(b[i]);
		rep(i,1,n)
		{
			rep(j,1,n)
			{
				if(!vis[j]&&a[i]==b[j])//a[i]值变为对应的b数组中的位置
				{
				 c[i]=j;
				 vis[j]=1;
				 break;
			    }
			}
		}
		int l,r;
		rep(i,0,m-1)
		{
			sci(l),sci(r);
			sort(c+l,c+r+1);
		}
		rep(i,0,n-1)
		if(c[i]!=i)
		{
			flag=0;
			break;
		}
		if(flag)puts("Yes");
		else puts("No");
	}
	return 0;
}
