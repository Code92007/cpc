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
void decrypt(ll l,ll r,ll &pos)
{
	//模拟单点修改
	if(l<r)
	{
		ll k=(r-l+1)/2;
		if(pos>=l&&pos<=l+k-1)decrypt(l,l+k-1,pos);
		else decrypt(l+k,r,pos);
	}
	pos=l+r-pos;//模拟翻转
}
int main()
{
	int t;
	sci(t);
	while(t--)
	{
		ll n,x;
		scll(n),scll(x);
		decrypt(1,n,x);
		printf("%lld\n",x);
	}
    return 0;
}
