#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,mod=1e9+7;
int n,phi[N],ans;
int gcd(int x,int y){
	return !y?x:gcd(y,x%y);
}
int lcm(int x,int y){
	int g=gcd(x,y);
	return 1ll*(x/g)*y%mod;
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		phi[i]=i;
	}
	for(int i=1;i<=n;++i){
		for(int j=i+i;j<=n;j+=i){
			phi[j]-=phi[i];
		}
	}
	for(int g=1;g<=n;++g){
		for(int ab=g+g;ab<n;ab+=g){
			int c=n-ab;
			ans=(ans+1ll*lcm(c,g)*phi[ab/g]%mod)%mod;
		}
	}
	printf("%d\n",ans);
	return 0;
}
