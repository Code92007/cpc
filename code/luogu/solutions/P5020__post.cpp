#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=105,M=25005;
int t,n,a[N],cnt;
bool dp[M];
int main(){
	scanf("%d",&t);
	while(t--){
		cnt=0;
		scanf("%d",&n);
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
		}
		sort(a+1,a+n+1);
		memset(dp,0,sizeof dp);
		dp[0]=1;
		for(int i=1;i<n;++i){
		    if(!dp[a[i]]){
			    for(int j=a[i];j<M;j++){
			    	dp[j]|=dp[j-a[i]];
			    }
            }
			if(dp[a[i+1]]){
				cnt++;
			}
		}
		printf("%d\n",n-cnt);
	}
	return 0;
}
