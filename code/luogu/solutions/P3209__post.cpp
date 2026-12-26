#include<iostream>
#include<cstdio>
using namespace std;
const int N=205,M=1e4+10;
int t,n,m,w,rk[N],par[2*M];
struct edge{
    int u,v;
    void read(){
        scanf("%d%d",&u,&v);
    }
}e[M];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void un(int x,int y){
    x=find(x),y=find(y);
    par[y]=x;
}
void sol(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<m;++i){
        e[i].read();
    }
    for(int i=0;i<n;++i){
        scanf("%d",&w);
        rk[w]=i;
    }
    if(m>3*n-6){
        puts("NO");
        return;
    }
    for(int i=0;i<2*m;++i){
        par[i]=i;
    }
    for(int i=0;i<m;++i){
        e[i].u=rk[e[i].u];
        e[i].v=rk[e[i].v];
        if(e[i].u>e[i].v)swap(e[i].u,e[i].v);
    }
    // 相交且不包含
    for(int i=0;i<m;++i){
        for(int j=i+1;j<m;++j){
            int x=min(e[i].v,e[j].v)-max(e[i].u,e[j].u);
            if(x<=0)continue;
            if(e[i].v-e[i].u>x && e[j].v-e[j].u>x){
                un(i,j+m);
                un(i+m,j);
            }
        }
    }
    for(int i=0;i<m;++i){
        if(find(i)==find(i+m)){
            puts("NO");
            return;
        }
    }
    puts("YES");
}
int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
