#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
#define pb push_back
int n,m,d,dep[N],par[N],num[N];
bool vis[N];
vector<int>e[N];
void dfs(int u){
	vis[u]=1;
	for(int v:e[u]){
		if(!vis[v]){
			par[v]=u;
			dep[v]=dep[u]+1;
			dfs(v);
		}
		else{
			if(dep[u]-dep[v]+1>=d){
				vector<int>cyc;
				for(int x=u;x!=v;x=par[x])cyc.pb(x);
				cyc.pb(v);
				puts("2");
				printf("%d\n",(int)(cyc.size()));
				for(int x:cyc)printf("%d ",x);
				exit(0);
			}
		}
	}
}
int main(){
	scanf("%d%d",&n,&m);
	d=sqrt(n);if(d*d!=n)d++;
	for(int i=1;i<=m;++i){
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].pb(v),e[v].pb(u);
	}
	dfs(1);
	for(int i=1;i<=n;++i){
		num[dep[i]%(d-1)]++;
	}
	int p=max_element(num,num+d-1)-num;
	vector<int>ind;
	for(int i=1;i<=n;++i){
		if(dep[i]%(d-1)==p){
			ind.pb(i);
		}
	}
	ind.resize(d);
	puts("1");
	for(int x:ind){
		printf("%d ",x);
	}
	return 0;
}
