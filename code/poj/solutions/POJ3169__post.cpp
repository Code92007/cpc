#include<iostream>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<vector>
#include<queue>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int N=1e3+10;
#define fi first
#define se second
typedef pair<int,int> P;
int n,ml,md,dis[N],cnt[N];
int a,b,d;
vector<P>E[N];
bool vis[N];
void init(){
    for(int i=1;i<=n;++i){
        E[i].clear();
        cnt[i]=vis[i]=0;
    }
}
void add(int u,int v,int w){
	E[u].push_back(P(v,w));
}
bool spfa(int s){
	for(int i=1;i<=n;++i){
        dis[i]=INF;
	}
	dis[s]=0;
	queue<int>q;
	q.push(s);
	vis[s]=1;
	while(!q.empty()){
		int u=q.front();
		q.pop();
		vis[u]=0;
		for(int i=0;i<E[u].size();++i){
			int v=E[u][i].fi,w=E[u][i].se;
			if(dis[v]>dis[u]+w){
				dis[v]=dis[u]+w;
				cnt[v]=cnt[u]+1;
				if(cnt[v]>n+2){
                    return 0;
				}
				if(!vis[v]){
					q.push(v);
					vis[v]=1;
				}
			}
		}
	}
	return 1;
}
int main(){
   while(~scanf("%d%d%d",&n,&ml,&md)){
        init();
//        for(int i=1;i<=n;++i){
//            add(0,i,0);
//        }
        for(int i=1;i<n;++i){
            add(i+1,i,0);
        }
        for(int i=1;i<=ml;++i){
            scanf("%d%d%d",&a,&b,&d);
            add(a,b,d);
        }
        for(int i=1;i<=md;++i){
            scanf("%d%d%d",&a,&b,&d);
            add(b,a,-d);
        }
       if(!spfa(1)){
            puts("-1");
       }
       else if(dis[n]==INF){
            puts("-2");
       }
       else{
            printf("%d\n",dis[n]);
       }
    }
   return 0;
}
