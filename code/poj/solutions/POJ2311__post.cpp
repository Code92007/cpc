#include<iostream>
#include<cstdio>
#include<cstring>
#include<set>
using namespace std;
int r,c;
int dp[205][205];
int sg(int w,int h)
{
	if(~dp[w][h])return dp[w][h];
	set<int>q;
	for(int i=2;w-i>=2;++i)
	q.insert(sg(i,h)^sg(w-i,h));
	for(int j=2;h-j>=2;++j)
	q.insert(sg(w,j)^sg(w,h-j));
    int res=0;
	while(q.count(res))res++;
	return dp[w][h]=res;
}
int main()
{
	memset(dp,-1,sizeof dp);
	while(~scanf("%d%d",&r,&c))
	puts(sg(r,c)?"WIN":"LOSE");
	return 0;
}
