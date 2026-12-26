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
const int maxn=1e5+10;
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
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
ll t,n,a[maxn],tmp[maxn],m,sum,maax;
bool check(ll mid)
{
	ll num=0,last=-1;//上一个浇水位置
	rep(i,0,n-1)
	{
		tmp[i]=mid/a[i];
		if(mid%a[i])tmp[i]++;
	}
	rep(i,0,n-1)
	{
		if(tmp[i]<=0)continue;
		num+=(i-last)+2*(tmp[i]-1);//从上一个浇水位置移动到这里来
		if(num>m)return 0;//num可能爆ll
		last=i;
		tmp[i+1]-=(tmp[i]-1);
	}
	return 1;
}
ll erfen(ll l,ll r)
{
	while(r-l>1)
	{
		ll mid=(l+r)/2;
		if(check(mid))l=mid;
		else r=mid;
	}
	return l;
}
int main()
{
   scll(t);
   while(t--)
   {
   	maax=0;
    scll(n),scll(m);
    rep(i,0,n-1)
	{
	 scll(a[i]);
	 maax=max(maax,a[i]);
	 sum+=a[i];
    }
    printf("%lld\n",erfen(0,(m/n+1)*maax));//注意上界小心爆ll
   }
   return 0;
}
