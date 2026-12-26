//#include <bits/stdc++.h>
#include<iostream>
#include<vector>
#include<map>
#include<array>
#include<algorithm>
#include<queue>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
typedef long double db;
typedef long long ll;
const int N=6e6+10;
const ll mod=2933256077;
int cnt1,cnt0;
ll inv[N],fac[N],Finv[N];
char s[N];
void init(int n){ //n<N
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
}
ll C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
ll f(int n,int m){//C(n+m-1,m) x1+...+xm(xi>=0) = n
	if(n<0)return 0;
	if(!n && !m)return 1;
	if(!m)return 0;
	return C(n+m-1,m-1);
}
ll sol(){
	int cnt=0,up=strlen(s+1);
	ll ans=0;
	rep(i,1,up){
		cnt+=(s[i]=='1');
	}
	if(cnt==cnt1){
		ans=(ans+up)%mod;
	}
	int zero=0,one=0;
	rep(i,0,up-1){
		if(s[i+1]=='1')zero++;
		else one++;
		if(i){
			cnt1-=(s[i]=='1');
			cnt0-=(s[i]=='0');
		}
		//printf("cnt1:%d one:%d cnt0:%d zero:%d add:%lld\n",cnt1,one,cnt0,zero,1ll*f(cnt1,one)*f(cnt0,zero)%mod);
		ans=(ans+1ll*f(cnt1,one)*f(cnt0,zero)%mod*i%mod)%mod;
	}
	return ans;
}
int main(){
	init(6000000);
	scanf("%d%d",&cnt1,&cnt0);
	scanf("%s",s+1);
	printf("%lld\n",sol());
	return 0;
}
