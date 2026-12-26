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
int a[1005],b[1005];
int main()
{
    int t;
    sci(t);
    while(t--)
    {
    	double ans=0;
    	int n,m,cnt=0;
    	sci(n),sci(m);
    	rep(i,0,n-1)
		{
			sci(a[i]),sci(b[i]);
			if(b[i]==1)cnt++;
		}
		cnt=min(cnt,m);
		sort(a,a+n);
		int num=0;
		per(i,n-1,0)
		{
			num++;
			if(num<=cnt)ans+=a[i]*0.5;
			else ans+=a[i];
		}
		printf("%.1lf\n",ans);
    }
	return 0;
}
