#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define pb push_back
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define sci(a) scanf("%d",&(a))
const int N=1e3+10;
typedef pair<int,int> P;
vector<int>e[N],dep[N],now;
char s[20];
int t,n,u,v,dis,mx;
P tmp,las;
P ask(vector<int> &x){
    printf("? %d",(int)x.size());
    for(int v:x){
        printf(" %d",v);
    }
    printf("\n");
    fflush(stdout);
    P ans;
    scanf("%d%d",&ans.fi,&ans.se);
    return ans;
}
void dfs(int u,int fa,int y){
    dep[y].pb(u);
    mx=max(mx,y);
    for(int v:e[u]){
        if(v==fa)continue;
        dfs(v,u,y+1);
    }
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        now.clear();
        rep(i,0,n){
            dep[i].clear();
            e[i].clear();
            if(i)now.pb(i);
        }
        rep(i,2,n){
            sci(u),sci(v);
            e[u].pb(v);
            e[v].pb(u);
        }
        tmp=ask(now);
        u=tmp.fi,dis=tmp.se;
        mx=0;
        dfs(u,-1,0);
        int l=(dis+1)/2,r=min(dis,mx);//dis/2向上取整 绝了 减少了一次二分 找远端节点
        //printf("u:%d dis:%d l:%d r:%d\n",u,dis,l,r);
        while(l<=r){//找到最大的深度满足==dis的节点
            int mid=(l+r)/2;
            tmp=ask(dep[mid]);
            if(tmp.se==dis)l=mid+1,u=tmp.fi;
            else r=mid-1;
        }
        rep(i,0,n){
            dep[i].clear();
        }
        dfs(u,-1,0);
        tmp=ask(dep[dis]);
        v=tmp.fi;
        printf("! %d %d\n",u,v);
        fflush(stdout);
        scanf("%s",s);
        if(strcmp(s,"Correct")==0){
            continue;
        }
    }
    return 0;
}
/*
8
8
1 2
1 3
1 5
2 4
2 8
3 6
5 7
*/
