#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
const int maxn=2e3+10;
char s[maxn],ans[maxn];
int n,cnt;
vector<int>q;
int main()
{
	scanf("%d",&n);
	scanf("%s",s);
	for(int i=1;i<=n;++i)
	q.push_back(i);
	n--;
	while(~n)
	{
		ans[q[n/2]-1]=s[cnt++];
		q.erase(q.begin()+n/2);
		n--;
	}
	printf("%s",ans);
	return 0;
}
