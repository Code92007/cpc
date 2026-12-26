#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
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
const int N=1e5+10;
int t,n,a[N];
int gcd(int x,int y){
    return !y?x:gcd(y,x%y);
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        int g=0,mn=0;
        rep(i,1,n){
            sci(a[i]);
            g=gcd(g,a[i]);
        }
        ll ans=0;
        rep(i,1,n){
            if(mn==g){
                ans+=1ll*(n-i+1)*mn;
                break;
            }
            int nmn=N;
            rep(j,1,n){
                nmn=min(nmn,gcd(mn,a[j]));
            }
            mn=nmn;
            ans+=mn;
        }
        ptlle(ans);
    }
    return 0;
}
