#include <bits/stdc++.h>
#define int long long
#define endl '\n'
#define lowbit(x) (x&(-x))
#define ull unsigned long long
#define pii pair<int,int>
using namespace std;
const string yes="Yes\n",no="No\n";
const int N = 1000005,inf = 2e18,mod=1000000007;
int n,q;
vector<int>p[300005];
int a[300005];
int st[300005][20];
int dep[300005];
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    st[u][0]=fa;
    for(int i=1;i<20;i++){
        st[u][i]=st[st[u][i-1]][i-1];
    }
    for(auto v:p[u]){
        if(v==fa)continue;
        dfs(v,u);
    }

}
int lca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=19;~i;i--){
        if(dep[st[u][i]]>=dep[v])u=st[u][i];
    }
    if(u==v)return u;
    for(int i=19;~i;i--){
        if(st[u][i]==st[v][i])continue;
        u=st[u][i];
        v=st[v][i];
    }
    return st[u][0];
}
int getdis(int u,int v){
    return min(u,v)>0?dep[u]+dep[v]-2*dep[lca(u,v)]:0;
}
int ck1(int x){
    return x<n&&x>0?lca(a[x],a[x+1])==a[x+1]:0;
}
void solve(){
    cin>>n>>q;
    for(int i=1;i<=n;i++){
        p[i].clear();
    }
    for(int i=2;i<=n;i++){
        int f;cin>>f;
        p[f].push_back(i);
    }
    dfs(1,0);
    int len=0,sum=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        len+=getdis(a[i],a[i-1]);
        sum+=ck1(i-1);
    }
    a[n+1]=0;
    while(q--){
        int u,v;cin>>u>>v;
        if(u>v)swap(u,v);
        len-=getdis(a[u],a[u-1]);
        len-=getdis(a[u],a[u+1]);
        len-=getdis(a[v],a[v-1]);
        len-=getdis(a[v],a[v+1]);
        sum-=ck1(u-1);
        sum-=ck1(u);
        if(u+1!=v)sum-=ck1(v-1);
        sum-=ck1(v);
        swap(a[u],a[v]);
        len+=getdis(a[u],a[u-1]);
        len+=getdis(a[u],a[u+1]);
        len+=getdis(a[v],a[v-1]);
        len+=getdis(a[v],a[v+1]);
        sum+=ck1(u-1);
        sum+=ck1(u);
        if(u+1!=v)sum+=ck1(v-1);
        sum+=ck1(v);
        // cout<<len<<"???\n";
        if(sum==0&&len+dep[a[n]]-1==2*n-2){
            cout<<yes;
        }
        else{
            cout<<no;
        }
    }


}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    cout<<fixed<<setprecision(12);
    int t=1;
    cin>>t;
    while (t--)solve();
}
