#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<cmath>
#include<set>
using namespace std;
#define pb push_back
typedef pair<int,int> P;
const int N=1e3+10,M=1e6+10;
vector<P>e[N];
bool vis[M],used[N];
int now[N],ans[M],cnt,c;
int op,n,m,u,v;
void dfs(int u){
	used[u]=1;
	while(now[u]<e[u].size()){
		int v=e[u][now[u]].first,id=e[u][now[u]].second,fid=abs(id);
		now[u]++;
		if(vis[fid])continue;
		vis[fid]=1;
		dfs(v);
		ans[++cnt]=v;
	}
}
void odd(int n){
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j){
			e[i].pb(P(j,++c));
			e[j].pb(P(i,c));
		}
	}
	dfs(1);
	ans[++cnt]=1;//后序回到1
	int l=1;
	for(int len=1;len<n;len++){
		int r=l+len;
		for(int k=l;k<=r;++k){
			printf("%d%c",ans[k]," \n"[k==r]);
		}
		l=r;
	}
}
void even(int n){
	if(n==2){
		puts("1 2");
		return;
	}
	even(n-2);
	vector<int>ans;
	int a=n-1,b=n;
	for(int i=1;i<=n-2;i+=2){
		ans.pb(a);ans.pb(i);
		ans.pb(b);ans.pb(i+1);
	}
	ans.pb(a);ans.pb(b);
	int sz=ans.size(),mid=sz/2-1;
	for(int i=0;i<=mid;++i){
		printf("%d%c",ans[i]," \n"[i==mid]);
	}
	for(int i=mid;i<=sz-1;++i){
		printf("%d%c",ans[i]," \n"[i==sz-1]);
	}
}
int main(){
	scanf("%d",&n);
	n&1?odd(n):even(n);
	return 0;
}
