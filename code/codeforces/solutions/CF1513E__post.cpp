#include<iostream>
#include<cstdio>
#include<map>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;
const int mod=1e9+7,N=1e5+10;
int n,a[N],cnt,fac[N],finv[N],ans;
ll sum,eq;
vector<int>lb,ub,all;
int C(int n, int m){
	if(n<m || n<0 || m<0)return 0;
	return 1ll*fac[n]*finv[m]%mod*finv[n-m]%mod;
}
int cal(vector<int> &x){
	sort(x.begin(),x.end());
	int sz=x.size();
	int cnt=0,ans=fac[sz],lasv=-1;
	for(int i=0;i<sz;++i){
		if(x[i]!=lasv){
			ans=1ll*ans*finv[cnt]%mod;
			cnt=1;
		}
		else{
			cnt+=1;
		}
		lasv=x[i];
	}
	ans=1ll*ans*finv[cnt]%mod;
	return ans;
}
int main(){
	scanf("%d",&n);
	fac[0]=finv[0]=finv[1]=1;
	for(int i=1;i<=n;++i){
		if(i>=2)finv[i]=1ll*(mod-mod/i)*finv[mod%i]%mod;
		scanf("%d",&a[i]);
		sum+=a[i];
	}
	if(sum%n){
		puts("0");
		return 0;
	}
	sum/=n;
	for(int i=1;i<=n;++i){
		fac[i]=1ll*fac[i-1]*i%mod;
		finv[i]=1ll*finv[i-1]*finv[i]%mod;
		if(a[i]<sum)lb.push_back(a[i]);
		else if(a[i]>sum)ub.push_back(a[i]);
		else eq++;
		all.push_back(a[i]);
	}
	if((int)lb.size()<=1 || (int)ub.size()<=1){
		ans=cal(all);
	}
 	else{
        ans=2ll*cal(lb)*cal(ub)%mod*C(n,eq)%mod;
	}
	printf("%d\n",ans);
    return 0;
}
/*
4
0 4 0 4
*/
