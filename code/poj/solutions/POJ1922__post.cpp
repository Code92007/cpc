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
const int maxn=1e5+5;
const int mod=1e9+7;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<ll,ll>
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
int n,ans;
int main()
{
   while(~scanf("%d",&n)&&n)
   {
   	  ans=INF;
   	  rep(i,0,n-1)
   	  {
   	  int u,t;
   	  scanf("%d%d",&u,&t);
   	  if(t<0)continue;
   	  ans=min(ans,(1800*9+(u-1))/u+t);//这里就是4.5/u*3600向上取整
      }
	  printf("%d\n",ans);
   }
   return 0;
}
