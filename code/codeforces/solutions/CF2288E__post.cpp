#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=5e4+10;
int t,n,m,mx,ans[N];
bool vis[N];
vector<int>d[N];
vector<P>Q[N];
bitset<N>s[N],f;
int main(){
    scanf("%d",&t);
    for(int i=1;i<=t;++i){
        scanf("%d%d",&n,&m);
        if(n>m)continue;
        Q[m].push_back(P(i,n));
        mx=max(mx,m);
    }
    // 筛掉含平方因子的桶编号。
    for(int i=2;i*i<=mx;++i){
        int x=i*i;
        for(int j=x;j<=mx;j+=x)
            vis[j]=1;
    }
    for(int i=1;i<=mx;++i){
        if(vis[i])continue;
        for(int j=i;j<=mx;j+=i)
            d[j].push_back(i);
    }
    for(int i=1;i<=mx;++i){
        f.reset();
        for(int v:d[i])
            f^=s[v];
        f<<=1;
        f[1]=1;
        for(int v:d[i])
            s[v]^=f;
        for(auto &x:Q[i]){
            int id=x.first,n=x.second;
            ans[id]=s[1][n];
        }
    }
    for(int i=1;i<=t;++i){
        printf("%d\n",ans[i]);
    }
    return 0;
}
