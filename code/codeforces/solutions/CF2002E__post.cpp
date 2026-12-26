//#include <bits/stdc++.h>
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
const int N=3e5+10;
int t,n,stk[N],c;
ll a[N],b[N],ans[N];
int main(){
    sci(t);
    while(t--){
        sci(n);
        c=0;
        rep(i,1,n){
            scanf("%lld%lld",&a[i],&b[i]);
            ll now=0;
            while(c){
                if(b[i]!=b[stk[c]]){
                    if(a[stk[c]]<a[i])now=a[stk[c--]];
                    else break;
                }
                else{
                    a[i]+=a[stk[c--]]-now;
                    now=0;
                }
            }
            stk[++c]=i;
            ans[i]=a[stk[1]];
        }
        rep(i,1,n){
            printf("%lld%c",ans[i]," \n"[i==n]);
        }
    }
    return 0;
}
