#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<cmath>
#include<set>
using namespace std;
typedef pair<int,int> P;
const int N=5e5+10;
vector<P>e[N];
P f[N];
bool vis[N],used[N];
int now[N],ans[N],cnt,res[N],tot;
int n,m,u,v;
void dfs(int u){
	used[u]=1;
	while(now[u]<e[u].size()){
		int v=e[u][now[u]].first,id=e[u][now[u]].second;
		now[u]++;
		if(vis[id])continue;
		vis[id]=1;
		dfs(v);
		ans[++cnt]=id;
	}
}
int ano(int x,int id){
    return f[id].first^f[id].second^x;
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i){
		scanf("%d%d",&u,&v);
		f[i]=P(u,v);
		e[u].push_back(P(v,i));
		e[v].push_back(P(u,i));
	}
    for(int i=1;i<=n;++i){
        if(!e[i].size())continue;
        if(!used[i]){
            cnt=0;
            dfs(i);
            int now=i,nex=ano(i,ans[1]);
            res[++tot]=ans[1];
            for(int j=2;j<cnt;++j){
                if(ano(nex,ans[j])==now){
                    res[++tot]=ans[j+1];
                    res[++tot]=ans[j];
                    nex=ano(now,ans[j+1]);//连走两条边
                    j++;
                }
                else{
                    res[++tot]=ans[j];
                    nex=ano(nex,ans[j]);
                }
            }
        }
    }
    printf("%d\n",tot);
    for(int i=1;i<=tot;++i){
        printf("%d%c",res[i]," \n"[i==tot]);
    }
	return 0;
}
/*
5 7
1 3
1 4
1 5
1 2
2 3
2 4
2 5
*/
