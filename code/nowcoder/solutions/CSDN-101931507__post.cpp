#include <bits/stdc++.h>
using namespace std;
const int N=110;
char s[N],t[N];
bool dp[N][N][N];
int len1,len2;
int main()
{
	scanf("%s%s",s,t);
	len1=strlen(s),len2=strlen(t);
	dp[0][0][0]=1;
	for(int i=0;i<len1;++i)
	{
		for(int j=0;j<len2;++j)
		{
			for(int k=0;k<=len1/2;++k)
			{
				if(!dp[i][j][k])continue;
				//不删的充要条件
				if(k==0&&s[i]==t[j])dp[i+1][j+1][k]=1;
				//上述二者不满其一 表示这位必删
				if(s[i]=='(')dp[i+1][j][k+1]=1;
				else if(k)dp[i+1][j][k-1]=1;
			}
		}
	}
	puts(dp[len1][len2][0]?"Possible":"Impossible");
	return 0;
}
