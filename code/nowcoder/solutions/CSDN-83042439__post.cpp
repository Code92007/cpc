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
#define pli pair<ll,int>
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
int n,m,k;
ll a[1005],sum[1005][1005],ans,tmp;//第i行取到第几个
struct node
{
	ll sum;
	int pos;
};
node q[1005];
bool cmp(node a,node b)
{
    return a.sum<b.sum;
}
bool qaq(ll a,ll b)
{
	return a>b;
}
int main()
{
	ans=8e18;
	//printf("%lld\n",ans);
    scanf("%d%d%d",&n,&m,&k);
    rep(i,0,n-1)
    {
    	rep(j,0,m-1)scanf("%lld",&a[j]);
    	sort(a,a+m,qaq);
        rep(j,0,m-1)
		{
		 if(!j)sum[i][j]=a[j];
		 else sum[i][j]=sum[i][j-1]+a[j];
	    }
	    q[i].pos=i;
	    q[i].sum=sum[i][m-1];
    }
    sort(q,q+n,cmp);
    int num=k/m;
    if(k%m==0)
    {
     ans=0;
     rep(j,0,num-1)ans+=q[j].sum;
    }
    else
    {
    rep(i,0,n-1)
    {
     int pos=i;
	 tmp=0;
     rep(j,0,n-1)
     {
     	if(pos==q[j].pos)
     	{
     		tmp+=sum[pos][k%m-1];
     		break;
     	}
	 }
	 int cnt=0;
     rep(j,0,n-1)
     {
     	if(pos==q[j].pos)continue;
     	tmp+=q[j].sum;cnt++;
		if(cnt==num)break;
     }
     ans=min(ans,tmp);
    }
    }
    printf("%lld\n",ans);
    return 0;
}
