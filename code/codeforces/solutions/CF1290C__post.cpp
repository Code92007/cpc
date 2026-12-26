#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10,M=2*N,INF=0x3f3f3f3f;
int n,k,c,x,y,par[M],cost[M],ans;
vector<int>a[N];//a[i][j]表示i受a[i][j]个集合控制
char s[N];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void merge(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    par[x]=y;
    cost[y]+=cost[x];
}
int f(int x){
    return min(cost[find(x)],cost[find(x+k)]);
}
int main(){
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    for(int i=1;i<=k;++i){
        scanf("%d",&c);
        for(int j=1;j<=c;++j){
            scanf("%d",&x);
            a[x].push_back(i);
        }
    }
    //拆点并查集 1-n为不用 n+1 -2n为用
    for(int i=1;i<=2*k;++i){
        par[i]=i;
        cost[i]= i>k;
    }
    par[0]=0;
    cost[0]=INF;
    for(int i=1;i<=n;++i){
        int sz=(int)a[i].size();
        if(sz==1){
            int x=a[i][0];
            int ban=(s[i]=='1')*k+x;
            ans-=f(x);
            merge(ban,0);
            ans+=f(x);
        }
        else if(sz==2){
            int x=a[i][0],y=a[i][1];
            if(s[i]=='1'){
                if(find(x)!=find(y)){
                    ans-=f(x)+f(y);
                    merge(x,y);
                    merge(x+k,y+k);
                    ans+=f(x);
                }
            }
            else{
                if(find(x)!=find(y+k)){
                    ans-=f(x)+f(y);
                    merge(x,y+k);
                    merge(x+k,y);
                    ans+=f(x);
                }
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}
