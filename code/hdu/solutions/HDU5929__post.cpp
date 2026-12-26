#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=4e5+50;
int t;
int l,r,a[maxn],emp,v;
int n;
char s[35];
int op;//开始是r 正向
int TOP(int v)
{
	if(v)return r;
	else return l;
}
int PUSH(int v)
{
	if(v)return ++r;
	else return --l;
}
int POP(int v)
{
	if(v)return --r;
	else return ++l;
}
int SIZE()
{
	if(l==r)return !emp;
	else return r-l+1;
}
int main()
{
    //freopen("1.txt","r",stdin);
    //freopen("WA.txt","w",stdout);
	scanf("%d",&t);
	for(int cas=1;cas<=t;++cas)
	{
		memset(a,-1,sizeof a);
		l=r=2e5+5;op=1;emp=1;
		scanf("%d",&n);
		printf("Case #%d:\n",cas);
		for(int i=1;i<=n;++i)
		{
		scanf("%s",s);
		//注意答案是从栈顶与非到栈底 看临近栈底的0 WA 4h
		if(s[0]=='Q')
		{
			int sz=SIZE();
			if(!sz)puts("Invalid.");
			else if(sz==1)
			{
				if(a[TOP(!op)]==0)puts("0");
				else printf("%d\n",a[TOP(!op)]%2);
			}
			else if(sz==2)
			{
				if(a[TOP(!op)]==0)puts("1");
				else printf("%d\n",a[TOP(!op)]%2);
			}
			else
			{
				if(a[TOP(!op)]==0)puts("1");
				else printf("%d\n",(a[TOP(!op)]+1)%2);//多了一个可以变1的0
			}
		}
		else if(s[0]=='P')
		{
			if(s[1]=='U')
			{
				scanf("%d",&v);
				if(SIZE()==0)
				{
				 a[TOP(op)]=v;
				 emp=0;
			    }
				else if(a[TOP(op)]>=1&&v==1)a[TOP(op)]++;//连着的一压在一起
				else a[PUSH(op)]=v;
			}
			else if(s[1]=='O')
			{
				if(SIZE()==0)continue;
				if(a[TOP(op)]>1)a[TOP(op)]--;
				else if(SIZE()==1)emp=1;//只有0或1
				else POP(op);
			}
		}
		else if(s[0]=='R')op=!op;
	    }
	}
	return 0;
}
