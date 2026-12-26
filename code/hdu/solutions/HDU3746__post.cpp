#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
char t[100005];
int net[100005];
int m;
void kmppre()
{
	int i=0,j;
	j=net[0]=-1;
	while(i<m)
	{
		while(j!=-1&&t[i]!=t[j])j=net[j];
		net[++i]=++j;
	}
}
int main()
{
	int T;
	scanf("%d",&T);
	while(T--)
	{
		scanf("%s",t);
		m=strlen(t);
		kmppre();
		//易知next数组后挪len位，即len位一周期，故循环节长度为len
		int len=m-net[m];
		if(len!=m&&m%len==0)puts("0");
		//这里并不知道什么情况下next[m]会大于len
		//等于时可归并为第一类
		//无需深究，只需%一次让减数小于len即可
		else printf("%d\n",len-net[m]%len);
	}
	return 0;
}
