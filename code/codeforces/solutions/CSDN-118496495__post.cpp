#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=51,M=1255;
int n,mod,f[N][M],sum[N][M],g[N],ans[N];
//f[i][j]:长度为i 逆序对为j对的方案数 枚举最后一个值产生的逆序对数
//sum[i][j]:前缀和
//g[i]:长度为i 第一个位置p<q 保证总逆序对数p>q的方案数
//ans[i]:长度为i p<q 保证总逆序对数p>q的方案数
void add(int &x,int y){
	x+=y;
	x%=mod;
}
int main(){
	scanf("%d%d",&n,&mod);
	add(f[1][0],1);
	for(int j=1;j<M;++j){
		add(sum[1][j],1);
	}
	for(int i=2;i<=n;++i){
		for(int j=0;j<M;++j){
			add(f[i][j],sum[i-1][j]);
			if(j-i>=0)add(f[i][j],mod-sum[i-1][j-i]);
			sum[i][j]=f[i][j];
			if(j-1>=0)add(sum[i][j],sum[i][j-1]);
		}
	}
	for(int i=1;i<=n;++i){//长度为i 枚举第一位p<q
		for(int k=1;k<=i;++k){//p
			for(int l=k+1;l<=i;++l){//q
				for(int w=0;w<M;++w){//后面i-1位 p有w-(k-1)对 q少于w-(l-1)对
					if(w-(l-1)-1<0)continue;
					add(g[i],1ll*f[i-1][w-(k-1)]*sum[i-1][w-(l-1)-1]%mod);
				}
			}
		}
	}
	for(int i=2;i<=n;++i){
		add(ans[i],(g[i]+1ll*i*ans[i-1]%mod)%mod);
	}
	printf("%d\n",ans[n]);
	return 0;
}
