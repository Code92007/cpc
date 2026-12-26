#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=4e5+10,mod=998244353,inv2=(mod+1)/2;
int n,u,v,vis[N];
ll no[N],sum,var;
vector<int>e[N];
int main(){
    scanf("%d",&n);
    fill(no+1,no+2*n+1,1);
    for(int i=1;i<=n;++i){
        scanf("%d%d",&u,&v);
        if(u==v){
            no[u]=0;
            continue;
        }
        no[u]=no[u]*inv2%mod;
        no[v]=no[v]*inv2%mod;
        if(u>v)swap(u,v);
        e[u].push_back(v);
    }
    for(int u=1;u<=2*n;++u){
        ll yes=(1-no[u]+mod)%mod;
        sum=(sum+yes)%mod;
        var=(var+yes*no[u])%mod;
        for(auto &v:e[u]){
            if(vis[v]==u)continue;
            vis[v]=u;
            ll sub=2*no[u]*no[v]%mod;
            var=(var-sub+mod)%mod;
        }
    }
    int ans=1ll*(sum*sum+var)%mod;
    printf("%d\n",ans);
    return 0;
}
