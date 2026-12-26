#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<algorithm>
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
const int N=2e5+10;
int t,n,dep[N][2],mx[2];
ll k;
bool sol(){
    ll lb=2*(n-1),ub=1ll*n*(n-1)/2+n/2;
    if(k<lb || k>ub || k%2)return 0;
    k-=lb;
    dep[1][0]=dep[1][1]=1;
    mx[0]=mx[1]=1;
    k/=2;
    vector<P>ans;
    rep(i,2,n){
        int f=i%2;
        ll l=2,r=mx[f]+1;
        int x=min(1ll*r-l,k),d=l+x;
        k-=x;
        ans.pb(P(dep[d-1][f],i));
        dep[d][f]=i;
        mx[f]=max(mx[f],d);
    }
    for(auto &x:ans){
        printf("%d %d\n",x.fi,x.se);
    }
    return 1;
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        scanf("%lld",&k);
        if(!sol())puts("-1");
    }
    return 0;
}
