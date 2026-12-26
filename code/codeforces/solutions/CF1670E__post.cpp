#include<bits/stdc++.h>
//#include<iostream>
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
const int N=(1<<17)+5;
int t,p,n,u[N],v[N],a[N],b[N],dep[N],c;
vector<P>e[N];
void dfs(int u,int fa,int w){
    a[u]=w;
    for(auto &x:e[u]){
        int v=x.fi,id=x.se;
        if(v==fa)continue;
        c++;
        dep[v]=dep[u]+1;
        if(dep[v]&1){
            b[id]=n+c;
            dfs(v,u,c);
        }
        else{
            b[id]=c;
            dfs(v,u,n+c);
        }
    }
}
void sol(){
    sci(p);
    n=(1<<p);
    rep(i,1,n)e[i].clear();
    c=0;
    rep(i,1,n-1){
        sci(u[i]),sci(v[i]);
        e[u[i]].pb(P(v[i],i));
        e[v[i]].pb(P(u[i],i));
    }
    dfs(1,0,n);
    puts("1");
    rep(i,1,n)printf("%d%c",a[i]," \n"[i==n]);
    rep(i,1,n-1)printf("%d%c",b[i]," \n"[i==n-1]);
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
