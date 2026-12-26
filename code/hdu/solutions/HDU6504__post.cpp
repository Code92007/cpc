#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
vector<int>E[maxn];
int n,a[maxn*2],b[maxn*2];
int tree[maxn*2];
int head[maxn],nex[2*maxn],mx;
int l[maxn],r[maxn],cnt,dfn;
int u;
bool vis[maxn];
//head[a[i]]:a[i]这个值第一次出现的位置
//next[i]:与i位置相同的值下一次出现的位置
int ans[maxn],res;
struct node
{
	int l,r,id;
	node(){}
	node(int L,int R,int i):l(L),r(R),id(i){}
}e[maxn*2];
bool operator<(node a,node b)
{
	return a.l<b.l||(a.l==b.l&&a.r<b.r);
}
void add(int x,int v)
{
	for(int i=x;i<=n;i+=i&-i)
	tree[i]+=v;
}
int sum(int x)
{
	int ans=0;
	for(int i=x;i>0;i-=i&-i)
	ans+=tree[i];
	return ans;
}
void dfs(int u,int fa)
{
	l[u]=++dfn;
	b[dfn]=a[u];
	for(int i=0;i<E[u].size();++i)
	{
		int v=E[u][i];
		if(v==fa)continue;
		dfs(v,u);
	}
	r[u]=dfn;
}
int main()
{
	while(~scanf("%d",&n))
	{
	 res=cnt=dfn=mx=0;
	 for(int i=1;i<=n;++i)
	 {
	  E[i].clear();
	  ans[i]=0;
     }
	 for(int i=2;i<=n;++i)
	 {
	 	scanf("%d",&u);
	 	E[u].push_back(i);
	 	E[i].push_back(u);
	 }
	 for(int i=1;i<=n;++i)
	 {
	  scanf("%d",&a[i]);
	  mx=max(mx,a[i]);
     }
     for(int i=1;i<=mx;++i)
	 {
	 	vis[i]=0;//最大值每次不同
	 	head[i]=2*n+1;//最大值相关位置
	 }
     dfs(1,-1);
     for(int i=1;i<=n;++i)
	 {
	 	//if(l[i]==1)continue; 没分
	 	b[i+n]=b[i];
		e[++cnt]=node(l[i],r[i],i);//[1,l[i]-1],[l[i],r[i]],[r[i]+1,n]
		e[++cnt]=node(r[i]+1,l[i]+n-1,i);//将第一段挪到后面来
	 }
	 sort(e+1,e+cnt+1);
	 n*=2;
     for(int i=n;i>=1;--i)
     {
      nex[i]=head[b[i]];
	  head[b[i]]=i;
	  tree[i]=0;
     }
	 int L=1;
	 for(int i=1;i<=n;++i)
	 if(!vis[b[i]])
	 {
	 	vis[b[i]]=1;
	 	add(i,1);
	 }
	 for(int i=1;i<=cnt;++i)
	 {
	 	while(L<e[i].l)
	 	{
	 		if(nex[L]<=n)add(nex[L],1);
	 		//add(a[L],-1); 作差会被作掉
	 		L++;
	 	}
	 	ans[e[i].id]+=sum(e[i].r)-sum(e[i].l-1);
	 	res=max(res,ans[e[i].id]);
	 }
	 printf("%d\n",res);
    }
	 return 0;
}
