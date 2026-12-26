#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int N=1e3+5;
int n,m,cnt;
int r[4][N][N],R[N][N];
int up[N],down[N],LEFT[N],RIGHT[N];
char s[N][N];
bool ok[N][N],vis[N][N],flag;//2 star 1 * 0 .
struct node
{
	int x,y,r;
}e[N*N];
int RR(int a,int b,int c,int d)
{
	return min(min(a,b),min(c,d));
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)
	scanf("%s",s[i]+1);
	for(int i=1;i<=n;++i)
	for(int j=1;j<=m;++j)
	{
		if(s[i][j]!='*')continue;
		if(s[i][j-1]=='*')r[0][i][j]=r[0][i][j-1]+1;//左
	}
	for(int i=1;i<=n;++i)
	for(int j=m;j>=1;--j)
	{
		if(s[i][j]!='*')continue;
		if(s[i][j+1]=='*')r[1][i][j]=r[1][i][j+1]+1;//右
	}
	for(int j=1;j<=m;++j)
	for(int i=1;i<=n;++i)
	{
		if(s[i][j]!='*')continue;
		if(s[i-1][j]=='*')r[2][i][j]=r[2][i-1][j]+1;//上
	}
	for(int j=1;j<=m;++j)
	for(int i=n;i>=1;--i)
	{
		if(s[i][j]!='*')continue;
		if(s[i+1][j]=='*')r[3][i][j]=r[3][i+1][j]+1;//下
	}
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=m;++j)
		{
			int rr=RR(r[0][i][j],r[1][i][j],r[2][i][j],r[3][i][j]);
			if(rr==0)continue;
			e[++cnt]=node{i,j,rr};
			ok[i][j]=1;
			R[i][j]=rr;
		}
	}
	memset(LEFT,0x3f,sizeof LEFT);
	for(int i=1;i<=n;++i)
	{
		for(int j=m;j>=1;--j)
		{
			if(!ok[i][j])continue;
			vis[i][j]=1;
			LEFT[i]=min(LEFT[i],j);
			for(int y=LEFT[i]-1;y>=j-R[i][j];y--)
			vis[i][y]=1;
			LEFT[i]=min(LEFT[i],j-R[i][j]);
		}
	}
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=m;++j)
		{
			if(!ok[i][j])continue;
			vis[i][j]=1;
			RIGHT[i]=max(RIGHT[i],j);
			for(int y=RIGHT[i]+1;y<=j+R[i][j];y++)
			vis[i][y]=1;
			RIGHT[i]=max(RIGHT[i],j+R[i][j]);
		}
	}
	memset(up,0x3f,sizeof up);
	for(int j=1;j<=m;++j)
	{
		for(int i=n;i>=1;--i)
		{
			if(!ok[i][j])continue;
			vis[i][j]=1;
			up[j]=min(up[j],i);
			for(int x=up[j]-1;x>=i-R[i][j];x--)
			vis[x][j]=1;
			up[j]=min(up[j],i-R[i][j]);
		}
	}
	for(int j=1;j<=m;++j)
	{
		for(int i=1;i<=n;++i)
		{
			if(!ok[i][j])continue;
			vis[i][j]=1;
			down[j]=max(down[j],i);
			for(int x=down[j]+1;x<=i+R[i][j];x++)
			vis[x][j]=1;
			down[j]=max(down[j],i+R[i][j]);
		}
	}
	for(int i=1;i<=n&&!flag;++i)
	{
		for(int j=1;j<=m&&!flag;++j)
		{
			if(s[i][j]!='*')continue;
			if(!vis[i][j])
			{
				//printf("(%d,%d)",i,j);
				flag=1;
			}
		}
	}
	if(flag)puts("-1");
	else
	{
		printf("%d\n",cnt);
		for(int i=1;i<=cnt;++i)
		printf("%d %d %d\n",e[i].x,e[i].y,e[i].r);
	}
	return 0;
}
