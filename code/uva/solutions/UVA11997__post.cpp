#include<bits/stdc++.h>
using namespace std;
const int maxn=755;
int k;
int a[maxn],b[maxn];
struct node
{
	int v,pos;
	node(){}
	node(int vv,int p):v(vv),pos(p){}
}t;
bool operator<(node c,node d)
{
	return c.v+b[c.pos]>d.v+b[d.pos];
}
priority_queue<node>q;
void unite()
{
	while(!q.empty())q.pop();
	for(int j=0;j<k;++j)
	q.push(node(a[j],0));//a的数值 b的下标
	int cnt=0;
	while(!q.empty()&&cnt<k)
	{
		t=q.top();q.pop();
		//b只有这个下标被取了 下一个才有被取的可能
		a[cnt++]=t.v+b[t.pos];
		if(t.pos+1<k)q.push(node(t.v,t.pos+1));
	}
}
int main()
{
	while(~scanf("%d",&k))
	{
		for(int j=0;j<k;++j)
		scanf("%d",&a[j]);
		sort(a,a+k);
		for(int i=1;i<k;++i)
		{
			for(int j=0;j<k;++j)
			scanf("%d",&b[j]);
			sort(b,b+k);
			unite();
		}
		for(int i=0;i<k;++i)
		printf("%d%c",a[i],i==k-1?'\n':' ');
	}
	return 0;
}
