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
const int N=2e5+10,M=6e5+10;
int n,par[M],x,y,c;
vector<int>e[N];
array<int,3>now[M];
ll ans;
int find(int x){return par[x]==x?x:par[x]=find(par[x]);}
void unite(int x,int y){x=find(x);y=find(y);par[y]=x;}
int main(){
    sci(n);
    rep(i,1,n){
        sci(x);sci(y);
        y++;
        e[y].pb(x);
    }
    rep(y,0,N-1){
        e[y].pb(-N);
        e[y].pb(N);
        sort(e[y].begin(),e[y].end());
        int sz=SZ(e[y]);
        rep(i,0,sz-2){
            int l=e[y][i],r=e[y][i+1];
            if(r-l>1){
                now[++c]={y,l+1,r-1};
                par[c]=c;
            }
        }
    }
    int j=1;
    rep(i,1,c){
        while(j<=c && (now[j][0]<now[i][0]+1) || (now[j][0]==now[i][0]+1 && now[j][2]<now[i][1])){
            j++;
        }
        while(j<=c && now[j][0]==now[i][0]+1 && now[j][1]<=now[i][2]){
            unite(i,j);
            j++;
        }
        j--;//同时和i、i+1相交的区间最多只有一个
    }
    rep(i,2,c){
        if(find(i)!=find(1)){
            ans+=now[i][2]-now[i][1]+1;
        }
    }
    ptlle(ans);
    return 0;
}
