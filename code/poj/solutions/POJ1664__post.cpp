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
ll f[15][15];
ll ask(int m,int n)
{
	if(m<0)return 0;
    if(m==0||n==1)return f[m][n]=1;
	if(f[m][n])return f[m][n];
	return f[m][n]=ask(m,n-1)+ask(m-n,n);
}
int main()
{
    int T;
    sci(T);
    while(T--)
    {
    	int m,n;
    	sci(m),sci(n);
    	printf("%lld\n",ask(m,n));
    }
	return 0;
}
