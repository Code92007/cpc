// #include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
// #include<map>
// #include<random>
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
const int N=5e3+10,INF=0x3f3f3f3f;
int t,n,a[N],dp[N],cnt[N];//dp[i]表示只考虑[1,i]i必取的最多剩多少个
void ckmax(int &x,int y){
    x=max(x,y);
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        rep(i,1,n){
            sci(a[i]);
        }
        rep(i,1,n+1){
            dp[i]=-INF;
            rep(j,1,n)cnt[j]=0;
            int mx=0;
            per(j,i,1){
                int sz=i-j;
                //[j,i-1]是可删完的,dp[j-1]就能转移到dp[i] 特判dp[i-1]->dp[i]
                //dp[0]可以转移到任意颜色 任意颜色都能转移到dp[n+1]
                if(sz%2==0 && 2*mx<=sz && (a[j-1]==a[i] || j-1==0 || i==n+1)){
                    dp[i]=max(dp[i],dp[j-1]+1);
                }
                cnt[a[j-1]]++;
                mx=max(mx,cnt[a[j-1]]);
            }
            //printf("i:%d dp:%d\n",i,dp[i]);
        }
        printf("%d\n",dp[n+1]-1);
    }
    return 0;
}
/*
2 7 2 7 2
*/
