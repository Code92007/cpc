#include<bits/stdc++.h>
using namespace std;
const int N=65;
typedef long long ll;
int t,c;
ll d,k,x,a[N],sum[N],now,cur;
int main(){
	cin>>t;
	while(t--){
		cin>>d>>k>>x;
		a[0]=1;
		sum[0]=1;cur=0;
		for(int i=1;i<=d;++i){
			a[i]=1ll*a[i-1]*k;
			sum[i]=sum[i-1]+a[i];
		}
		ll ans=sum[d];
		for(int i=0;i<=d;++i){
			ll sum2=sum[i]-x,now=sum[i],cur=(i<d);
			if(sum2<0)continue;
			while(sum2>0){
				ll nex=(now-1)/k;
				cur+=sum2/nex;
				//printf("sum:%lld nex:%lld cur:%lld\n",sum,nex,cur);
				sum2%=nex;
				now=nex;
			}
			ans=min(ans,cur);
		}
		cout<<ans<<endl;
	}
	return 0;
}
