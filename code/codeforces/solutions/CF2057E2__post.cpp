#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef array<int,4> arr;
const int N=405,M=405*405/2,Q=3e5+10,INF=0x3f3f3f3f;
int t,n,m,q,u,v,w,d[N][N],par[N];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
struct edge{
    int u,v,w;
}e[M];
arr ask[Q];
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d%d%d",&n,&m,&q);
        rep(i,1,n){
            par[i]=i;
            rep(j,1,n){
                if(i==j)d[i][j]=0;
                else d[i][j]=INF;
            }
        }
        rep(i,1,m){
            scanf("%d%d%d",&u,&v,&w);
            d[u][v]=d[v][u]=1;
            e[i]={u,v,w};
        }
        rep(k,1,n){
            rep(i,1,n){
                rep(j,1,n){
                    d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
                }
            }
        }
        sort(e+1,e+m+1,[&](edge a,edge b){
            return a.w<b.w;
        });
        rep(i,1,q){
            rep(j,0,2){
                scanf("%d",&ask[i][j]);
            }
            ask[i][3]=0;
        }
        rep(i,1,m){
            int u=e[i].u,v=e[i].v,w=e[i].w;
            int fu=find(u),fv=find(v);
            if(fu==fv)continue;
            par[fv]=fu;
            rep(j,1,n){
                rep(k,1,n){
                    d[j][k]=min(d[j][k],d[j][u]+d[v][k]);
                    d[j][k]=min(d[j][k],d[j][v]+d[u][k]);
                }
            }
            rep(j,1,q){
                int u=ask[j][0],v=ask[j][1],kth=ask[j][2];
                if(d[u][v]<kth && !ask[j][3]){
                    ask[j][3]=w;
                }
            }
        }
        rep(i,1,q){
            printf("%d%c",ask[i][3]," \n"[i==q]);
        }
    }
    return 0;
}
