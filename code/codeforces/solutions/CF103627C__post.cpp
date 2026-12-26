#include <bits/stdc++.h>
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
const int N=21,M=(1<<20)+5;
int n,a[M];
int main(){
    sci(n);
    int up=(1<<n)-1;
    rep(i,0,up)sci(a[i]);
    rep(i,0,n-1){
        rep(j,i+1,n-1){
            rep(k,0,up){
                if(k>>i&1 || k>>j&1)continue;
                if(a[k|(1<<i)]+a[k|(1<<j)]<a[k]+a[k|(1<<i)|(1<<j)]){
                    printf("%d %d\n",k|(1<<i),k|(1<<j));
                    return 0;
                }
            }
        }
    }
    puts("-1");
    return 0;
}
