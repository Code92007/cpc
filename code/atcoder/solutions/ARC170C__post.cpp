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
const int N=5e3+10,mod=998244353;
int n,m,dp[N][N],v;//dp[i][j]表示前i个出现了j种不同的数字且s[1,i]合法的方案数，前i个最多i种
void add(int &x,int y){
    x=(x+y)%mod;
}
int main(){
    sci(n),sci(m);
    dp[0][0]=1;
    rep(i,0,n-1){
        sci(v);
        if(v==1){//[0,m] 共m+1种 只有之前<m+1种才可以 插入最小空隙 方案唯一
            rep(j,0,min(i,m)){
                add(dp[i+1][j+1],dp[i][j]);
            }
        }
        else{// 要么新增一种，要么没有新增，但是新增一种的时候有一个值不能选，也就是m+1-j种里只能选m-j种，否则s[i]=1不合法
            rep(j,0,min(i,m+1)){
                if(j<m)add(dp[i+1][j+1],1ll*(m-j)*dp[i][j]%mod); // 新增一种
                if(j)add(dp[i+1][j],1ll*j*dp[i][j]%mod);// 不新增
            }
        }
    }
    int ans=0;
    rep(i,0,min(n,m+1)){
        add(ans,dp[n][i]);
    }
    pte(ans);
    return 0;
}
