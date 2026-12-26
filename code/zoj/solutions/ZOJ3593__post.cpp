#include <iostream>
#include <cstdio>
#include <cstring>
#include <cmath>
const int maxn=3e3+10;
using namespace std;
typedef long long ll;
int t;
ll A,B,a,b;
ll extgcd(ll a,ll b,ll &x,ll &y)
{
	ll d=a;
	if(b)d=extgcd(b,a%b,y,x),y-=(a/b)*x;
	else x=1,y=0;
	return d;
}
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		ll c,d,x,y,ans=1e18;
		scanf("%lld%lld%lld%lld",&A,&B,&a,&b);
		d=extgcd(a,b,x,y);
		if(A<B)swap(A,B);c=A-B;
		if(c%d)
		{
		 puts("-1");
		 continue;
	    }
		else
		{
		  x*=(c/d);y*=(c/d);
		  a/=d;b/=d;
		  //a'x+b'y=c' (x,y)一组特解
		  ll k=(y-x)/(a+b);
		  for(ll i=k-1;i<=k+1;++i)
		  {
		  	ll xx=x+b*i,yy=y-a*i,xxx=abs(xx),yyy=abs(yy);
		  	if(xx*yy>0)ans=min(ans,max(xxx,yyy));
			else ans=min(ans,xxx+yyy);
		  }
		  printf("%lld\n",ans);
	    }
	}
	return 0;
}
