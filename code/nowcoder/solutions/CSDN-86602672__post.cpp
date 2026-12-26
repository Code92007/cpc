#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
using namespace std;
const int maxn=1e5+10;
int n,p[maxn],low,ans[maxn],front;
int main()
{
   scanf("%d",&n);
   for(int i=1;i<=n;++i)
   scanf("%d",&p[i]);
   low=p[1],ans[p[1]]=++front;
   for(int i=2;i<n;++i)
   {
   	if(p[i]>low)continue;
   	low=p[i];
   	ans[p[i]]=++front;
   }
   for(int i=1;i<=n;++i)
   {
   	if(!ans[i])ans[i]=++front;
    printf("%d%c",ans[i],i==n?'\n':' ');
   }
   return 0;
}
