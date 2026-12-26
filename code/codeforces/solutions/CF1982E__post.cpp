//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<queue>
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
using namespace std;
const int N=65,mod=1e9+7;
int t,k;
ll n;
bool vis[N][N];
struct Info{
    ll len,l,r,ans;
}dp[N][N];
Info operator+(const Info &a,const Info &b){
    if(a.len==0)return b;
    if(b.len==0)return a;
    Info c;
    c.len=a.len+b.len;
    c.l=(a.len==a.l)?a.len+b.l:a.l;
    c.r=(b.len==b.r)?a.r+b.len:b.r;
    c.ans=1ll*(a.r%mod)*(b.l%mod)%mod;
    c.ans=(c.ans+a.ans)%mod;
    c.ans=(c.ans+b.ans)%mod;
    return c;
}
Info dfs(int x,int y,bool lim){
    if(y<0)return {1ll<<x,0,0,0};
	if(x<0)return {1,1,1,1};
	if(!lim && vis[x][y])return dp[x][y];
	int up=lim?(n>>x&1):1;
    Info info;
    if(!lim){
        vis[x][y]=1;
        return dp[x][y]=dfs(x-1,y,0)+dfs(x-1,y-1,0);
    }
    else{
        if(up==1)return dfs(x-1,y,0)+dfs(x-1,y-1,1);
        return dfs(x-1,y,1);
    }
}
int sol(){
    scanf("%lld%d",&n,&k);
    n--;
    return dfs(62,k,1).ans;
}
int main(){
    sci(t);
    while(t--){
        pte(sol());
    }
    return 0;
}
