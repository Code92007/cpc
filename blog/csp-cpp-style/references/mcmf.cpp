// 用户提供的参考板注明 Copyright (c) 2018 Mstdream；这里按其接口风格重新组织。
// N 为节点容量，M 含反向弧；实际节点数须小于 N，保证环形队列不会满。
// 适用于没有可达负费用环的网络；需负环消除的费用循环不能直接套此板。
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1010,M=20010;
const ll INF=0x3f3f3f3f3f3f3f3fll;
struct MCMF{
    struct edge{
        int v,nxt,w;
        ll cost;
    }e[M];
    int head[N],pre[N],q[N],cnt;
    ll dis[N],ans;
    bool vis[N];
    void init(){
        cnt=0;
        memset(head,-1,sizeof head);
    }
    void add(int x,int y,int z,ll w){
        e[cnt]={y,head[x],z,w};
        head[x]=cnt++;
    }
    void add2(int x,int y,int z,ll w){
        add(x,y,z,w);
        add(y,x,0,-w);
    }
    bool spfa(int s,int t){
        memset(dis,(int)INF,sizeof dis);
        memset(vis,0,sizeof vis);
        int l=0,r=1;
        q[0]=s;
        dis[s]=0;
        vis[s]=1;
        while(l!=r){
            int u=q[l];
            l=(l+1)%N;
            vis[u]=0;
            for(int i=head[u];i!=-1;i=e[i].nxt){
                int v=e[i].v;
                if(!e[i].w || dis[v]<=dis[u]+e[i].cost)continue;
                dis[v]=dis[u]+e[i].cost;
                pre[v]=i;
                if(!vis[v]){
                    vis[v]=1;
                    q[r]=v;
                    r=(r+1)%N;
                }
            }
        }
        return dis[t]!=INF;
    }
    int augment(int s,int t,int num){
        for(int v=t;v!=s;v=e[pre[v]^1].v){
            num=min(num,e[pre[v]].w);
        }
        for(int v=t;v!=s;v=e[pre[v]^1].v){
            int i=pre[v];
            e[i].w-=num;
            e[i^1].w+=num;
            ans+=(ll)num*e[i].cost;
        }
        return num;
    }
    ll mcmf(int s,int t,int need){
        ans=0;
        while(need && spfa(s,t)){
            need-=augment(s,t,need);
        }
        return need?-1:ans;
    }
};
