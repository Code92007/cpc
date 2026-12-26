#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10,mod=1e9+7;
typedef pair<int,int> P;
#define fi first
#define se second
int n,q,x,y,l,r,lasans;
int a[N],inv[N];
//空间 log(2e5)质因子个数*log(1e5)一条链*n 18*17*1e5
int root[N],ls[200*N],rs[200*N],lcm[200*N],mxp[N],rig[N],c;
vector<P>p[N],now[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
void upd(int l,int r,int &cur,int las,int pos,int v){
	cur=++c;
    ls[cur]=ls[las];rs[cur]=rs[las];
    lcm[cur]=1ll*lcm[las]*v%mod;
	if(l==r){
        return;
	}
	int mid=(l+r)/2;
	if(pos<=mid)upd(l,mid,ls[cur],ls[las],pos,v);
	else upd(mid+1,r,rs[cur],rs[las],pos,v);
}
int ask(int cur,int l,int r,int ql,int qr){
    if(!cur){
        return 1;
    }
    if(ql<=l && r<=qr){
    	return lcm[cur];
    }
    int mid=(l+r)/2,res=1;
    if(ql<=mid)res=1ll*res*ask(ls[cur],l,mid,ql,qr)%mod;
    if(qr>mid)res=1ll*res*ask(rs[cur],mid+1,r,ql,qr)%mod;
    return res;
}
int main(){
	inv[1]=1;
	lcm[0]=1;
	for(int i=2;i<N;++i){
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
		if(!mxp[i]){
			for(int j=i;j<N;j+=i){
				mxp[j]=i;
			}
		}
	}
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		root[i]=root[i-1];
		for(int v=a[i];v!=1;){
			int x=v,pc=1;
			while(x%mxp[v]==0){
				x/=mxp[v];
				pc*=mxp[v];
				if(rig[pc]){
					upd(1,n,root[i],root[i],rig[pc],inv[mxp[v]]);
				}
				rig[pc]=i;
			}
			upd(1,n,root[i],root[i],rig[pc],pc);
			v=x;
		}
	}
	scanf("%d",&q);
	while(q--){
		scanf("%d%d",&x,&y);
		l=(lasans+x)%n+1;r=(lasans+y)%n+1;
		if(l>r)swap(l,r);
		printf("%d\n",lasans=ask(root[r],1,n,l,r));
	}
    return 0;
}
