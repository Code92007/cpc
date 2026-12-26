#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=5e5+10;
vector<int>e[N],f,ans;
int n,u,v,par[N],mn[N],mx[N],Mn,Mx,c;
bool sol=1,link[N],no[N];
void dfs(int u,int fa){
	par[u]=fa;
	int small=0,big=0;
	for(auto &v:e[u]){
		if(v==fa)continue;
		dfs(v,u);
		if(v<u){
			if(mx[v]>u)sol=0;
			small++;
		}
		else{
			if(mn[v]<u)sol=0;
			big++;
		}
		mn[u]=min(mn[u],mn[v]);
		mx[u]=max(mx[u],mx[v]);
	}
	if(small>=2 || big>=2){
		no[u]=1;
	}
	if((u==1 || u==n) && e[u].size()==3){
		sol=0;
	}
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		mn[i]=mx[i]=i;
	}
	for(int i=1;i<n;++i){
		scanf("%d%d",&u,&v);
		if(u==v){
			puts("-1");
			return 0;
		}
		e[u].pb(v);e[v].pb(u);
		if(e[u].size()>=4 || e[v].size()>=4){//度=4
			puts("-1");
			return 0;
		}
	}
	if(n<=2){//n<=2
		for(int i=1;i<=n;++i){
			printf("%d%c",i," \n"[i==n]);
		}
		return 0;
	}
	dfs(n,n+1);
	if(!sol){//非二叉搜索子树
		puts("-1");
		return 0;
	}
	for(int u=1;;u=par[u]){//不单调
		if(u>par[u]){
			puts("-1");
			return 0;
		}
		link[u]=1;
		f.push_back(u);
		if(u==n)break;
	}
	for(auto &u:f){
		for(auto &v:e[u]){
			if(link[v])continue;
			if(no[v]){
				puts("-1");
				return 0;
			}
		}
	}
	Mx=0;Mn=f.size()-1;
	for(int i=0;i<f.size();++i){
		int u=f[i];
		for(auto &v:e[u]){
			if(link[v])continue;
			if(v<u){
				if(mn[v]<f[i-1]){
					puts("-1");
					return 0;
				}
				Mn=min(Mn,i-1);
			}
			else if(v>u){
				if(mx[v]>f[i+1]){
					puts("-1");
					return 0;
				}
				Mx=max(Mx,i+1);
			}
		}
	}
	for(int i=Mx;i<=Mn;++i){
		int u=f[i];
		if(e[u].size()>2)continue;
		ans.pb(u);
	}
	sort(ans.begin(),ans.end());
	for(int i=0;i<ans.size();++i){
		printf("%d%c",ans[i]," \n"[i==(int)ans.size()-1]);
	}
	return 0;
}
