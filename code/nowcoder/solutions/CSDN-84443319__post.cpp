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
const long long int INF=1e18;
const int maxn=1e5+10;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-9;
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
int n;
ll ans;
ll modpow(ll x,ll n,ll mod)
{
    ll res=1;
    while(n)
    {
        if(n&1)res=res*x;
        if(res>mod)res%=mod;
        x*=x;
        if(x>mod)x%=mod;
        n/=2;
    }
    return res;
}
int main()
{
	ans=1;
    sci(n);
    rep(i,0,n-1)
    {
    	int a,b;
    	sci(a),sci(b);
    	ans*=(b-a)*modpow(b,mod-2,mod)%mod;
    	if(ans>mod)ans%=mod;
    }
    printf("%lld\n",(1-ans+mod)%mod);
    return 0;
}
