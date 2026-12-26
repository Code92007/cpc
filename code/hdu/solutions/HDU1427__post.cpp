#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
char s[10];
int a[5];
int op(char x)
{
	if(x>='2'&&x<='9')return x-'0';
	if(x=='A')return 1;
	if(x=='J')return 11;
	if(x=='Q')return 12;
	if(x=='K')return 13;
	return 10;
}
bool dfs(int n)
{
	if(n==1)return a[0]==24;
	for(int i=0;i<n;++i)
	{
		for(int j=i+1;j<n;++j)
		{
			int x=a[i],y=a[j];
			a[j]=a[n-1];//用完了 缩一个数
			a[i]=x+y;if(dfs(n-1))return 1;
			a[i]=x*y;if(dfs(n-1))return 1;
			a[i]=x-y;if(dfs(n-1))return 1;
			a[i]=y-x;if(dfs(n-1))return 1;
			if(y && x%y==0)
			{
				a[i]=x/y;
				if(dfs(n-1))return 1;
			}
			if(x && y%x==0)
			{
				a[i]=y/x;
				if(dfs(n-1))return 1;
			}
			a[i]=x;
			a[j]=y;
		}
	}
	return 0;
}
int main()
{
	while(~scanf("%s",s))
	{
		a[0]=op(s[0]);
		for(int i=1;i<4;++i)
		{
			scanf("%s",s);
			a[i]=op(s[0]);
		}
		puts(dfs(4)?"Yes":"No");
	}
	return 0;
}
