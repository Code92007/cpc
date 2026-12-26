#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
const int N=205;
char s[N],v[N];
int t,n,m,b[N],dp[N][N];
int main(){
	scanf("%d",&t);
	for(int ca=1;ca<=t;++ca){
		scanf("%s",s+1);
		n=strlen(s+1);
		s[0]='#';
		m=0;
		for(int i=1;i<=n;++i){
			if(s[i]!=s[i-1])b[++m]=1,v[m]=s[i];
			else b[m]++;
		}
		n=m;
		for(int i=1;i<=n;++i){
			dp[i][i]=3-b[i];//需要补充3-b[i]个
		}
		for(int len=2;len<=n;++len){
			for(int l=1;l+len-1<=n;++l){
				int r=l+len-1;
				dp[l][r]=n<<1;//最多2*n爆掉所有
				for(int k=l;k<r;++k){//分成两段爆掉
					dp[l][r]=min(dp[l][r],dp[l][k]+dp[k+1][r]);
				}
				if(v[l]==v[r]){
					if(b[l]+b[r]==2)dp[l][r]=min(dp[l][r],dp[l+1][r-1]+1);//再加一个会爆
					else dp[l][r]=min(dp[l][r],dp[l+1][r-1]);//b[l]+b[r]>=3 左右合在一起会爆
					if(b[l]+b[r]<=3){//<=3(1+1或1+2) 总可以保证先不炸掉最后炸
						for(int k=l+2;k<r;k+=2){//偶数项间隔的数一定相同
							if(b[k]==1){//找到一个一样的 炸掉两段后 三个合并
								dp[l][r]=min(dp[l][r],dp[l+1][k-1]+dp[k+1][r-1]);
							}
						}
					}
				}
			}
		}
		printf("Case #%d: %d\n",ca,dp[1][n]);
	}
	return 0;
}
/*
自动和手动的区别 体现在转移和记忆化的不同
1
01100101001101100110
3个出现则必爆 故答案应该是3
如果允许出现3个时可以不自动爆 允许手动引爆 可以先炸第二堆的0 再炸第五堆的1 将答案降至2
*/
