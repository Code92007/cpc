// Problem: F2. Small Permutation Problem (Hard Version)
// Contest: Codeforces - Pinely Round 3 (Div. 1 + Div. 2)
// URL: https://codeforces.com/contest/1909/problem/F2
// Memory Limit: 256 MB
// Time Limit: 2000 ms
//
// Powered by CP Editor (https://cpeditor.org)

#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=2e5+10,mod=998244353;
int t,n,a[N];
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
//h*w的矩形选k个数的方案数
int f(int h,int w,int k){
	//if(!k)return 1;
	return 1ll*C(h,k)*C(w,k)%mod*fac[k]%mod;
}
int sol(){
	sci(n);
	int las=0,ans=1;
	rep(i,1,n){
		sci(a[i]);
	}
	if(a[n]==-1)a[n]=n;
	if(a[n]!=n)return 0;
	rep(i,1,n){
		if(a[i]==-1)continue;
		if(a[i]>i || a[i]<a[las])return 0;
		int v=a[i]-a[las];
		int w1=i-las,h1=las-a[las],h2=i-las,w2=i-a[las];
		//printf("i:%d v:%d h1:%d w1:%d h2:%d w2:%d\n",i,v,h1,w1,h2,w2);
		int sum=0;
		rep(j,0,v){
			sum=(sum+1ll*f(h1,w1,j)*f(h2,w2-j,v-j)%mod)%mod;
		}
		ans=1ll*ans*sum%mod;
		las=i;
	}
	return ans;
}
int main(){
	init(2e5);
	sci(t); // t=1
	while(t--){
		pte(sol());
	}
	return 0;
}
