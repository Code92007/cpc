#include<bits/stdc++.h>
using namespace std;
const int N=2e3+10,M=2e6+10;
int n,a[N],mn,ans[M],c,res;
bool vis[M];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
	}
	sort(a+1,a+n+1);
	for(int i=1;i<=n;++i){
		for(int j=1;j<=sqrt(a[i]);++j){
			if(a[i]%j==0){
				if(!vis[j])ans[++c]=j,vis[j]=1;
				if((a[i]/j)!=j){
					if((a[i]/j)>=M)ans[++c]=a[i]/j;
					else if(!vis[a[i]/j])ans[++c]=a[i]/j,vis[a[i]/j]=1;
				}
			}
		}
	}
	sort(ans+1,ans+c+1);
	c=unique(ans+1,ans+c+1)-(ans+1);
	for(int i=1;i<=c;++i){
		if(ans[i]>=a[1])break;
		int x=0;
		for(int j=1;j<=n;++j){
			if(a[j]%ans[i]==0){
				x=(!x)?a[j]:__gcd(x,a[j]);
			}
		}
		res+=(x==ans[i]);
	}
	printf("%d\n",res+1);
	return 0;
}
