#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N=3e5+10,mod=998244353;
int n,l[N],r[N],ans;
struct node{
	int cs,cov;
	node(){
		cs=0;cov=-1;
	}
}tr[N*4];
void up(int p){
	tr[p].cs=tr[p<<1].cs+tr[p<<1|1].cs;
}
void bld(int p,int l,int r){
	tr[p].cs=tr[p].cov=0;
	if(l==r){
		return;
	}
	int mid=(l+r)>>1;
	bld(p<<1,l,mid);
	bld(p<<1|1,mid+1,r);
	up(p);
}
void psd(int p,int l,int r){
	if(tr[p].cov){
		int mid=(l+r)/2;
		tr[p<<1].cs=mid-l+1;
		tr[p<<1|1].cs=r-mid;
		tr[p<<1].cov=tr[p].cov;
		tr[p<<1|1].cov=tr[p].cov;
		tr[p].cov=0;
	}
}
void upd(int p,int l,int r,int ql,int qr){
	if(ql<=l&&r<=qr){
		tr[p].cs=r-l+1;
		tr[p].cov=1;
		return;
	}
	psd(p,l,r);
	int mid=(l+r)>>1;
	if(ql<=mid)upd(p<<1,l,mid,ql,qr);
	if(qr>mid)upd(p<<1|1,mid+1,r,ql,qr);
	up(p);
}
int ask(int p,int l,int r,int ql,int qr) {
	 if(ql<=l&&r<=qr)return tr[p].cs;
	 psd(p,l,r);
	 int res=0,mid=(l+r)>>1;
	 if(ql<=mid)res+=ask(p<<1,l,mid,ql,qr);
	 if(qr>mid)res+=ask(p<<1|1,mid+1,r,ql,qr);
	 return res;
}
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
int main(){
	scanf("%d",&n);
	int inv=modpow(3,mod-2,mod),three=1;
	for(int i=1;i<=n;++i){
		scanf("%d%d",&l[i],&r[i]);
		if(i<=n-2)three=3ll*three%mod;
	}
	bld(1,0,3e5);
	for(int i=n;i>=1;--i){
		upd(1,0,3e5,l[i],r[i]);
		if(i==2)continue;
		//ans=(ans+1ll*three[max(0,i-3)]*two[n-i+1]%mod*ask(1,1,n,1,n)%mod)%mod;// /3*2
		if(i>1)three=1ll*three*inv%mod;
		three=2ll*three%mod;
		//printf("ask:%d\n",ask(1,0,3e5,0,3e5));
		ans=(ans+1ll*three*ask(1,0,3e5,0,3e5)%mod)%mod;
	}
	printf("%d\n",ans);
	return 0;
}
