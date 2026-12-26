#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,INF=0x3f3f3f3f;
#define pb push_back
int n,v,mp[N],dep[N],fa[N],cnt[N],tot,ans;
bool in[N],ok;
set<int>p;
vector<int>fac;
vector<int>e[N];
void add(int u,int v){
	e[u].pb(v);
}
void bfs(int s){
	queue<int>q;
	q.push(s);
	dep[s]=0;in[s]=1;fa[s]=-1;
	int u;
	while(!q.empty()){
		u=q.front();q.pop();
		for(int v:e[u]){
			if(v==fa[u])continue;
			if(in[v]){
				ans=min(ans,dep[u]+dep[v]+1);
			}
			else{
				dep[v]=dep[u]+1;
				in[v]=1;
				fa[v]=u;
				q.push(v);
			}
		}
	}
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&v);
		fac.clear();
		for(int j=2;j*j<=v;++j){
			if(v%j==0){
				int x=0;
				while(v%j==0){
					v/=j;
					x++;
				}
				if(x&1)fac.pb(j),p.insert(j);
			}
		}
		if(v>1)fac.pb(v),p.insert(v);
		int len=fac.size();
		if(!len){
			puts("1");
			return 0;
		}
		if(len==1){
			if(!mp[fac[0]])mp[fac[0]]=++tot;
			add(0,mp[fac[0]]),add(mp[fac[0]],0);
			cnt[mp[fac[0]]]++;
		}
		else{
			if(!mp[fac[0]])mp[fac[0]]=++tot;
			if(!mp[fac[1]])mp[fac[1]]=++tot;
			add(mp[fac[0]],mp[fac[1]]),add(mp[fac[1]],mp[fac[0]]);
		}
	}
	for(int x:p){
		if(cnt[mp[x]]>=2){
			puts("2");
			return 0;
		}
	}
	ans=INF;
	for(int i=1;i<=1000;++i){
		if(!mp[i])continue;
		in[0]=0;
		for(int x:p)in[mp[x]]=0;
		bfs(mp[i]);
	}
	if(ans==INF)puts("-1");
	else printf("%d\n",ans);
	return 0;
}
