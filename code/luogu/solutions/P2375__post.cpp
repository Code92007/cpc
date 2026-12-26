#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,M=20,mod=1e9+7;
char a[N];
int T,n,m,f[N][M],dp[N];
void getFail(){
	f[0][0]=f[1][0]=0;
	for(int i=1;i<n;i++){
		int j=f[i][0];
		while(j && a[i]!=a[j]){
			j=f[j][0];
		}
		f[i+1][0]=(a[i]==a[j]?j+1:0);
	}
	for(int i=1;i<=n;++i){
		for(int j=1;j<M;++j){
			//printf("f:%d\n",f[i][j-1]);
			f[i][j]=f[f[i][j-1]][j-1];
		}
	}
	dp[0]=0;
	for(int i=1;i<=n;i++){
		int now1=i,now2=i,num1=0,num2=0;
		for(int k=M-1;k>=0;--k){
			//printf("now1:%d now2:%d\n",now1,now2);
			if(f[now2][k]>i/2)now2=f[now2][k],num2+=1<<k;
			if(f[now1][k]>0)now1=f[now1][k],num1+=1<<k;
		}
		/*
		int j=f[i],num1=0,num2=0;
		while(j>i/2)j=f[j],num1++,num2++;
		while(j)j=f[j],num1++;
		*/
		dp[i]=num1-num2;
		//printf("dp[%d]:%d\n",i,dp[i]);
		m=1ll*m*(dp[i]+1)%mod;
	}
}
int main(){
	scanf("%d",&T);
	while(T--){
		m=1;
		scanf("%s",a);
		n=strlen(a);
		getFail();
		printf("%d\n",m);
	}
	return 0;
}
