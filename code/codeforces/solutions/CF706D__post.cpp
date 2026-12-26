#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=6e6+10;
//01字典树
int ch[maxn][2],num[maxn],tot;
int q,x;
char op[3];
void insert(int x,int op)//op=1加 op=1减
{
	int rt=1;
	for(int i=30;i>=0;--i)
	{
		int j=(x>>i&1)>0;//x在i位是否为1
		if(!ch[rt][j])ch[rt][j]=++tot;
		rt=ch[rt][j];
		num[rt]+=op;
	}
}
int query(int x)
{
	int rt=1,ans=0;
	for(int i=30;i>=0;--i)
	{
		int j=(x>>i&1)^1;//^1与==0等价
		if(num[ch[rt][j]])//如果可异或,说明最后结果有这一位
		{
			ans|=(1<<i);
			rt=ch[rt][j];
		}
		else rt=ch[rt][1-j];//不可异或,结果没有这一位
	}
	return ans;
}
void init()
{
	memset(num,0,sizeof(num));
	memset(ch,0,sizeof(ch));
	tot=1;//root从1开始
}
int main()
{
	while(scanf("%d",&q)==1)
	{
		init();
		insert(0,1);//把0加进字典树
		while(q--)
		{
			scanf("%s%d",op,&x);
			if(op[0]=='+')insert(x,1);
			else if(op[0]=='-')insert(x,-1);
			else printf("%d\n",query(x));
		}
	}
	return 0;
}
