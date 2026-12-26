//#include <bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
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
using namespace std;
const int N=2e5+10,mod=998244353;
int n,m,a[N],b[N],c[N],up[N],res[N],to[N],deg[N];
vector<P>col[N];
map<int,int>mp;
bool used[N];
int main(){
    sci(n),sci(m);
    rep(i,1,n)up[i]=n+1;
    rep(i,1,m){
        sci(a[i]),sci(b[i]),sci(c[i]);
        deg[a[i]]++;deg[b[i]]++;
        up[a[i]]=min(up[a[i]],c[i]);
        up[b[i]]=min(up[b[i]],c[i]);
        col[c[i]].pb(P(a[i],b[i]));
    }
    if(!col[1].empty()){
        puts("0");
        return 0;
    }
    rep(i,2,n){
        if(!SZ(col[i]))continue;
        mp.clear();
        int mx=0;
        for(auto &x:col[i]){
            mp[x.fi]++;
            mp[x.se]++;
            mx=max(mx,mp[x.fi]);
            mx=max(mx,mp[x.se]);
        }
        int sz=SZ(col[i]);
        if(sz>=2){
            for(auto &x:mp){
                int pos=x.fi,cnt=x.se;
                if(cnt!=mx)continue;
                if(cnt!=sz){
                    puts("0");
                    return 0;
                }
                else{
                    if(up[pos]<i){
                        puts("0");
                        return 0;
                    }
                    res[pos]=i;
                    used[i]=1;
                    to[i]=pos;
                }
            }
        }
    }
    ll ans=1,cnt=0;
    rep(i,1,n){
        if(!deg[i])cnt++;
    }
    per(i,n,1){
        if(!SZ(col[i])){
            ans=1ll*ans*cnt%mod;
            cnt--;
            continue;
        }
        for(auto &x:col[i]){
            int u=x.fi,v=x.se;
            if(up[u]<i && up[v]<i){
                puts("0");
                return 0;
            }
            if(used[i]){
                if(res[u]!=i && res[v]!=i){
                    puts("0");
                    return 0;
                }
                deg[u]--;deg[v]--;
                if(!deg[u] && res[u]!=i)cnt++;
                if(!deg[v] && res[v]!=i)cnt++;
                continue;
            }
            if(up[u]==i && up[v]<i){
                res[u]=i;
                used[i]=1;
                deg[v]--;
                if(!deg[v])cnt++;
                continue;
            }
            if(up[v]==i && up[u]<i){
                res[v]=i;
                used[i]=1;
                deg[u]--;
                if(!deg[u])cnt++;
                continue;
            }
            ans=2ll*ans%mod;
            cnt++;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
