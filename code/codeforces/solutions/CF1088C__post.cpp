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
int n,a[maxn];
ll pre;
int main()
{
   sci(n);
   rep(i,1,n)sci(a[i]);
   if(n==1)puts("0");
   else
   {
   printf("%d\n",n+1);
   printf("%d %d %d\n",1,n,n);//最后一个数大于等于n
   pre=n;
   for(ll i=n-1;i>=1;--i)
   {
   	ll tmp=pre+a[i],tmp2=((i-tmp)%n+n)%n;
   	printf("%lld %lld %lld\n",(ll)1,i,tmp2);
   	pre+=tmp2;
   }
   printf("%d %d %d\n",2,n-1,n);//前n-1个数mod n
   }
   return 0;
}
