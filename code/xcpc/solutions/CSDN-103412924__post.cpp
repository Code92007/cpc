#include<iostream>
#include<algorithm>
#include<cstring>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,q,op,l,r;
int a[N],b[N],c[N],ans;
void add(int *tr,int x,int v)
{
	for(int i=x;i<=n;i+=i&-i)
	tr[i]+=v;
}
int sum(int *tr,int x)
{
	int ans=0;
	for(int i=x;i>0;i-=i&-i)
	ans+=tr[i];
	return ans;
}
int main()
{
	while(~scanf("%d%d",&n,&q))
	{
        for(int i=1;i<=n;++i)
            a[i]=b[i]=c[i]=0;
		for(int i=1;i<=q;++i)
		{
			scanf("%d%d%d",&op,&l,&r);
			if(op==1)
            {
                add(a,l,1),add(b,r,1);
                if(l==r)c[l]++;
            }
            else
            {
                int ans=sum(a,l)-sum(b,r-1);
                if(r-l==2)ans+=c[l+1];
                printf("%d\n",ans);
            }
        }
	}
	return 0;
}
