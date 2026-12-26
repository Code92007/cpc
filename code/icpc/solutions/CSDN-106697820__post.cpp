#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int N=1e5+10;
int t;
int sum[N],pre[N],suf[N];
int fac[N],finv[N];
ll x,y,res;
int modpow(int x,int n,int p){
	int res=1;
	for(;n;x=1ll*x*x%p,n>>=1)
	if(n&1)res=1ll*res*x%p;
	return res;
}
//已知f[0]到f[mx] 求f[n]
int cal(int *f,int mx,int n){
	if(n<=mx)return f[n];
    int ans=0;
	pre[0]=suf[mx]=1;
	for(int i=1;i<=mx;++i)
	pre[i]=1ll*(n-i+1)%mod*pre[i-1]%mod;
	for(int i=mx;i>=1;--i)
	suf[i-1]=1ll*(n-i)%mod*suf[i]%mod;
	for(int i=0;i<=mx;++i){
		int sg=(mx-i)&1?-1:1;
		ans=ans+1ll*sg*pre[i]%mod*suf[i]%mod*finv[i]%mod*finv[mx-i]%mod*f[i]%mod;
		if(ans>=mod)ans-=mod;
		if(ans<0)ans+=mod;
	}
    return ans;
}
void init(){
	fac[0]=1;
	for(int i=1;i<N;++i)
	fac[i]=1ll*fac[i-1]*i%mod;
	finv[N-1]=modpow(fac[N-1],mod-2,mod);
	for(int i=N-1;i>=1;--i)
	finv[i-1]=1ll*finv[i]*i%mod;
}
ll cal(ll l,ll r,int a){//[l,r]里有多少%4==a
    ll y=(r-a+4)/4,x=(l-1-a+4)/4;//和0对齐 +4是为了统一r<a的情况 找找规律
    return (y-x+mod)%mod;
}
int main(){
    init();
    scanf("%d%lld%lld",&t,&x,&y);
    sum[0]=0;
    for(int i=1;i<=t+1;++i){//t+1次多项式 代入0到t+1次幂 共t+2个值
        sum[i]=(sum[i-1]+(1ll*modpow(2*i,t+1,mod)-2*i+mod)%mod*modpow(2*i-1,mod-2,mod)%mod)%mod;
    }
    res=(cal(sum,t+1,y/2)-cal(sum,t+1,(x-1)/2)+mod)%mod;
    res=(res+t*cal(x,y,1)%mod)%mod;//不管k为何值 i%4==1 都有(i^k)%4==1 呈 1 1 1 1分布
    res=(res+cal(x,y,2)%mod)%mod;//仅有k=1时 i%4==2 有(i^k)%4==2 呈 2 0 0 0 分布
    res=(res+t/2*cal(x,y,3)%mod)%mod;//i%4==3 都有(i^k)%4==1 呈 3 1 3 1分布
    printf("%lld\n",res);
    return 0;
}
