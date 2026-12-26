#include<bits/stdc++.h>
using namespace std;
const int N=105;
int dp[N][N][N],nex[N],ans;
char s[N],t[N],w[N],res[2*N];
int n,m,p,x,y,z,nx,ny,nz;
struct node
{
	int x,y,z;
}pre[N][N][N],now;
void kmppre(char u[],int len)
{
	int i=0,j=nex[0]=-1;
	while(i<len)
	{
		while(j!=-1&&u[i]!=u[j])j=nex[j];
		nex[++i]=++j;
	}
}
bool upd(int &x,int y)
{
	if(x<y){x=y;return 1;}
	return 0;
}
int main()
{
	scanf("%s%s%s",s+1,t+1,w);
	n=strlen(s+1),m=strlen(t+1),p=strlen(w);
	kmppre(w,p);
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=m;++j)
		{
			for(int k=0;k<p;++k)
			{
				if(upd(dp[i][j][k],dp[i-1][j][k]))
					pre[i][j][k]=node{i-1,j,k};
				if(upd(dp[i][j][k],dp[i][j-1][k]))
					pre[i][j][k]=node{i,j-1,k};
				if(s[i]==t[j])
				{
					int now=k;
					while(now!=-1&&s[i]!=w[now])now=nex[now];
					if(upd(dp[i][j][now+1],dp[i-1][j-1][k]+1))
						pre[i][j][now+1]=node{i-1,j-1,k};
				}
			}
		}
	}
	for(int k=0;k<p;++k)
	{
		if(upd(ans,dp[n][m][k]))
			now=node{n,m,k};
	}
	if(!ans)printf("%d\n",ans);
	else
	{
		res[ans--]='\0';
		x=now.x,y=now.y,z=now.z;
		for(;x>=1&&y>=1;)
		{
			nx=pre[x][y][z].x;
			ny=pre[x][y][z].y;
			nz=pre[x][y][z].z;
			if(nx<x&&ny<y)res[ans--]=s[x];
			x=nx,y=ny,z=nz;
		}
		printf("%s\n",res);
	}
	return 0;
}
