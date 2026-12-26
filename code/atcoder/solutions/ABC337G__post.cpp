#include<bits/stdc++.h>
#include<vector>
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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=2e5+10;
int n,u,v,st[N],ed[N],dfn[N],c;
ll sum[N],ans[N];
vector<int>e[N];
struct BitPre{ // 求前缀和(可改为max等)
	int n,tr[N];
	void init(int _n){
		n=_n;
		memset(tr,0,(n+1)*sizeof(*tr));
	}
	void add(int x,int v){
		for(int i=x;i<=n;i+=i&-i)
		tr[i]+=v;
	}
	int sum(int x){
		int ans=0;
		for(int i=x;i;i-=i&-i)
		ans+=tr[i];
		return ans;
	}
}tr;
void dfs(int u,int fa){
    tr.add(u,1);
    st[u]=++c;
    dfn[c]=u;
    int y1=tr.sum(u-1);
    for(auto &v:e[u]){
        if(v==fa)continue;
        int x1=tr.sum(u-1);
        dfs(v,u);
        int x2=tr.sum(u-1)-x1;
        sum[1]+=x2;
        sum[st[v]]-=x2;
        sum[ed[v]+1]+=x2;
    }
    ed[u]=c;
    int y2=tr.sum(u-1)-y1;
    int oth=u-1-y2;
    sum[st[u]]+=oth;
    sum[ed[u]+1]-=oth;
}
int main(){
    sci(n);
    tr.init(n);
    rep(i,2,n){
        sci(u),sci(v);
        e[u].pb(v);
        e[v].pb(u);
    }
    dfs(1,0);
    rep(i,1,n){
        sum[i]+=sum[i-1];
        ans[dfn[i]]=sum[i];
    }
    rep(i,1,n){
        printf("%lld%c",ans[i]," \n"[i==n]);
    }
    return 0;
}
