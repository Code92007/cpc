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
ll n,ans,h,f[30],d[30],t[30],used[30],use[30];
struct node
{
	ll v,pos;
	node(ll vv,ll p):v(vv),pos(p){
	};
};
bool operator<(node a,node b)
{
	if(a.v==b.v)return a.pos>b.pos;
	return a.v<b.v;
}
priority_queue<node>q;
void init()
{
	while(!q.empty())q.pop();
	mem(f,0);
	mem(d,0);
	mem(t,0);
	mem(use,0);
	mem(used,0);
	ans=-1;
}
int main()
{
	while(~scanf("%lld",&n)&&n)
	{
		init();
		scll(h);h*=12;//5分钟的个数
		rep(i,0,n-1)scll(f[i]);
		rep(i,0,n-1)scll(d[i]);
		rep(i,0,n-2)scll(t[i]);
		rep(i,0,n-1)//枚举在[0,i]区间钓鱼
		{
			mem(use,0);
			ll T=h,tmpans=0;
			rep(j,0,i-1)T-=t[j];//余下的T是钓鱼时间
			if(T<=0)break;//后面的没法取了
			while(!q.empty())q.pop();
			rep(j,0,i)q.push(node(f[j],j));
			while(!q.empty()&&T)
			{
				node t=q.top();
				ll v=t.v,pos=t.pos;
				q.pop();
				tmpans+=v;use[pos]++;T--;
				if(v-d[pos]>0)q.push(node(v-d[pos],pos));
			}
			if(T)use[0]+=T;//剩下时间都呆在第一个点
			if(tmpans>ans)//更新ans答案
			{
				ans=tmpans;
				rep(j,0,n-1)used[j]=use[j];
			}
			else if(tmpans==ans)//更新让前面的待时间更长答案
			{
				bool flag=0;
				rep(j,0,n-1)
				{
					if(use[j]>used[j])
					{
					 flag=1;
					 break;
				    }
					else if(use[j]<used[j])break;
				}
				if(flag)
				{
				 rep(j,0,n-1)
				 used[j]=use[j];
			    }
			}
		}
		printf("%lld",5*used[0]);
		rep(j,1,n-1)printf(", %lld",5*used[j]);
		printf("\nNumber of fish expected: %lld\n\n",ans);
	}
   return 0;
}
