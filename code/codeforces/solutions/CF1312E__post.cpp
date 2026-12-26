#include<bits/stdc++.h>
using namespace std;
const int N=505;
int n,m,dp[N][N],a[N],f[N];
struct seg{
	int l,r;
}e[N*N];
bool operator<(seg a,seg b){
	return a.r<b.r;
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		dp[i][i]=a[i];
	}
	for(int len=2;len<=n;++len){
		for(int l=1;l+len-1<=n;++l){
			int r=l+len-1;
			dp[l][r]=-1;
			for(int k=l;k<r;++k){
				if(~dp[l][k] && dp[l][k]==dp[k+1][r]){
					dp[l][r]=dp[l][k]+1;
//					printf("[%d,%d]\n",l,r);
					e[++m]=(seg){l,r};
					break;
				}
			}
		}
	}
	sort(e+1,e+m+1);
	int now=1;
	for(int i=1;i<=n;++i){
		f[i]=f[i-1]+1;//f[i]<=i 从前面的段多加一个
		while(now<=m && e[now].r==i){
			f[i]=min(f[i],f[e[now].l-1]+1);
			now++;
		}
	}
	printf("%d\n",f[n]);
	return 0;
}
