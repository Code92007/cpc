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
const int maxn=1e6+5;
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
int n,a[maxn],top,ans;
int main()
{
	while(~scanf("%d",&n))
	{
		mem(a,0);top=0;ans=0;
		rep(i,0,n-1)
		{
			int v;
			sci(v);
			a[v]++;
			top=max(top,v);
		}
		per(j,top,1)
		{
			ans+=a[j]/2;
			a[j]%=2;
			if(j>=3&&(a[j]%2)&&(a[j-1]%2)&&a[j-2])ans++,a[j]=0,a[j-1]--,a[j-2]--;
		}
		printf("%d\n",ans);
	}
	return 0;
}
