#include <iostream>
//#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll modpow(ll x,ll n,ll mod){ll res=1;for(;n;n>>=1,x=x*x%mod)if(n&1)res=res*x%mod;return res;}
const int mod=1e9+7;
const int N=1e6+10;
bool ok[N];
int prime[N],phi[N],two[N],cnt;
int n,k,Finv[N],fac[N],inv[N];
void init(int n){
    inv[1]=1;two[0]=1;
    for(int i=2;i<=n;++i)inv[i]=(1ll*(mod-mod/i)*inv[mod%i])%mod;
    fac[0]=Finv[0]=1;
    for(int i=1;i<=n;++i)two[i]=2ll*two[i-1]%mod,fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
}
int C(int n,int m){
    if(m<0||m>n)return 0;
    return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
int cal(int n){
    int res=0;
    for(int k=0;k<=n/2;++k){//枚举有多少个空位
    	if((n-k)%2==0){
	        int v=1ll*(C(n-k,k)+C(n-k-1,k-1))%mod%mod;
			res=(res+2ll*v*fac[n-k])%mod;
		}
	}
    return res;
}
int main(){
    init(N-5);
    scanf("%d",&n);
	printf("%d\n",cal(n));
    return 0;
}
