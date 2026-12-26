#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5,mod=998244353;
int Finv[N],fac[N],inv[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;x=1ll*x*x%mod,n>>=1){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void init(int n){
	inv[1]=1;
	for(int i=2;i<=n;++i){
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	}
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i){
		fac[i]=1ll*fac[i-1]*i%mod;
		Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
	}
}
int C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
void add(int &x,int v,int w){
	x+=1ll*v*w%mod;
	if(x>=mod)x-=mod;
}
int main(){
	int n,k;
	scanf("%d%d",&n,&k);
	int M=4*n,K=min(k,M-1);
	init(M);
	vector<int>c(n+1),w(K+1);
	for(int i=0;i<=n;i++){
		c[i]=C(n,i);
	}
	for(int m=0;m<=K;m++){
		int v=1ll*fac[m]*fac[M-m]%mod*Finv[M]%mod;
		int b=(m==K?M-K:1);
		w[m]=1ll*b*inv[M-m]%mod*v%mod;
	}
	int ans=0,mx=min(n-1,K/4);
	for(int r=0;r<=mx;r++){
		vector<int>f(K+1),g(K+1),nf(K+1),ng(K+1);
		f[0]=1;
		for(int t=0;t<4;t++){
			fill(nf.begin(),nf.end(),0);
			fill(ng.begin(),ng.end(),0);
			int l=t*r,h=min(t*n,K-(4-t)*r);
			for(int s=l;s<=h;s++){
				int u=f[s],v=g[s];
				if(!u&&!v)continue;
				int lim=min(n,K-s-(3-t)*r);
				for(int i=r;i<=lim;i++){
					if(i==r){
						int z=u+v;
						if(z>=mod)z-=mod;
						add(ng[s+i],z,c[i]);
					}else{
						if(u&&t!=3)add(nf[s+i],u,c[i]);
						if(v)add(ng[s+i],v,c[i]);
					}
				}
			}
			f.swap(nf);
			g.swap(ng);
		}
		for(int m=4*r;m<=K;m++){
			int v=1ll*g[m]*(n-r)%mod*w[m]%mod;
			ans+=v;
			if(ans>=mod)ans-=mod;
		}
	}
	printf("%d\n",ans);
	return 0;
}
