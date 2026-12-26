#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1<<15;
int n,T;
struct node
{
	int a,b;
};
bool cmp(node x,node y)
{
	return x.a<y.a||(x.a==y.a&&x.b>y.b);
}
node q[maxn];
int main()
{
	while(~scanf("%d%d",&n,&T))
	{
	for(int i=0;i<n;++i)
	{
	 scanf("%d%d",&q[i].a,&q[i].b);
	 //if(q[i].a>q[i].b)swap(q[i].a,q[i].b);//注意情况
        }
	sort(q,q+n,cmp);
	if(q[0].a!=1)
	{
		puts("-1");
		continue;
	}
	int ans=1,r=q[0].b,nowr=q[0].b;//r代表已买最右 nowr代表已遍历的最右
	//如1-7 3-8 4-10 9-11
	for(int i=1;i<n;++i)
	{
		if(q[i].a>r+1)//如果超过已买最右 就一定要买一个以达更右
		{
			r=nowr;
			ans++;
		}
              //很显然 如果中间出现了断点 已买最右和已遍历最右都不会再更新
	    if(q[i].a<=r+1)//买完之后看看能不能到最右 或者本身不用买
	    {
	    	if(q[i].b>nowr)nowr=q[i].b;//已遍历的最右
	    	if(q[i].b==T)
	    	{
	    		r=T;
	    		ans++;
	    		break;
	    	}
	    }
	}
	if(r==T)printf("%d\n",ans);
	else puts("-1");
    }
	return 0;
}
