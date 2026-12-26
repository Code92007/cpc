#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,a[N],c[N],id[N];
ll ans;
bool cmp(int i,int j){
	return a[i]<a[j];
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d%d",&a[i],&c[i]);
		ans+=c[i];
		id[i]=i;
	}
	sort(id+1,id+n+1,cmp);
	int now=0;
	for(int i=1;i<=n;){
		int j=i;
		now=max(now,a[id[i]]+c[id[i]]);
		while(j<=n && a[id[j]]<=now){
			now=max(now,a[id[j]]+c[id[j]]);
			j++;
		}
		if(j>n)break;
		ans+=a[id[j]]-now;
		i=j;
	}
	printf("%lld\n",ans);
	return 0;
}
