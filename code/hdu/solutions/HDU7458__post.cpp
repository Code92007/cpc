#include<iostream>
#include<cstdio>
#include<cstring>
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
namespace fastIO
{
    static char buf[100000],*h=buf,*d=buf;//缓存开大可减少读入时间，看题目给的空间
    #define gc h==d&&(d=(h=buf)+fread(buf,1,100000,stdin),h==d)?EOF:*h++//不能用fread则换成getchar
    template<typename T>
    inline void read(T&x)
    {
        int f = 1;x = 0;
        register char c(gc);
        while(c>'9'||c<'0'){
            if(c == '-') f = -1;
            c=gc;
        }
        while(c<='9'&&c>='0')x=(x<<1)+(x<<3)+(c^48),c=gc;
        x *= f;
    }
    template<typename T>
    void output(T x)
    {
        if(x<0){putchar('-');x=~(x-1);}
        static int s[20],top=0;
        while(x){s[++top]=x%10;x/=10;}
        if(!top)s[++top]=0;
        while(top)putchar(s[top--]+'0');
    }
}
using namespace fastIO;
const int N=2e5+10;
int t,n,c[N],w[N],u,v;
vector<int>e[N];
map<int,ll>mp[N];
ll ans,dp[N],now[N];
void dfs(int u,int fa){
    ll sum=0;
    for(auto &v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
        sum+=dp[v];
    }
    ll pre=0;//pre表示对上一次对mp[u]全局加标记，now表示这一次对mp[u]的全局加标记
    for(auto &v:e[u]){
        if(v==fa)continue;
        if(mp[u].size()<mp[v].size()){
            mp[u].swap(mp[v]);
            for(auto &x:mp[v]){
                if(mp[u].count(x.fi))dp[u]=max(dp[u],now[u]+mp[u][x.fi]+now[v]+x.se-dp[v]);
            }
            pre=now[u];
            now[u]=now[v]+sum-dp[v];
            for(auto &x:mp[v]){
                ll z=x.se+pre-now[u];
                if(mp[u].count(x.fi))mp[u][x.fi]=max(mp[u][x.fi],z);
                else mp[u][x.fi]=z;
            }
        }
        else{
            for(auto &x:mp[v]){
                if(mp[u].count(x.fi))dp[u]=max(dp[u],now[u]+mp[u][x.fi]+now[v]+x.se-dp[v]);
            }
            for(auto &x:mp[v]){
                ll z=x.se+sum-dp[v]-now[u]+now[v];
                if(mp[u].count(x.fi))mp[u][x.fi]=max(mp[u][x.fi],z);
                else mp[u][x.fi]=z;
            }
        }
        mp[v].clear();
    }
    if(mp[u].count(c[u])){
        dp[u]=max(dp[u],now[u]+mp[u][c[u]]+w[u]);
    }
    dp[u]=max(dp[u],sum);
    //printf("u:%d dp:%lld\n",u,dp[u]);
    ll z=sum+w[u]-now[u];
    if(mp[u].count(c[u]))mp[u][c[u]]=max(mp[u][c[u]],z);
    else mp[u][c[u]]=z;
}
int main(){
    read(t);
    while(t--){
        read(n);
        for(int i=1;i<=n;++i){
            e[i].clear();
            dp[i]=now[i]=0;
            mp[i].clear();
            read(c[i]);
        }
        for(int i=1;i<=n;++i)read(w[i]);
        for(int i=2;i<=n;++i){
            read(u);read(v);
            e[u].pb(v);
            e[v].pb(u);
        }
        dfs(1,0);
        ptlle(dp[1]);
    }
    return 0;
}
/*
1
7
3 1 1 2 2 2 3
2 4 1 5 4 6 2
1 2
1 3
2 4
2 5
3 6
3 7
*/
