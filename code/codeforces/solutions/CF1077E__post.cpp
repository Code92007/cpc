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
const int maxn=2e5+10;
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
int n,ans[maxn];
ll res;
map<int,bool>exist;
map<int,int>num;
vector<int>q;
int main()
{
	sci(n);
	rep(i,0,n-1)
	{
		int x;
		sci(x);
		if(!exist[x])q.push_back(x);
		exist[x]=1;
		num[x]++;
	}
	int len=q.size();
	rep(i,0,len-1)q[i]=num[q[i]];
	sort(q.begin(),q.end());
	rep(i,1,q[len-1])
	{
		ll tmp=0,now=i;
		int j=0;
		while(j<len)
		{
			j=lower_bound(q.begin()+j,q.end(),now)-q.begin();
			if(j==len||q[j++]<now)break;//防止越界的同时，将二分区间缩小到[j+1,len-1]
			tmp+=now;now*=2;
		}
		res=max(res,tmp);
	}
	printf("%lld\n",res);
	return 0;
}
