// N 是节点容量，M 是含反向边的总弧容量，使用前按题目修改。
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1010,M=20010;
const ll INF=0x3f3f3f3f3f3f3f3fll;
struct flow{
    struct edge{
        int v,nxt;
        ll w;
    }e[M];
    int cnt,head[N],level[N],cur[N],q[N];
    void init(){
        cnt=0;
        memset(head,-1,sizeof head);
    }
    void add(int u,int v,ll w){
        e[cnt]={v,head[u],w};
        head[u]=cnt++;
    }
    void add2(int u,int v,ll w){
        add(u,v,w);
        add(v,u,0);
    }
    bool bfs(int s,int t){
        memset(level,-1,sizeof level);
        int l=0,r=0;
        q[r++]=s;
        level[s]=0;
        while(l<r){
            int u=q[l++];
            for(int i=head[u];i!=-1;i=e[i].nxt){
                int v=e[i].v;
                if(!e[i].w || level[v]!=-1)continue;
                level[v]=level[u]+1;
                q[r++]=v;
            }
        }
        return level[t]!=-1;
    }
    ll dfs(int u,int t,ll lim){
        if(u==t)return lim;
        ll ans=0;
        for(int &i=cur[u];i!=-1;i=e[i].nxt){
            int v=e[i].v;
            if(!e[i].w || level[v]!=level[u]+1)continue;
            ll w=dfs(v,t,min(lim-ans,e[i].w));
            if(!w)continue;
            e[i].w-=w;
            e[i^1].w+=w;
            ans+=w;
            if(ans==lim)break;
        }
        return ans;
    }
    ll Dinic(int s,int t){
        ll ans=0;
        while(bfs(s,t)){
            memcpy(cur,head,sizeof cur);
            ll w;
            while((w=dfs(s,t,INF))){
                ans+=w;
            }
        }
        return ans;
    }
};
