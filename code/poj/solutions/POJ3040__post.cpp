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
ll n,c,ans,used[25];
bool flag;
struct RMB
{
	ll v,num;
};
bool cmp(RMB a,RMB b)
{
	return a.v<b.v;
}
RMB q[25];
int main()
{
	while(~scanf("%lld%lld",&n,&c))
	{
		mem(q,0);mem(used,0);flag=0;ans=0;
		rep(i,0,n-1)scll(q[i].v),scll(q[i].num);
		sort(q,q+n,cmp);
		per(i,n-1,0)//先挑超过c的直接给
		{
			if(q[i].v>=c)ans+=q[i].num,q[i].num=0;
			else break;
		}
		while(1)
		{
		mem(used,0);flag=0;
		ll tempc=c;
		for(int i=n-1;i>=0&&!flag;--i)
		{
			if(q[i].num)
			{
			  ll num=min(q[i].num,tempc/q[i].v);
			  //q[i].num-=num;//注意 此时还没有真用
			  tempc-=num*q[i].v;
		  	  used[i]=num;//只是借用
		  	  if(!tempc)flag=1;//本方案正好能凑齐c
			}
		}
		if(tempc>0)
		{
		 for(int i=0;i<n&&!flag;++i)
		 {
		 	if(q[i].num>used[i])//从小到大浪费
		 	{
		 		while(used[i]<q[i].num&&!flag)
		 		{
		 			tempc-=q[i].v;
		 			used[i]++;
		 			if(tempc<0)flag=1;
		 		}
		 	}
	     }
	    }
	    if(!flag)break;
	    ll cnt=0x7f7f7f7f;//cnt确定该发放工资方案能用几次
	    rep(i,0,n-1)if(used[i])cnt=min(cnt,q[i].num/used[i]);
	    ans+=cnt;
	    rep(i,0,n-1)q[i].num-=used[i]*cnt;
	    }
	    printf("%lld\n",ans);
	}
	return 0;
}
