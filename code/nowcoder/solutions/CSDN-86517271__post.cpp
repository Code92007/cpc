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
#define scll(x) scanf("%I64d",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int prime[10*maxn],cnt;
bool ok[10*maxn];
void init()
{
	for(ll i=2;i<=1e7;++i)
	{
		if(ok[i])continue;
		prime[cnt++]=i;
		for(ll j=i*i;j<=1e7;j+=i)
		ok[j]=1;
	}
}
int main()
{
   bool flag=1;
   init();
   rep(i,1,1e7)
   {
   	int r=ceil(sqrt(i+1.0/4)+1.0/2);
   	int p=*lower_bound(prime,prime+cnt,i),b=r*r-1;
   	if(p>b)
   	{
   		flag=0;
   		break;
   	}
   	//printf("now:%d prime:%d bound:%d\n",i,p,b);
   }
   if(!flag)puts("I found that!");
   return 0;
}
