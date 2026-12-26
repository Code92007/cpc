#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <bitset>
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
int t,n,cnt,now,q;
char a[maxn],b[maxn],ans[maxn];
int main()
{
   sci(t);
   while(t--)
   {
   	cnt=0,now=0,q=0;
   	sci(n);
   	scanf("%s",a);
   	scanf("%s",b);
   	rep(i,0,n-1)
   	{
   		if(a[i]=='0'&&b[i]=='0')ans[i]='0';
   		else if(a[i]=='1'&&b[i]=='1')ans[i]='0';
   		else ans[i]='1';
   		if(ans[i]=='1')now++;
   		else if(now)
		{
		   if(cnt==0)q=now;
		   cnt++,now=0;
	    }
   	}
   	if(now)
	{
	   if(cnt==0)q=now;
	   cnt++,now=0;
        }
   	if(cnt>2)puts("0");
	else if(cnt==2)puts("6");
	else if(cnt==0)printf("%lld\n",n*(n+1)/2);
	else printf("%d\n",2*(n-1));//n-q+(q-1)
	}
   return 0;
}
