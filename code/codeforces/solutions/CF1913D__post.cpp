// #include<bits/stdc++.h>
#include<iostream>
// #include<map>
// #include<random>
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
//mt19937_64 rng((ll) chrono::steady_clock::now().time_since_epoch().count());
const int N=3e5+10,mod=998244353;
int t,n,c,a[N],stk[N],dp[N],sum[N],sum2[N];
int main(){
    sci(t);
    while(t--){
        sci(n);
        c=0;
        dp[0]=sum[0]=1;
        rep(i,1,n){
            sci(a[i]);
            while(c && a[stk[c]]>=a[i]){
                c--;
            }
            dp[i]=(sum2[c]+sum[i-1])%mod;
            //printf("i:%d c:%d stk:%d\n",i,c,stk[c]);
            if(c)dp[i]=(dp[i]-sum[stk[c]]+mod)%mod;
            stk[++c]=i;
            sum[i]=(sum[i-1]+dp[i])%mod;
            sum2[c]=(sum2[c-1]+dp[i])%mod;
            //printf("i:%d dp:%d\n",i,dp[i]);
        }
        printf("%d\n",sum2[c]);//最后一个值是哪个值，栈底小，栈顶大，左侧自然满足，右侧没有被pop，说明也满足
    }
    return 0;
}
