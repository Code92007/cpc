#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
using namespace std;
const int maxn=2e5+10;
deque<int>q[maxn];
int n,a[maxn],cnt;
int find(int x)
{
	int l=0,r=cnt;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(q[mid].back()<x)r=mid;//<=r的均可
		else l=mid+1;//<l的均不可
	}
	//l==r时 判l可不可
	if(l==cnt)return -1;
	return l;
}
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	{
	 scanf("%d",&a[i]);
	 int res=find(a[i]);
	 if(res==-1)q[cnt++].push_back(a[i]);
	 else q[res].push_back(a[i]);
    }
    for(int i=0;i<cnt;++i)
    {
    	printf("%d",q[i].front());
		q[i].pop_front();
		while(!q[i].empty())
		{
			printf(" %d",q[i].front());
			q[i].pop_front();
		}
		puts("");
    }
	return 0;
}
