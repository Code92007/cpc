#include<iostream>
#include<cstring>
#include<cstdio>
#include<queue>
using namespace std;
char t[1000005];
int net[1000005];
int m;
queue<int>q;
void kmppre()
{
	int i=0,j=net[0]=-1;
	m=strlen(t);
	while(i<m)
	{
		while(j!=-1&&t[i]!=t[j])j=net[j];
		net[++i]=++j;
	}
	int k=m;
	while(k>0)
	{
		k=net[k];
		q.push(k);
	}
}
int main()
{
	int T,num;
	scanf("%d",&T);
	for(int i=1;i<=T;++i)
	{
	    scanf("%s",t);
		kmppre();
		num=0;
		printf("Case #%d: %d\n",i,q.size());
		while(!q.empty())
		{
			if(!num)printf("%d",m-q.front());
			else printf(" %d",m-q.front());
			num++;
			q.pop();
		}
		puts("");
	}
	return 0;
}
