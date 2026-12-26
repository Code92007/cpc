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
ll ans,n,s,a[maxn],b[maxn],num1,num2;
priority_queue<pii,vector<pii>,greater<pii> >to1,to2;//to1表示2->1,to2表示1->2
void init()
{
        ans=0;num1=0;num2=0;
		while(to1.size())to1.pop();
		while(to2.size())to2.pop();
		mem(a,0),mem(b,0);
}
int main()
{
	while(~scanf("%lld%lld",&n,&s))
	{
		init();
		rep(i,0,n-1)
		{
			ll s,a,b;
			scanf("%lld%lld%lld",&s,&a,&b);
			if(a>b)
			{
				num1+=s;
				ans+=s*a;
				to2.push(pii(a-b,s));//表明向2转化的cost,先转化浪费少的
			}
			else
			{
				num2+=s;
				ans+=s*b;
				to1.push(pii(b-a,s));
			}
		}
			num1%=s,num2%=s;//正好的就用s装,剩下的部分最多两个s就能装得下
			if(num1+num2>s)//需要两个 不需要转化
			{
				printf("%lld\n",ans);
				continue;
			}
			else
			{
				ll tmp1=num1,tmp2=num2,cost1=0,cost2=0;
				while(tmp1)//将1全转化为2
				{
					pii tmp=to2.top();
					to2.pop();
					ll num=min(tmp1,tmp.second);
					tmp1-=num;
					cost1+=num*tmp.first;
				}
				while(tmp2)
				{
					pii tmp=to1.top();
					to1.pop();
					int num=min(tmp2,tmp.second);
					tmp2-=num;
					cost2+=num*tmp.first;
				}
				printf("%lld\n",max(ans-cost1,ans-cost2));
			}
		}
	return 0;
}
