#include <bits/stdc++.h>
using namespace std;
const int N=2e7+10,mod=998244353;
int n,m,ans;
int Finv[N],fac[N],inv[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;x=1ll*x*x%mod,n>>=1)
	if(n&1)res=1ll*res*x%mod;
	return res;
}
void init(int n){ //n<N
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
	//Finv[n]=modpow(fac[n],mod-2,mod);
	//for(int i=n-1;i>=1;--i)Finv[i]=1ll*Finv[i+1]*(i+1)%mod;
}
int C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
int main(){
	init(N-5);
	scanf("%d%d",&n,&m);
	for(int a0=0;a0<3;++a0){
		if(m-a0-(n-1)<0)continue;
		for(int c2=0;c2<=n-1 && c2<=m-a0-(n-1);++c2){
			ans=(ans+1ll*C(n-1,c2)*C((m-a0-(n-1)-c2)/3+n,n)%mod)%mod;// n+1个数 n个空位
		}
	}
	printf("%d\n",ans);
	return 0;
}
/*
3 1
3 2
3 7
3 3
3 4
3 5
0
1
4
8
14
*/
