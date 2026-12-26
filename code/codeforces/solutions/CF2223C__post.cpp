#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+10;
const ll M=1e18;
int t,n,q,fa[N],go[N];
ll dis[N],a[N],p[N];
vector<int> e[N];

int child(int u,ll m){
    return e[u][(m+dis[u])%e[u].size()];
}

void sol(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<=n;++i){
        e[i].clear();
        a[i]=-1;
        go[i]=i;//go[i]用于路径压缩，表示无论出发时刻m是什么时，点i的唯一可达后代，如果后代不唯一就令go[i]=i
    }
    for(int i=2;i<=n;++i){
        scanf("%d",&fa[i]);
        e[fa[i]].push_back(i);
    }
    for(int i=2;i<=n;++i){
        int w;
        scanf("%d",&w);
        dis[i]=dis[fa[i]]+w;
    }

    a[1]=0,p[1]=1;//a[i]首项，p[i]是公差，表示ai,ai+pi,ai+2pi,...这些时刻可以走到i
    for(int u=1;u<=n;++u){
        if(a[u]<0 || e[u].empty())continue;//u没有被走到，或者u是叶子没有儿子，就不需要处理u的儿子了
        ll m=a[u];
        int cnt=0;
        while(m<=M){
            int v=child(u,m);
            if(a[v]!=-1)break;//v被转一圈后第二次访问，说明其他儿子都访问过一遍了，就break
            a[v]=m;//v的首次被访问时刻，也就是首项
            ++cnt;//u有多少个不同的儿子被访问了
            m+=p[u];//考虑等差数列下一项
        }
        if(cnt==1)go[u]=child(u,a[u]);//如果只有一个儿子被访问，说明走到u的时候一定会走到v，那u和v=child(u,a[u])的等差数列完全相同，路径可以被压缩
        for(int v:e[u]){
            p[v]=m>M?M+1:m-a[u];//如果第二次访问v的时刻av+pv>1e18就无需关注公差了，否则公差就是遍历一圈儿子的用时
        }
    }
    for(int u=n;u>=1;--u){
        go[u]=go[go[u]];//倍增，把公差不变的路径压缩掉，这样其余部分每次公差至少*2，60次即可跳得1e18
    }

    for(int i=1;i<=q;++i){
        ll m;
        scanf("%lld",&m);
        int u=go[1];
        while(!e[u].empty()){//只要没走到叶子就继续走，路径压缩后实际最多走logM步，注意因为每个点的等差数列讨论的都是出发时刻，所以m并不需要动态加树上距离
            u=go[child(u,m)];
        }
        printf("%d%c",u,i==q?'\n':' ');
    }
}

int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
