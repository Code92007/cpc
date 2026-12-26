#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
using namespace std;
const int maxn=60;
int n;
int pre[maxn],in[maxn];
int lch[maxn],rch[maxn];
int build(int l1,int r1,int l2,int r2)//中序[l1,r1] 前序[l2,r2]
{
	if(l1>r1)return 0;
	int rt=pre[l2],now=l1;//根 中序现处位置
	while(in[now]!=rt)now++;
	int num=now-l1;
	lch[rt]=build(l1,now-1,l2+1,l2+num);//个数相同 保证偏移量相同即可
	rch[rt]=build(now+1,r1,l2+num+1,r2);//前序前半段是左子 后半段是右子 根左右
	return rt;
}
void bfs(int rt)
{
	queue<int>q;
	q.push(rt);
	int cnt=0;
	while(!q.empty())
	{
		rt=q.front();
		q.pop();
		if(cnt)putchar(' ');//第一个前无空格 其余都有
		printf("%d",rt);
		cnt++;
		if(rch[rt])q.push(rch[rt]);
		if(lch[rt])q.push(lch[rt]);
    }
    puts("");
}
int main()
{
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	scanf("%d",&in[i]);
	for(int i=0;i<n;++i)
	scanf("%d",&pre[i]);
	build(0,n-1,0,n-1);
	bfs(pre[0]);
	return 0;
}
