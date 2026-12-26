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
const int maxn=10005;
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
ll a,b,c,d,e,f;
int main()
{
	while(~scanf("%lld%lld%lld%lld%lld%lld",&a,&b,&c,&d,&e,&f)&&a+b+c+d+e+f)
	{
		ll ans=0,t;
		ans+=f;
		ans+=e;a-=min(11*e,a);
		ans+=d;t=min(5*d,b);b-=t;a-=min(a,(ll)20*d-4*t);
		ans+=c/4,c%=4;
		if(c==3)
		{
			t=min(b,(ll)1);
			b-=t;
			a-=min(a,(ll)9-4*t);
			ans++;
		}
		else if(c==2)
		{
			t=min(b,(ll)3);
			b-=t;
			a-=min(a,(ll)18-4*t);
			ans++;
		}
		else if(c==1)
		{
			t=min(b,(ll)5);
			b-=t;
			a-=min(a,(ll)27-4*t);
			ans++;
		}
		ans+=b/9,b%=9;
		if(4*b+a)ans+=(4*b+a)%36?(4*b+a)/36+1:(4*b+a)/36;
		printf("%lld\n",ans);
	}
	return 0;
}
