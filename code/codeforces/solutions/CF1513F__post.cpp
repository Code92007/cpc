#include<iostream>
#include<cstdio>
#include<map>
#include<vector>
#include<algorithm>
#include<cstring>
using namespace std;
typedef long long ll;
const int N=2e5+10;
struct node{
	int a,b,la,lb;
}e[N];
bool operator<(node a,node b){
	return a.a<b.a;
}
ll ans,mx;
int n,x[N<<1],c,tr[N<<1];
void add(int x,int v){
	for(int i=x;i<=c;i+=i&-i){
		tr[i]=max(tr[i],v);
	}
}
int ask(int x){
	int ans=0;
	for(int i=x;i>0;i-=i&-i){
		ans=max(ans,tr[i]);
	}
	return ans;
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&e[i].a);
		x[++c]=e[i].a;
	}
	for(int i=1;i<=n;++i){
		scanf("%d",&e[i].b);
		x[++c]=e[i].b;
		ans+=abs(e[i].b-e[i].a);
	}
	sort(x+1,x+c+1);
	c=unique(x+1,x+c+1)-(x+1);
	for(int i=1;i<=n;++i){
		e[i].la=lower_bound(x+1,x+c+1,e[i].a)-x;
		e[i].lb=lower_bound(x+1,x+c+1,e[i].b)-x;
	}
	sort(e+1,e+n+1);
	memset(tr,0,sizeof tr);
	for(int i=1;i<=n;++i){
		if(e[i].b<e[i].a){//aj calculate
			int v=ask(e[i].lb);//ai bj bi aj, ai bj aj bi, 可统一为2ll*(min(aj,bi)-bj) 所以维护bi的最大值
			if(v>=e[i].a)mx=max(mx,2ll*(e[i].a-e[i].b));// ai bj aj bi
			else if(v>=e[i].b)mx=max(mx,2ll*(v-e[i].b));//ai bj bi aj
		}
		if(e[i].b>e[i].a){//ai insert
			add(e[i].la, e[i].b);
		}
	}
	memset(tr,0,sizeof tr);
	for(int i=n;i>=1;--i){
		if(e[i].b>e[i].a){//ai calculate
			int v=ask(e[i].la);//bj ai bi aj, bj ai aj bi
			if(v>=e[i].b)mx=max(mx,2ll*(e[i].b-e[i].a));// bj ai bi aj
			else if(v>=e[i].a)mx=max(mx,2ll*(v-e[i].a));// bj ai aj bi
		}
		if(e[i].b<e[i].a){//aj insert
			add(e[i].lb, e[i].a);
		}
	}
	printf("%lld\n",ans-mx);
	return 0;
}
/*
2
1 3
4 2
*/
