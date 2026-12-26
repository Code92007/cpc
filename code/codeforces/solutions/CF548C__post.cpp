#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
typedef long long ll;
ll m,h[3],a[3],x[3],y[3];
ll cnt[3],cyc[3];
ll nxt(ll now,ll a,ll b){
	return (1ll*a*now+b)%m;
}
void extgcd(ll a,ll b,ll &x,ll &y){
	ll d=a;
	if(b)extgcd(b,a%b,y,x),y-=(a/b)*x;
	else x=1,y=0;
}
ll cal(){
	cnt[1]=cnt[2]=2*m+5;
	for(int i=1;i<=2*m;++i){
		for(int j=1;j<=2;++j){
			h[j]=nxt(h[j],x[j],y[j]);
			if(h[j]==a[j]){
				if(cnt[j]>i)cnt[j]=i;
				else if(!cyc[j])cyc[j]=i-cnt[j];
			}
		}
		if(h[1]==a[1] && h[2]==a[2]){
			return i;
		}
	}
	if(cnt[1]>m || cnt[2]>m)return -1;
	if(!cyc[1] || !cyc[2])return -1; //1->2->4->8->0->0 (%16) 则2只出现一次
	if(cnt[2]<cnt[1]){
		swap(cnt[1],cnt[2]);
		swap(cyc[1],cyc[2]);
	}
	ll dif=cnt[2]-cnt[1];
	ll g=__gcd(cyc[1],cyc[2]);
	if(dif%g)return -1;
	dif/=g;cyc[1]/=g;cyc[2]/=g;
	ll x,y;
	extgcd(cyc[1],cyc[2],x,y);
	y*=dif;
	y=(y%cyc[1]+cyc[1])%cyc[1];
	if(y)y-=cyc[1];//y <=0的最大非正数
	y=-y;
	return cnt[2]+cyc[2]*g*y;
}
int main(){
	scanf("%lld",&m);
	scanf("%lld%lld",&h[1],&a[1]);
	scanf("%lld%lld",&x[1],&y[1]);
	scanf("%lld%lld",&h[2],&a[2]);
	scanf("%lld%lld",&x[2],&y[2]);
	//printf("x1:%lld k1:%lld x2:%lld k2:%lld\n",cnt[1],cyc[1],cnt[2],cyc[2]);
	printf("%lld\n",cal());
	return 0;
}
