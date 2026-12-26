#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10,mod=998244353;
int a[N],b[N],t,n,cnt,ans,zero,one;
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		cnt=ans=zero=one=0;
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			zero+=(!a[i]);
		}
		for(int i=1;i<=zero;++i){
			one+=a[i];
		}
		for(int i=1;i<=one;++i){
			ans=(ans+modpow(1ll*i*i%mod,mod-2,mod))%mod;
		}
		ans=1ll*n*(n-1)/2%mod*ans%mod;
		printf("%d\n",ans);
	}
	return 0;
}
