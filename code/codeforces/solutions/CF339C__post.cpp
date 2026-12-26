#include<bits/stdc++.h>
using namespace std;
vector<int>a,ans;
char s[11];
int m;
bool dfs(int cnt,int l,int r,int last)
{
	if(cnt==m)return 1;
	if(cnt%2==0)
	{
		for(int i=0;i<a.size();++i)
		{
			if(a[i]==last)continue;
			if(l+a[i]<=r)continue;
			if(dfs(cnt+1,l+a[i],r,a[i]))
			{
				ans.push_back(a[i]);
				return 1;
			}
		}
	}
	else
	{
		for(int i=0;i<a.size();++i)
		{
			if(a[i]==last)continue;
			if(r+a[i]<=l)continue;
			if(dfs(cnt+1,l,r+a[i],a[i]))
			{
				ans.push_back(a[i]);
				return 1;
			}
		}
	}
	return 0;
}
int main()
{
	scanf("%s",s+1);
	scanf("%d",&m);
	for(int i=1;i<=10;++i)
	if(s[i]=='1')a.push_back(i);
	if(!dfs(0,0,0,0))puts("NO");
	else
	{
		puts("YES");
		for(int i=ans.size()-1;i>=0;--i)
		printf("%d%c",ans[i]," \n"[!i]);
	}
	return 0;
}
