#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<cmath>
#include<set>
#include<algorithm>
#include<functional>
using namespace std;
typedef pair<int,int> P;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define sci(x) scanf("%d",&(x))
#define pb push_back
#define fi first
#define se second
const int N=5e5+10;
int n,a[N],b[N];
int main()
{
	scanf("%d",&n);
	rep(i,0,n-1)sci(a[i]),sci(b[i]);
    per(k,20,0){
        int up=1<<k;
        vector<vector<P> > e(up+n);//a[i]-b[i] 看成一个点i 连向对应的只需低k位的虚点
        rep(i,0,n-1){//(u^v)%(1<<k)==0 (u%(1<<k))==(v%(1<<k))
            e[a[i]&(up-1)].pb(P(i+up,2*i));//2*i 既是点号也是边号
            e[i+up].pb(P(a[i]&(up-1),2*i));//为了防止点号冲突 对i加up处理
            e[b[i]&(up-1)].pb(P(i+up,2*i+1));
            e[i+up].pb(P(b[i]&(up-1),2*i+1));
        }
        bool ok=1;
        rep(i,0,up+n-1){//奇度 无解
            if(e[i].size()%2){
                ok=0;
                break;
            }
        }
        if(!ok)continue;
        vector<int> ans;
        vector<bool> vis(2*n);
        function <void(int,int)> dfs=[&](int u,int fa){//lambda表达式
            while(e[u].size()){
                P x=e[u].back();e[u].pop_back();//弧优化
                int v=x.fi,id=x.se;
                if(!vis[id]){
                    vis[id]=1;
                    dfs(v,id);
                }
            }
            if(fa!=-1)ans.pb(fa);//既是当前边号 也是一端的点号
        };
        rep(i,0,up+n-1){
            if(e[i].size()){
                dfs(i,-1);
                break;
            }
        }
        if(ans.size()<2*n)continue;//图不连通 无解
        printf("%d\n",k);
        for(auto x:ans){
            printf("%d ",x+1);
        }
        puts("");
        break;
    }
	return 0;
}
