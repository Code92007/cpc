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
typedef pair<int,int> P;
const int N=1e5+10;
int t,n;
map<P,P>mp;
vector<int>ans;
P ask(int l,int r){
    if(mp.count(P(l,r)))return mp[P(l,r)];
    printf("? %d %d\n",l,r);
    fflush(stdout);
    int x,y;
    scanf("%d%d",&x,&y);
    return mp[P(l,r)]=P(x,y);
}
void cdq(int l,int r,int w,ll sum){
    if(w==1){
        ans.pb(sum);
        return;
    }
    int mid=(l+r)/2;
    P x=ask(l,mid);
    if(x.fi==1){
        ans.pb(x.se);
    }
    else if(x.fi>1){
        cdq(l,mid,x.fi,x.se);
    }
    P y=P(w-x.fi,sum-x.se);
    mp[P(mid+1,r)]=y;
    if(y.fi==1){
        ans.pb(y.se);
    }
    else if(y.fi>1){
        cdq(mid+1,r,y.fi,y.se);
    }
}
int main(){
    sci(t);
    while(t--){
        mp.clear();
        ans.clear();
        sci(n);
        int up=1e5;
        P x=ask(1,up);
        cdq(1,up,x.fi,x.se);
        printf("!");
        sort(ans.begin(),ans.end());
        for(auto &v:ans){
            printf(" %d",v);
        }
        puts("");
        fflush(stdout);
    }
    return 0;
}