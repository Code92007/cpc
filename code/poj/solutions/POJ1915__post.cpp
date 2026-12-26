#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
using namespace std;
int vis[305][305];
int step[305][305];
int sx,sy,ex,ey,n,ans;
int pos[8][2]={2,1,1,2,2,-1,1,-2,-1,2,-2,1,-2,-1,-1,-2};
struct node
{
	int x,y,step;
	node(){}
	node(int xx,int yy,int ss):x(xx),y(yy),step(ss){}
};
bool ok(int x,int y)
{
	if(x<0||x>=n||y<0||y>=n)return 0;
	return 1;
}
int bfs()
{
  queue<node>q;
  node a(sx,sy,0),b(ex,ey,0);
  step[sx][sy]=0;vis[sx][sy]=1;
  step[ex][ey]=0;vis[ex][ey]=2;
  q.push(a);
  q.push(b);
  while(!q.empty())
  {
  	a=q.front();
  	q.pop();
  	//printf("(%d,%d) step:%d\n",a.x,a.y,a.step);
  	for(int i=0;i<8;++i)
  	{
  		node temp=a;
  		temp.x+=pos[i][0];
  		temp.y+=pos[i][1];
  		if(!ok(temp.x,temp.y))continue;
  		if(vis[temp.x][temp.y]!=vis[a.x][a.y]&&vis[temp.x][temp.y]&&vis[a.x][a.y])
  		return step[temp.x][temp.y]+step[a.x][a.y]+1;
  		if(vis[temp.x][temp.y])continue;
		step[temp.x][temp.y]=step[a.x][a.y]+1;
  		vis[temp.x][temp.y]=vis[a.x][a.y];
  		q.push(node(temp.x,temp.y,step[temp.x][temp.y]));
  	}
  }
  return 0;
}
int main()
{
	int T;
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d",&n);
		scanf("%d%d%d%d",&sx,&sy,&ex,&ey);
		memset(vis,0,sizeof vis);
		memset(step,0,sizeof step);
		printf("%d\n",bfs());
	}
}
