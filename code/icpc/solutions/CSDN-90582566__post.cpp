#include<bits/stdc++.h>
#define db double
using namespace std;
const db pi=acos(-1.0);
const db eps=1e-8;
db dis2(db x,db y,db i,db j)
{
	return (x-i)*(x-i)+(y-j)*(y-j);
}
int t;
db rx,ry,r,x,y,ex,ey;
db a,b,arg1,arg2,arg3;
db res;
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%lf%lf%lf%lf%lf",&rx,&ry,&r,&x,&y);
		ex=rx;ey=ry-r;
		a=dis2(x,y,rx,ry);
		b=dis2(x,y,ex,ey);
		arg1=acos((a+r*r-b)/(2.0*sqrt(a)*r));
		arg2=acos(r/sqrt(a));
		arg3=arg1-arg2;
		if(arg3<=pi/2+eps)//切点在下半圆周
		{
			if(x<rx)res=dis2(x,y,rx-r,ry);
			else res=dis2(x,y,rx+r,ry);
			printf("%.4lf\n",sqrt(res)+pi*r/2.0);
		}
		else printf("%.4lf\n",sqrt(a-r*r)+arg3*r);
	}
	return 0;
}
