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
const int N=1e5+10;
int t,n,dp[N];
int main(){
    sci(t);
    while(t--){
        sci(n);
        n++;
        n-=n&(-n);
        puts(!n?"guchu":"liuchu");
    }
    // dp[1]=0;
    // dp[2]=1;
    // rep(i,3,100){
    //     for(int j=1;j<=i/2;++j){
    //         if(dp[i-j]==0)dp[i]=1;
    //     }
    //     printf("i:%d dp:%d\n",i,dp[i]);
    // }
    return 0;
}