#include<bits/stdc++.h>
using namespace std;
const int mod=998244353,N=2e5+10;
int t,op,n,m,l,r,w,now,ans;
int fac[N],finv[N];
struct node{
	int w,l,r,num;
};
int C(int n,int m){
	if(n<0 || m<0 || n<m)return 0;
	return 1ll*fac[n]*finv[m]%mod*finv[n-m]%mod;
}
vector<node>q;
int cal(node &x,int l,int r){
	int ans=0,add=now-x.num,w=x.w;//已经被add过几次了 再做一次前缀和
	//+ [max(x.l,l),r]
	ans=(ans+mod-1ll*C(l-x.l+add,l-x.l-1)*w%mod)%mod;
	ans=(ans+1ll*C(r-x.l+1+add,r-x.l)*w%mod)%mod;
	//-[max(x.r+1,l),r]
	ans=(ans+mod-1ll*C(l-x.r-1+add,l-x.r-2)*(mod-w)%mod)%mod;
	ans=(ans+1ll*C(r-x.r+add,r-x.r-1)*(mod-w)%mod)%mod;
	//printf("ans:%d\n",ans);
	return ans;
}
int main(){
	finv[0]=finv[1]=1;
	for(int i=2;i<N;++i){
		finv[i]=1ll*(mod-mod/i)*finv[mod%i]%mod;
	}
	fac[0]=fac[1]=1;
	for(int i=2;i<N;++i){
		finv[i]=1ll*finv[i-1]*finv[i]%mod;
		fac[i]=1ll*fac[i-1]*i%mod;
	}
	scanf("%d",&t);
	while(t--){
		q.clear();
		now=0;
		scanf("%d%d",&n,&m);
		while(m--){
			scanf("%d",&op);
			if(op==1){
				scanf("%d%d%d",&l,&r,&w);
				q.push_back(node{w,l,r,now});
			}
			else if(op==2){
				now++;
			}
			else if(op==3){
				scanf("%d%d",&l,&r);
				ans=0;
				for(auto &x:q){
					ans=(ans+cal(x,l,r))%mod;
				}
				printf("%d\n",ans);
			}
		}
	}
	return 0;
}
/*
1 1 1
1 2 3 4 C(2,1)
1 3 6 9 C(3,1) C(4,2)
1 4 10 14 C(4,1) C(5,2)
*/
