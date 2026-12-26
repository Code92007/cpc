#include<iostream>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
const int maxn=2e5+10;
int n,m,tree[maxn],a[maxn];
vector<int>fac[maxn];//fac[i]放入i的素因子
vector<int>to[maxn];//to[L[i]]内放入i
int l[maxn],r[maxn];//第i个数向左和向右第一个不互质的数的位置
int pos[maxn],ans[maxn];
int prime[maxn],cnt;
bool ok[maxn];
struct node
{
	int l,r,id;
}q[maxn];
bool cmp(node a,node b)
{
	return a.l<b.l;
}
//因子太多 预处理因子会MLE
void init()//预处理每个数的素因子
{
	for(ll i=2;i<maxn;++i)
	{
		if(!ok[i])prime[cnt++]=i;
		for(int j=0;j<cnt;++j)
		{
			ll k=prime[j]*i;
			if(k>maxn)break;
			ok[k]=1;
			if(i%prime[j]==0)break;
		}
	}
	for(int i=0;i<cnt;++i)
	{
		for(int j=prime[i];j<maxn;j+=prime[i])
		fac[j].push_back(prime[i]);
	}
}
void add(int x,int v)
{
	for(int i=x;i<=n;i+=i&-i)
	tree[i]+=v;
}
int sum(int x)
{
	int sum=0;
	for(int i=x;i>0;i-=i&-i)
	sum+=tree[i];
	return sum;
}
int main()
{
	init();
	while(~scanf("%d%d",&n,&m)&&n+m)
	{
		for(int i=0;i<=n;++i)
		{
		 if(i)scanf("%d",&a[i]);
		 l[i]=0;r[i]=n+1;
	    }
	    for(int i=0;i<maxn;++i)
	    {
	    	pos[i]=n+1;
	    	to[i].clear();
	    }
	    //先处理右端界
		for(int i=n;i>=1;--i)
		{
			int len=fac[a[i]].size();
			for(int j=0;j<len;++j)
			{
				int v=fac[a[i]][j];
				r[i]=min(r[i],pos[v]);
				pos[v]=i;
			}
		}
		memset(pos,0,sizeof pos);
		//再处理左端界
	    for(int i=1;i<=n;++i)
	    {
	    	int len=fac[a[i]].size();
            for(int j=0;j<len;++j)
            {
            	int v=fac[a[i]][j];//a[i]的因子v
            	l[i]=max(l[i],pos[v]);
            	pos[v]=i;//因子v当前出现的最大位置
            }
            to[l[i]].push_back(i);//位置l[i]处映射i
	    }
	    for(int i=0;i<m;++i)
	    {
	    	scanf("%d%d",&q[i].l,&q[i].r);
	    	q[i].id=i;
	    }
	    sort(q,q+m,cmp);
	    memset(tree,0,sizeof tree);
	    //注意操作在0和n+1上的对答案并不会造成影响
		for(int i=0,j=0;i<=n;++i)
		{
			for(;j<m&&q[j].l==i;++j)
			ans[q[j].id]=sum(q[j].r)-sum(q[j].l-1);
			int len=to[i].size();
			for(int k=0;k<len;++k)
			{
				int x=to[i][k];
				add(x,1);
				add(r[x],-1);
		    }
		    if(i)add(i,-1);//防止i==0导致的死循环
			if(r[i])add(r[i],1);//消除这个值对以后的影响
		}
		for(int i=0;i<m;++i)
		printf("%d\n",ans[i]);
	}
	return 0;
}
