#include<bits/stdc++.h>
//#include<iostream>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=2e5+10,M=31*N;
int n,a[N],tr[M][2],num[M],par[N*2],c=1;
char ans[N];
vector<int>vec[M],e[N];
bool vis[N];
void dfs(int u,int w){
    ans[u]=w+'0';
    vis[u]=1;
    for(auto &v:e[u]){
        if(vis[v])continue;
        //printf("u:%d v:%d w:%d\n",u,v,w);
        dfs(v,w^1);
    }
}
void ins(int v,int i){
    int rt=0;
    for(int j=29;j>=0;--j){
        int x=v>>j&1;
        if(!tr[rt][x]){
            tr[rt][x]=++c;
            tr[c][0]=tr[c][1]=num[rt]=0;
        }
        rt=tr[rt][x];
        num[rt]++;
        if(num[rt]<=2)vec[rt].pb(i);
    }
}
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void add(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    par[y]=x;
}
void XOR(int x,int y){
    e[x].pb(y);
    e[y].pb(x);
    add(x,y+n);
    add(x+n,y);
}
// 要把满足(a[p]^a[i])<=v的(p,i)都连互斥边
// (v>>j&1,a[i]>>j&1,a[p]>>j&1)
bool ck(int i,int v){
    int rt=0;
    for(int j=29;j>=0;--j){
        int x=a[i]>>j&1,z=v>>j&1,nex=tr[rt][x],oth=tr[rt][x^1];
        //printf("i:%d v:%d j:%d x:%d z:%d nex:%d oth:%d\n",i,v,j,x,z,nex,oth);
        if(!z)rt=nex;//(0,x,x)
        else{
            //分3、2、1讨论，分当前在不在x这一条路径讨论
            if(num[nex]>=3)return 0;//3个两两互斥肯定寄
            int cnt=0,p=-1;
            for(auto &w:vec[nex]){
                if(w==i)continue;
                cnt++;
                if(cnt>=2)return 0;//3个两两互斥肯定寄
                p=w;
            }
            if(cnt){
                //printf("XOR v:%d i:%d p:%d\n",v,i,p);
                XOR(i,p);
            }
            rt=oth;
        }
        if(!rt)break;
    }
    return 1;
}
bool ok(int x){
    rep(i,1,2*n){
        if(i<=n)e[i].clear();
        par[i]=i;
    }
    rep(i,1,n){
        if(!ck(i,x))return 0;
    }
    rep(i,1,n){
        if(find(i)==find(i+n))return 0;
    }
    return 1;
}
void sol(){
    if(n==2){
        puts("10");
        return;
    }
    int l=0,r=(1<<30)-1;
    while(l<=r){
        int mid=l+(r-l)/2;
        if(ok(mid))l=mid+1;
        else r=mid-1;
    }
    //printf("r:%d\n",r);
    ok(r);//ans=l
    rep(i,1,n){
        if(!vis[i]){
            dfs(i,1);
        }
    }
    ans[n+1]='\0';
    printf("%s\n",ans+1);
}
int main(){
    sci(n);
    rep(i,1,n){
        sci(a[i]);
        ins(a[i],i);
    }
    sol();
	return 0;
}
//7421 6530
