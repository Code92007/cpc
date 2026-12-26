//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<cmath>
#include<algorithm>
#include<random>
#include<map>
#include<unordered_map>
#include<set>
#define ll long long
#define ull unsigned ll
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef double db;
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
const int N=5e3+10;
int n,m,a,b,k,par[N];
ll x[N],y[N];//(a,b)->(x,y)
ll dot(int x1,int y1,int x2,int y2){
    return 1ll*x1*x2+1ll*y1*y2;
}
ll det(int x1,int y1,int x2,int y2){
    return 1ll*x1*y2-1ll*x2*y1;
}
int find(int x){
    return par[x]==x?x:par[x]=find(par[x]);
}
void uni(int x,int y){
    x=find(x),y=find(y);
    if(x==y)return;
    par[x]=y;
}
int main(){
    scanf("%d%d%d%d%d",&n,&m,&a,&b,&k);
    rep(i,1,k){
        par[i]=i;
        scanf("%lld%lld",&x[i],&y[i]);
        x[i]-=a,y[i]-=b;
    }
    rep(i,1,k){
        rep(j,i+1,k){
            if(det(x[i],y[i],x[j],y[j])==0 && dot(x[i],y[i],x[j],y[j])>0){
                uni(i,j);
            }
        }
    }
    int ans=0;
    rep(i,1,k){
        ans+=(find(i)==i);
    }
    pte(ans);
    return 0;
}