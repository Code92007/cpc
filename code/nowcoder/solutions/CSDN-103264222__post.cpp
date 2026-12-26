#include<bits/stdc++.h>
using namespace std;
const int M=(1<<20)+5,N=5e5+10;
int n,q,now,pre[M],las[M];
int a[N],rk[N],tr[N],res[N];
int cmp(int a,int b)
{
    return pre[a]>pre[b];
}
struct node
{
    int l,r,id;
}e[N];
bool operator<(node a,node b)
{
    return a.l>b.l;
}
void upd(int x,int v)
{
    for(int i=x;i<=n;i+=i&-i)
        tr[i]=min(tr[i],v);
}
int ask(int x)
{
    int ans=n+1;
    for(int i=x;i>0;i-=i&-i)
        ans=min(ans,tr[i]);
    return ans;
}
int main()
{
    scanf("%d%d",&n,&q);
    memset(las,-1,sizeof las);
    las[0]=0;
    memset(tr,0x3f,sizeof tr);
    for(int i=1;i<=n;++i)
    {
        scanf("%d",&a[i]);
        a[i]^=a[i-1];
        pre[i]=las[a[i]];
        las[a[i]]=i;
        rk[i]=i;
    }//(pre[i],rk[i]]
    for(int i=1;i<=q;++i)
    {
    	e[i].id=i;
	scanf("%d%d",&e[i].l,&e[i].r);
    }
    sort(rk+1,rk+n+1,cmp);
    sort(e+1,e+q+1);
    now=1;
    for(int i=1;i<=q;++i)
    {
        while(now<=n&&pre[rk[now]]>=e[i].l-1)
		{
			upd(rk[now],rk[now]-pre[rk[now]]);
			now++;
		}
        res[e[i].id]=ask(e[i].r);
        if(res[e[i].id]>n)res[e[i].id]=-1;
    }
    for(int i=1;i<=q;++i)
	printf("%d\n",res[i]);
    return 0;
}
