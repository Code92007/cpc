#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<map>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=5e3+10,mod=1e9+9;
int n,a[N],x[N],m,num[N];
int dp[N],ans[N],inv[N];//dp[i]表示前i的至少一个有序的方案数 ans[i]表示前i的均无序的方案数
int c[N][N];//c[l][r]:表示[l,r]可重集全排列方案数
int main(){
	inv[1]=1;
	for(int i=2;i<N;++i){
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	}
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		x[++m]=a[i];
	}
	sort(x+1,x+m+1);
	m=unique(x+1,x+m+1)-(x+1);
	sort(a+1,a+n+1);
	for(int i=1;i<=n;++i){
		a[i]=lower_bound(x+1,x+m+1,a[i])-x;
	}
	for(int l=1;l<=n;++l){
		c[l][l-1]=1;
		memset(num,0,sizeof num);
		for(int r=l;r<=n;++r){
			num[a[r]]++;
			c[l][r]=1ll*c[l][r-1]*(r-l+1)%mod*inv[num[a[r]]]%mod;
		}
		c[l+1][l]=1;
	}
	ans[0]=1;
	for(int i=1;i<=n;++i){
		//枚举有序的首位置j 统计至少一个不合法的方案数
		for(int j=1;j<=i;++j){
			dp[i]=(dp[i]+1ll*ans[j-1]*c[j+1][i]%mod)%mod;
		}
		ans[i]=(c[1][i]-dp[i]+mod)%mod;
	}
	printf("%d\n",ans[n]);
	return 0;
}
