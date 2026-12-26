#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define sci(n) scanf("%d",&n)
#define pb push_back
#define SZ(a) (int)(a.size())
#define fi first
#define se second
typedef long long ll;
typedef pair<int,int> P;
typedef pair<ll,int> PL;
const int N=1e5+10,M=20,L=17;
const ll INF=0x3f3f3f3f3f3f3f3fll;
vector<P>E[N];
int n,T,f[N][L+1],dep[N];
ll dis[M+1][N],mn[N][L+1],mn2[N][L+1],sum[M+1][N],ans[N];
P ask[N];
bool vis[N];
char s[N];
void init2(ll a[][L+1]){// 树上倍增
    rep(i,1,L){
        rep(j,1,n){
            a[j][i]=min(a[j][i-1],a[f[j][i-1]][i-1]);
        }
	}
}
void dfs(int u,int fa){
	for(auto &x:E[u]){
		int v=x.fi,w=x.se;
		if(v==fa)continue;
		dep[v]=dep[u]+1;
        rep(i,0,M){
            ll bs=1<<i;
            sum[i][v]=sum[i][u]+(w+bs-1)/bs;
        }
		f[v][0]=u;
        rep(i,1,L){
            f[v][i]=f[f[v][i-1]][i-1];
        }
		dfs(v,u);
	}
}
void dijkstra(int k){
    priority_queue<PL,vector<PL>,greater<PL>>pq;
    rep(j,0,k){
        ll bs=1<<j;
        rep(i,1,n){
            dis[j][i]=INF;
            vis[i]=0;
            if(s[i]=='1')pq.push(PL(dis[j][i]=0,i));
        }
        while(!pq.empty()){
            int u=pq.top().second;
            pq.pop();
            if(vis[u])continue;
            vis[u]=1;
            for(auto &x:E[u]){
                int v=x.fi;
                ll w=(x.se+bs-1)/bs+x.se;
                if(dis[j][v]>dis[j][u]+w){
                    dis[j][v]=dis[j][u]+w;
                    pq.push(PL(dis[j][v],v));
                }
            }
        }
    }
}
inline int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	int d=dep[x]-dep[y];
	per(i,L,0)if(d>>i&1)x=f[x][i];
	if(x==y)return x;
	per(i,L,0)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}
ll amn(int x,int d,ll a[][L+1],ll s){
    ll ans=INF;
	per(i,L,0){
        if(d>>i&1){
            ans=min(ans,s+a[x][i]);
            x=f[x][i];
        }
    }
	return ans;
}
ll sol(int u,int v,int k){
    if(u==v)return 0;
    int lc=lca(u,v),d1=dep[u]-dep[lc]+1,d2=dep[v]-dep[lc]+1;
    ll s1=sum[0][u]+sum[k][v]-2*sum[k][lc];
    ll s2=sum[0][u]+sum[k][v]-2*sum[0][lc];
    ll ans=min(amn(u,d1,mn,s1),amn(v,d2,mn2,s2));
    return ans;
}
void read(){
    sci(n);sci(T);
    rep(i,1,n)E[i].clear();
    int u,v,w;
    rep(i,1,n-1){
        sci(u),sci(v),sci(w);
        E[u].push_back(P(v,w));
        E[v].push_back(P(u,w));
    }
    scanf("%s",s+1);
    dfs(1,0);
    dijkstra(M);
}
void sol(){
    int q,u,v;
    sci(q);
    rep(i,1,q){
        sci(u),sci(v);
        ask[i]={u,v};
        ans[i]=sum[0][u]+sum[0][v]-2*sum[0][lca(u,v)];
    }
    rep(k,1,M){
        rep(j,1,n){
            mn[j][0]=dis[k][j]-sum[0][j]+sum[k][j];
            mn2[j][0]=dis[k][j]+sum[0][j]-sum[k][j];
        }
        init2(mn);init2(mn2);
        rep(i,1,q){
            auto [u,v]=ask[i];
            ans[i]=min(ans[i],1ll*k*T+sol(u,v,k));
        }
    }
    rep(i,1,q){
        printf("%lld\n",ans[i]);
    }
}
int main(){
    int t;
    sci(t);
    while(t--){
        read();
        sol();
    }
    return 0;
}
