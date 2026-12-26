#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,mod=1e9+7;
int t,n,k,ans,now,fac[N],finv[N];
void init(){
	fac[0]=finv[0]=fac[1]=finv[1]=1;
	for(int i=2;i<N;++i){
		finv[i]=1ll*(mod-mod/i)*finv[mod%i]%mod;
		fac[i]=1ll*fac[i-1]*i%mod;
	}
	for(int i=2;i<N;++i){
		finv[i]=1ll*finv[i-1]*finv[i]%mod;
	}
}
int C(int n,int m){
	if(n<0 || m<0 || n<m)return 0;
	return 1ll*fac[n]*finv[n-m]%mod*finv[m]%mod;
}
int invC(int n,int m){
	if(n<0 || m<0 || n<m)return 0;
	return 1ll*finv[n]*fac[n-m]%mod*fac[m]%mod;
}
int main(){
	init();
	scanf("%d",&t);
	while(t--){
		scanf("%d%d",&n,&k);
		ans=0;
		for(int i=1;i<=n;++i){
			if(n-(i-1)*(k-1)<i)break;
			ans=(ans+1ll*C(n-(i-1)*(k-1),i)*invC(n,i)%mod)%mod;
		}
		printf("%d\n",(ans+1)%mod);
	}
	return 0;
}
