#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int read()
{
	int cnt=0;char ch=0;
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))cnt=cnt*10+(ch-'0'),ch=getchar();
	return cnt;
}
const int N=1e5+10;
struct node{int l,r,num;}e[N*400];
//N*logn*logn,每次让logn个节点开长为logn的树链
int n,m,v;
ll ans;
int a[N],rt[N],id[N],tot;//id记录值的位置
void update(int &p,int l,int r,int pos,int v)
{
	if(!p)p=++tot;
	e[p].num+=v;
	if(l==r)return;
	int mid=(l+r)/2;
	if(pos<=mid)update(e[p].l,l,mid,pos,v);
	else update(e[p].r,mid+1,r,pos,v);
}
void add(int x,int pos,int v)//在BIT位置x上加一个v值
{
	for(int i=x;i<=n;i+=i&-i)
	update(rt[i],1,n,pos,v);
}
int ask(int p,int l,int r,int ql,int qr)
{
	if(ql<=l&&r<=qr)return e[p].num;
	int mid=(l+r)/2,res=0;
	if(ql<=mid)res+=ask(e[p].l,l,mid,ql,qr);
	if(qr>mid)res+=ask(e[p].r,mid+1,r,ql,qr);
	return res;
}
ll sum(int x,int L,int R)//完全逆序序列 逆序对1e10/2
{
	ll ans=0;
	for(int i=x;i>0;i-=i&-i)
	ans+=ask(rt[i],1,n,L,R);
	return ans;
}
ll cal(int l,int r,int L,int R)//在BIT[l,r]区间内计算值域[L,R]间的数的个数
{
	if(l>r||L>R)return 0;
	return sum(r,L,R)-sum(l-1,L,R);
}
int main()
{
	n=read();m=read();
	for(int i=1;i<=n;++i)
	{
		v=read();
		ans+=cal(1,i-1,v+1,n);
		add(i,v,1);
		id[v]=i;
	}
	while(m--)
	{
		v=read();
		printf("%lld\n",ans);
		ans-=cal(1,id[v]-1,v+1,n);
		ans-=cal(id[v]+1,n,1,v-1);
		add(id[v],v,-1);
	}
	return 0;
}
