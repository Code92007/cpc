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
int n,r,sum,a,b;
struct node
{
	double v;
	int c;//c总
	int t;//t总
	int par;
};
node ans[1005];
int main()
{
    while(~scanf("%d%d",&n,&r)&&n+r)
    {
    	mem(ans,0);
    	sum=0;
    	rep(i,1,n)
    	{
    		scanf("%d",&ans[i].c);
    		ans[i].t=1;
    		ans[i].v=ans[i].c;
    		sum+=ans[i].c;
    	}
    	rep(i,1,n-1)
    	{
    		scanf("%d%d",&a,&b);
    		ans[b].par=a;
    	}
    	rep(i,1,n-1)//需要合并n-1次
    	{
    		int pos=0;
    		double maxv=-1;
    		rep(j,1,n)
    		{
    			if(j==r)continue;
    			if(ans[j].v>maxv)
    			{
    				pos=j;
    				maxv=ans[j].v;
    			}
    		}
    		ans[pos].v=0;//不影响后续操作
    		int u=ans[pos].par;
    		sum+=ans[pos].c*ans[u].t;
    		ans[u].c+=ans[pos].c;
    		ans[u].t+=ans[pos].t;
    		ans[u].v=ans[u].c*1.0/ans[u].t;
			rep(j,1,n)
    		{
    			if(ans[j].par==pos)ans[j].par=u;
    		}
    	}
    	printf("%d\n",sum);
    }
	return 0;
}
