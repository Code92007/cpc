#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
const int N=2e5+10;
int t,n,a[N],par[N],sz[N],x[N],c,mx,can,cnt,ans;
vector<int>pos[N];
bool ok[2][N];
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
bool has(int x){
    if(sz[x]&1)return ok[0][x];
    return ok[0][x] || ok[1][x];
}
void init(int x){
    par[x]=x;
    sz[x]=1;
    if(a[x]==mx)ok[0][x]=1;
    can+=has(x);
    cnt++;
}
void op(int x,int v){
    can+=v*has(x);
    cnt+=v*(sz[x]+1)/2;
}
void merge(int x,int y){//x<y
    if(!par[x] || !par[y])return;
    x=find(x),y=find(y);
    if(x==y)return;
    //printf("x:%d y:%d\n",x,y);
    op(x,-1),op(y,-1);
    int z=sz[x]&1;
    ok[0][x]|=ok[z][y];
    ok[1][x]|=ok[z^1][y];
    sz[x]+=sz[y];
    op(x,1);
    par[y]=x;
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        ans=mx=c=cnt=can=0;
        rep(i,1,n){
            sci(a[i]);
            x[c++]=a[i];
            par[i]=0;
            sz[i]=0;
            ok[0][i]=ok[1][i]=0;
            mx=max(mx,a[i]);
            pos[i].clear();
        }
        sort(x,x+c);
        c=unique(x,x+c)-x;
        rep(i,1,n){
            int v=lower_bound(x,x+c,a[i])-x+1;
            pos[v].pb(i);
        }
        per(i,c,1){
            if(!SZ(pos[i]))continue;
            for(auto &v:pos[i]){
                init(v);
                if(v)merge(v-1,v);
                if(v+1<=n)merge(v,v+1);
            }
            //printf("i:%d x:%d mx:%d can:%d cnt:%d\n",i,x[i-1],mx,can,cnt);
            ans=max(ans,x[i-1]+mx+cnt-(!can));
        }
        pte(ans);
    }
    return 0;
}
