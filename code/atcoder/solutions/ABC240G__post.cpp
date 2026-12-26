#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
const int N=1e7+10;
int Finv[N],fac[N],inv[N];
int n,x,y,z,ans;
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
//x步恰在某一维走y步
int cal(int x,int y){
	if(x<y || ((x-y)&1))return 0;
	return C(x,(x+y)/2);
}
//x步恰在某一维走y步且另一维走z步
int cal2(int x,int y,int z){
	if(x<y+z || ((x-y-z)&1))return 0;
	return 1ll*cal(x,y+z)*cal(x,abs(y-z))%mod;
}
int main(){
    init(N-5);
    scanf("%d%d%d%d",&n,&x,&y,&z);
    x=abs(x);y=abs(y);z=abs(z);
    if(x+y+z>n || ((n-x-y-z)&1)){
    	puts("0");
    	return 0;
    }
    //枚举x这维用多少步 剩下的步数交给y和z
    for(int i=0;i<=n;++i){
    	ans=(ans+1ll*C(n,i)*cal(i,x)%mod*cal2(n-i,y,z)%mod)%mod;
    }
    printf("%d\n",ans);
	return 0;
}
