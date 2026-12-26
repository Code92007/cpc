#include<bits/stdc++.h>
using namespace std;
const int N=5e3+10,INF=0x3f3f3f3f;
int t,n,m;
char s[2][N];
int dp[N][N],add[N][N];
int las,now,v,x,y,len[2],st[2][26],ed[2][26];
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		for(int i=0;i<2;++i)
		{
			scanf("%s",s[i]+1);
			len[i]=strlen(s[i]+1);
			for(int j=0;j<26;++j)
			{
				st[i][j]=len[i]+1;
				ed[i][j]=0;
			}
			for(int j=1;j<=len[i];++j)
			{
				v=s[i][j]-'A';
				ed[i][v]=j;
			}
			for(int j=len[i];j>=1;--j)
			{
				v=s[i][j]-'A';
				st[i][v]=j;
			}
		}
		now=0;las=1;
		dp[now][0]=add[now][0]=0;
		dp[las][0]=add[las][0]=0;
		for(int i=0;i<=len[0];++i)
		{
			for(int j=0;j<=len[1];++j)
			{
				if(!i&&!j)continue;
				x=y=INF;
				if(i)x=dp[las][j]+add[las][j];
				if(j)y=dp[now][j-1]+add[now][j-1];
				dp[now][j]=min(x,y);
				if(i)
				{
					add[now][j]=add[las][j];
					v=s[0][i]-'A';
					if(st[0][v]==i&&st[1][v]>j)add[now][j]++;
					if(ed[0][v]==i&&ed[1][v]<=j)add[now][j]--;
				}
				else if(j)
				{
					add[now][j]=add[now][j-1];
					v=s[1][j]-'A';
					if(st[1][v]==j&&st[0][v]>i)add[now][j]++;
					if(ed[1][v]==j&&ed[0][v]<=i)add[now][j]--;
				}
			}
			swap(now,las);
		}
		printf("%d\n",dp[las][len[1]]);
	}
	return 0;
}
