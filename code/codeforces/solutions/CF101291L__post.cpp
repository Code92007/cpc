#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
using namespace std;
const int INF=0x3f3f3f3f;
struct node
{
	int x,y;
}a[3],tmp;
int sum,op;
bool flag;
int main()
{
	for(int i=0;i<3;++i)
	{
	  scanf("%d%d",&a[i].x,&a[i].y);
	  sum+=a[i].x*a[i].y;
    }
    op=-1;
    int r=sqrt(sum);
    if(r*r!=sum)return puts("NO"),0;
    else
    {
    	for(int i=0;i<3;++i)
    	{
    		if(a[i].x==r||a[i].y==r)
    		{
    			op=i;
    			break;
    		}
    	}
    	if(op==-1)return puts("NO"),0;
    	for(int i=0;i<2;++i)
    	{
    		if(i==op)continue;
    		if(a[i].x==a[3-i-op].x)
    		{
    			tmp.x=a[i].x;
    			tmp.y=a[i].y+a[3-i-op].y;
    		}
    		if(a[i].y==a[3-i-op].y)
    		{
    			tmp.x=a[i].x+a[3-i-op].x;
    			tmp.y=a[i].y;
    			//printf("%d %d\n",tmp.x,tmp.y)
    		}
    		if(a[i].x==a[3-i-op].y)
    		{
    			tmp.x=a[i].x;
    			tmp.y=a[i].y+a[3-i-op].x;
    		}
    		if(a[i].y==a[3-i-op].x)
    		{
    			tmp.x=a[i].y;
    			tmp.y=a[i].x+a[3-i-op].y;
    		}
    	}
    	if(tmp.x==r&&a[op].x==r&&tmp.y+a[op].y==r)flag=1;
    	if(tmp.y==r&&a[op].y==r&&tmp.x+a[op].x==r)flag=1;
    	if(tmp.x==r&&a[op].y==r&&tmp.y+a[op].x==r)flag=1;
    	if(tmp.y==r&&a[op].x==r&&tmp.x+a[op].y==r)flag=1;
    	if(flag)puts("YES");
        else puts("NO");
    }
	return 0;
}
