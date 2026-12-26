#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef double db;
typedef pair<ull,ull> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=1e6+10,mod=998244353;
int n,k,Finv[N],fac[N],inv[N],f[N],sum,ans;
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
void add(int &x,int y){
	x=(x+y)%mod;
}
int main(){
    init(N-5);
    sci(n),sci(k);
    if(k==1){
    	puts("1");
    	return 0;
    }
    f[0]=sum=1;
    rep(i,1,n-1){
    	add(f[i],sum);
    	add(sum,f[i]);
    	if(i-k+1>=0)add(sum,mod-f[i-k+1]);
    	//printf("i:%d f:%d\n",i,f[i]);
    }
    rep(i,0,n-1){
    	add(ans,2ll*f[i]%mod*C(n-1,i)%mod);
    }
    ans=(ans+mod-1)%mod;
    pte(ans);
	return 0;
}
