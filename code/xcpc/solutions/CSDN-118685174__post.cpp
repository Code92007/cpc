#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10;
const ll mx=1e9+1,all=2ll*mx;
int n,a[N],d[N],x,y,l[N],r[N];
ll lef,rig,lb,rb;
int main(){
	scanf("%d%lld%lld",&n,&lef,&rig);
	lef--;rig--;
	for(int i=0;i<n;++i){
		scanf("%d",&a[i]);
	}
	for(int i=0;i<n;++i){
		scanf("%d",&d[i]);
		if(d[i]==0)l[x++]=a[i];
	}
	for(int i=n-1;i>=0;--i){
		if(d[i]==1)l[x++]=2ll*mx-a[i],r[y++]=mx-a[i];
	}
	for(int i=0;i<n;++i){
		if(d[i]==0)r[y++]=a[i]+mx;
	}
	lb=l[lef%n]+1ll*(lef/n)*all;
	rb=r[rig%n]+1ll*(rig/n)*all;
	if(lb>rb)swap(lb,rb);
	if(rb>=lb+mx)printf("%lld\n",lb+all);
	else printf("%lld\n",rb+mx);
	return 0;
}
