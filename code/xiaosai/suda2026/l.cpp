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
const int N=1e6+10,INF=0x3f3f3f3f;
int n,k,a[N],b[N],f[N],g[N];
int main(){
    sci(n),sci(k);
    rep(i,1,n)sci(a[i]);
    memset(b,INF,sizeof b);
    rep(i,1,n){
        f[i]=lower_bound(b,b+n,a[i])-b;
        *lower_bound(b,b+n,a[i])=a[i];
    }
    //printf("fk:%d\n",f[k]);
    memset(b,INF,sizeof b);
    per(i,n,1){
        g[i]=lower_bound(b,b+n,-a[i])-b;
        *lower_bound(b,b+n,-a[i])=-a[i];
    }
    //printf("gk:%d\n",g[k]);
    printf("%d\n",f[k]+g[k]+1);
    return 0;
}