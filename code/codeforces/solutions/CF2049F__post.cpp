#include <bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define SZ(x) (int)(x.size())
typedef long long ll;
const int N=1e5+10,M=21;
int t,n,q,ans[N];
ll a[N],b[N];
multiset<int>res;
void upd(int &x,int y){
    x=max(x,y);
}
struct node{
    int p,x;
}e[N];
namespace disjointset{
    int par[N],L[N],R[N],sz[N],up,kd[N];
    vector<int>now[N];
    int find(int x){
        return par[x]==x?x:par[x]=find(par[x]);
    }
    void add(int x){
        int w=a[x];
        x=find(x);
        if(sz[x]<up)return;
        if(up==1 && now[x].empty())now[x].push_back(0);
        if(!now[x][w]){
            kd[x]++;
            if(kd[x]==up)res.insert(sz[x]);
        }
        now[x][w]++;
    }
    void del(int x){
        int w=a[x];
        x=find(x);
        if(sz[x]<up)return;
        now[x][w]--;
        if(!now[x][w]){
            if(kd[x]==up)res.erase(res.find(sz[x]));
            kd[x]--;
        }
    }
    void merge(int x,int y){
        x=find(x),y=find(y);
        if(x==y)return;
        if(sz[x]<sz[y])swap(x,y);
        par[y]=x;
        if(kd[x]==up)res.erase(res.find(sz[x]));
        if(kd[y]==up)res.erase(res.find(sz[y]));
        if(!now[y].empty()){
            rep(i,0,up-1){
                if(!now[x][i] && now[y][i])kd[x]++;
                now[x][i]+=now[y][i];
            }
        }
        else if(!now[x].empty()){
            rep(i,L[y],R[y]){
                if(now[x][a[i]]==0)kd[x]++;
                now[x][a[i]]++;
            }
        }
        else if(sz[x]+sz[y]>=up){
            now[x].resize(up);
            rep(i,L[x],R[x]){
                if(now[x][a[i]]==0)kd[x]++;
                now[x][a[i]]++;
            }
            rep(i,L[y],R[y]){
                if(now[x][a[i]]==0)kd[x]++;
                now[x][a[i]]++;
            }
        }
        sz[x]+=sz[y];
        if(kd[x]==up)res.insert(sz[x]);
        // printf("x:%d kdx:%d sz:%d same:%1d up:%d\n",x,kd[x],sz[x],kd[x]==up,up);
        // rep(i,0,up-1){
        //     printf("i:%d cnt:%d\n",i,now[x][i]);
        // }
        L[x]=min(L[x],L[y]);
        R[x]=max(R[x],R[y]);
    }
    void init(int n){
        rep(i,1,n){
            a[i]=b[i];
            par[i]=i;
            sz[i]=1;
            L[i]=R[i]=i;
            kd[i]=0;
            now[i].clear();
        }
        res.clear();
    }
};
using namespace disjointset;
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d%d",&n,&q);
        rep(i,1,n){
            scanf("%lld",&b[i]);
        }
        rep(i,1,q){
            scanf("%d%d",&e[i].p,&e[i].x);
            b[e[i].p]+=e[i].x;
        }
        // rep(i,1,n){
        //     printf("%lld%c",b[i]," \n"[i==n]);
        // }
        rep(j,0,20){
            up=1<<j;
            if(up>n)break;
            init(n);
            rep(i,1,n){
                if(a[i]<up){
                    add(i);
                }
                if(i-1>=1 && a[i]<up && a[i-1]<up){
                    merge(i-1,i);
                }
            }
            per(i,q,1){
                int p=e[i].p,w=e[i].x;
                //printf("j:%d i:%d cur:%d\n",j,i,cur);
                if(!res.empty())ans[i]=max(ans[i],*res.rbegin());
                if(a[p]<up)del(p);
                a[p]-=w;
                if(a[p]<up){
                    add(p);
                    if(p-1>=1 && a[p-1]<up)merge(p-1,p);
                    if(p+1<=n && a[p+1]<up)merge(p,p+1);
                }
            }
        }
        rep(i,1,q){
            printf("%d\n",ans[i]," \n"[i==n]);
            ans[i]=0;
        }
    }
    return 0;
}
