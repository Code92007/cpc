#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
using namespace std;
const double eps=1e-7;
int n;
double w,v,u,mx,mn;
//0<=yi<=w很重要,不然就不好做了QAQ
int main()
{
	while(~scanf("%d%lf%lf%lf",&n,&w,&v,&u))
	{
		for(int i=0;i<n;++i)
		{
			double x,y;
			scanf("%lf%lf",&x,&y);
			if(!i)mx=mn=x-y/u*v;//(0,0)->(0,y)的时间y/u下(x,y)以v速度到哪里了
			else mx=max(mx,x-y/u*v),mn=min(mn,x-y/u*v);
		}
		if(mx<eps||mn>-eps)printf("%.7lf\n",w/u);//直接走过 不会撞到
		else printf("%.7lf\n",w/u+mx/v);//等mx/v秒车过去了就不会被撞
	}
	return 0;
}
