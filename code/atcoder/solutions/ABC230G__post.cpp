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
const int N=2e5+10;
int n,p[N],a[N];
vector<int>fac[N],tmp;
map<int,ll>bs;
ll dp[N],f[N],res;
//x内任取两个 gcd大于1的(i,j)方案数
ll cal(vector<int>&x){
    bs.clear();
    for(auto &v:x){
        for(auto &d:fac[v]){
            bs[d]++;
        }
    }
    int c=0;
    for(auto &x:bs){
        x.se=1ll*x.se*(x.se+1)/2;
        a[++c]=x.fi;
        f[x.fi]=x.se;
    }
    ll ans=0;
    //printf("c:%d v:%d\n",c,a[1]);
    per(i,c,1){
        int v=a[i];
        if(v==1)break;
        ll w=f[v];
        for(auto &d:fac[v]){
            f[d]-=w;
        }
        ans+=w;
    }
    return ans;
}
int main(){
    sci(n);
    rep(i,1,n)sci(p[i]);
    rep(i,1,n){
        for(int j=i;j<=n;j+=i){
            fac[j].pb(i);
        }
    }
    per(i,n,2){
        tmp.clear();
        for(int j=i;j<=n;j+=i){
            tmp.pb(p[j]);
        }
        dp[i]=cal(tmp);
        //printf("i:%d dp1:%lld\n",i,dp[i]);
        for(int j=2*i;j<=n;j+=i){
            dp[i]-=dp[j];
        }
        //printf("i:%d dp2:%lld\n",i,dp[i]);
        res+=dp[i];
    }
    printf("%lld\n",res);
    return 0;
}
