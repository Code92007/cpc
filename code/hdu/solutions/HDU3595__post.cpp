#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=1e3+5;
int n,sg[maxn][maxn],step[maxn][maxn];
int getsg(int a,int b)//a>=b
{
	if(~sg[a][b])return sg[a][b];
	if(!b)return sg[a][b]=0;
	int k=a/b,r=a%b;//a=kb+r
	if(k==1)
	{
		sg[a][b]=getsg(b,a%b)^1;
		step[a][b]=step[b][a%b]+1;
		return sg[a][b];
	}
	else
	{
		step[a][b]=getsg(b,a%b)+step[b][a%b]+1;//getsg一定放在前,不然不知道step[b][a%b]
		return sg[a][b]=1;
	}
}
int main()
{
	memset(sg,-1,sizeof(sg));
	while(~scanf("%d",&n))
	{
		int a,b,mx=0;
		while(n--)
		{
		 scanf("%d%d",&a,&b);
		 if(a<b)swap(a,b);
		 getsg(a,b);
		 mx=max(step[a][b],mx);
	    }
	    puts(mx&1?"MM":"GG");
	}
	return 0;
}
