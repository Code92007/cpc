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
const int maxn=1e6+10;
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
ll jc[maxn],prime[maxn],isprime[maxn],cnt;
bool ok[maxn];
void init()
{
	for(ll i=2;i<maxn;++i)
	{
		if(ok[i])continue;
		 prime[cnt++]=i;
		for(ll j=i*i;j<maxn;j+=i)
		 ok[j]=1;
	}
	for(ll i=0;i<cnt;++i)
	{
		for(ll j=1;j<maxn;j*=prime[i])
		{
			isprime[j]=prime[i];
		}
	}
	jc[1]=1;
	for(ll i=2;i<maxn;++i)
	{
		if(isprime[i])
		{
		 jc[i]=jc[i-1]*isprime[i];
		 if(jc[i]>=mod)jc[i]%=mod;
	    }
		else jc[i]=jc[i-1];
	}
}
ll modpow(ll x,ll n,ll mod)
{
	if(n==0)return 1;
	ll q=modpow(x,n/2,mod),res=q*q;
	if(res>=mod)res%=mod;
	if(n&1)res=res*x;
	if(res>=mod)res%=mod;
	return res;
}
int main()
{
   init();
   int t;
   sci(t);
   while(t--)
   {
   	int n;
   	sci(n);
   	ll inv=modpow(n+1,mod-2,mod);
   	printf("%lld\n",jc[n+1]*inv%mod);
   }
   return 0;
}
