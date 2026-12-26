#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,in[N],x,u,t,q[N],to[N],ans;
bool vis[N];
vector<int>e[N];
void dfs(int u,int anc,int len){
	vis[u]=1;
	if(to[u]==anc){
		ans=min(ans,len);
		return;
	}
	if(!vis[to[u]]){
		dfs(to[u],anc,len+1);
	}
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&x);
		to[i]=x;
		in[x]++;
	}
	for(int i=1;i<=n;++i){
		if(!in[i])q[t++]=i;
	}
	for(int s=0;s<t;++s){
		u=q[s];
		vis[u]=1;//不可能出现在环里的点
		if((--in[to[u]])==0){
			q[t++]=to[u];
		}
	}
	ans=n+1;
	for(int i=1;i<=n;++i){
		if(!vis[i]){
			dfs(i,i,1);
		}
	}
	printf("%d",ans);
	return 0;
}
