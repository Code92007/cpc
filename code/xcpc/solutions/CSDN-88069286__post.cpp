#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
const int maxn=46;
int t,f[maxn]={1,0};//系数矩阵
ll c;
ll a,b,x,y,ansx,ansy;
ll extgcd(ll a,ll b,ll &x,ll &y)
{
	ll d=a;
	if(b)d=extgcd(b,a%b,y,x),y-=(a/b)*x;
	else x=1,y=0;
	return d;
}
int main()
{
	for(int i=2;i<maxn;++i)
	f[i]=f[i-1]+f[i-2];
	scanf("%d",&t);
	while(t--)
	{
	 scanf("%lld",&c);
	 ansx=ansy=1e18;
	 for(int i=0;i<maxn-1;++i)
	 {
	  a=f[i];b=f[i+1];
	  //printf("%lld %lld\n",a,b);
	  ll d=extgcd(a,b,x,y);
	  if(c%d)continue;
	  x*=(c/d);y*=(c/d);
	  a/=d;b/=d;
	  ll k=(y-x)/(a+b);
	  if(x>y&&(y-x)%(a+b))k--;//近零取整,负的得-1
	  x+=k*b,y-=k*a;
	  if(x>0&&y>0&&y<ansy)
	  ansx=x,ansy=y;
     }
	 printf("%lld %lld\n",ansx,ansy);
    }
	return 0;
}
