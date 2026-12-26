#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=2e5+10;
int ans,n,m,k,u,v,w,now[N][10][10];
int b[10][10],c[10][10][10][10],a[10];
vector<P>e[N];
void dfs(int x){
    if(x==k+1){
        for(int i=1;i<=k;++i){
            if(b[i][a[i]])return;
        }
        for(int i=1;i<=k;++i){
            for(int j=i+1;j<=k;++j){
                if(c[i][a[i]][j][a[j]])return;
            }
        }
        ans++;
        return;
    }
    for(int i=1;i<=x;++i){
        a[x]=i;
        dfs(x+1);
    }
}
int main(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&u,&v,&w);
        e[u].push_back(P(w,v));
    }
    for(int i=1;i<=n;++i){
        if(!e[u].size()){
            puts("0");
            return 0;
        }
        sort(e[i].begin(),e[i].end());
        int deg=e[i].size();
        for(int j=0;j<deg;++j){
            int v=e[i][j].second;
            now[v][deg][j+1]++;
        }
    }
    for(int i=1;i<=n;++i){
        int deg=e[i].size();
        for(int j=0;j<deg;++j){
            int v=e[i][j].second;
            if(now[v][deg][j+1]>=2){
                b[deg][j+1]=1;
                //printf("b %d %d\n",deg,j+1);
                continue;
            }
            for(int d=1;d<deg;++d){
                for(int e=1;e<=d;++e){
                    if(now[v][d][e]==1){
                        c[d][e][deg][j+1]=1;
                        //printf("c (%d,%d)(%d,%d)\n",d,e,deg,j+1);
                    }
                }
            }
        }
    }
    dfs(1);
    printf("%d\n",ans);
    return 0;
}
