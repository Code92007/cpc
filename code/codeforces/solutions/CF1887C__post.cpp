//#include <bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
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
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
const int N=5e5+10;
map<int,ll>mp;
array<int,3>op[N];
int t,n,q,pos,a[N],l,r,w;
ll add[N];
int main(){
    sci(t);
    while(t--){
        sci(n);
        mp.clear();
        pos=0;
        rep(i,1,n){
            sci(a[i]);
            add[i]=0;
        }
        sci(q);
        rep(i,1,q){
            sci(l),sci(r),sci(w);
            op[i]={l,r,w};
            mp[l]+=w;
            mp[r+1]-=w;
            if(!mp[l])mp.erase(mp.find(l));
            if(!mp[r+1])mp.erase(mp.find(r+1));
            if(mp.size() && mp.begin()->se<0){
                pos=i;
                mp.clear();
            }
        }
        rep(i,1,pos){
            auto [l,r,w]=op[i];
            add[l]+=w;
            add[r+1]-=w;
        }
        rep(i,1,n){
            add[i]+=add[i-1];
        }
        rep(i,1,n){
            printf("%lld%c",a[i]+add[i]," \n"[i==n]);
        }
    }
    return 0;
}
