//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<map>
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
const int N=5e3+10;
int n,u,v,deg[N],ans[N];
vector<int>e[N];
queue<int>q;
int main(){
    sci(n);
    rep(i,2,n){
        sci(u),sci(v);
        deg[u]++;
        deg[v]++;
        e[u].pb(v);
        e[v].pb(u);
    }
    rep(i,1,n){
        if(deg[i]==1){
            q.push(i);
        }
    }
    while(SZ(q)>=2){
        int u=q.front();q.pop();
        int v=q.front();q.pop();
        ans[u]=v;
        ans[v]=u;
        for(auto &x:{u,v}){
            for(auto &y:e[x]){
                deg[y]--;
                if(deg[y]==1){
                    q.push(y);
                }
            }
        }
    }
    if(SZ(q)==1){
        int u=q.front();
        ans[u]=u;
    }
    rep(i,1,n){
        printf("%d ",ans[i]);
    }
    return 0;
}
