#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e5+10,M=40;
int n,q,a[N],op,x,y,l,r,k;
map<int,ll>to;
std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
ll gen(){
	return rng()&((1ll<<40)-1);
}
struct BIT{
	int n,tr[N];
	void init(int _n){
		n=_n;
		memset(tr,0,sizeof tr);
	}
	void add(int x,int v){
		for(int i=x;i<=n;i+=i&-i)
		tr[i]+=v;
	}
	int sum(int x){
		int ans=0;
		for(int i=x;i;i-=i&-i)
		ans+=tr[i];
		return ans;
	}
}tr[M];
int main(){
	scanf("%d%d",&n,&q);
	for(int j=0;j<M;++j){
		tr[j].init(n);
	}
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		if(!to.count(a[i])){
			to[a[i]]=gen();
		}
		int v=to[a[i]];
		for(int j=0;j<M;++j){
			if(v>>j&1)tr[j].add(i,1);
		}
	}
	for(int i=1;i<=q;++i){
		scanf("%d",&op);
		if(op==1){
			scanf("%d%d",&x,&y);
			if(!to.count(y)){
				to[y]=gen();
			}
			int p=to[a[x]],v=to[y];
			for(int j=0;j<M;++j){
				int w=(v>>j&1)-(p>>j&1);
				if(w)tr[j].add(x,w);
			}
			a[x]=y;
		}
		else{
			scanf("%d%d%d",&l,&r,&k);
			bool ok=1;
			for(int j=0;j<M && ok;++j){
				ok&=((tr[j].sum(r)-tr[j].sum(l-1))%k==0);
			}
			puts(ok?"YES":"NO");
		}

	}
	return 0;
}
