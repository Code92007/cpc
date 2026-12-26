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
const int N=2e5+10,mod=998244353,inv2=(mod+1)/2;
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int n,h,x[N],id[N],par[N],ans[N],cnt[N],zero;
int stk[N],c,l[N],r[N];
int main(){
    sci(n),sci(h);
    rep(i,1,n){
        sci(x[i]);
        id[i]=i;
        par[i]=i;
    }
    sort(id+1,id+n+1,[&](int a,int b){
        return x[a]<x[b];
    });
    rep(i,1,n){
        int p=id[i],pre=id[i-1];
        if(i==1 || x[pre]<x[p]-h)par[p]=p,c=0,zero++;
        else par[p]=par[pre];
        if(stk[c]<=p)cnt[p]++;
        while(c && stk[c]>p)c--;
        l[p]=c;
        stk[++c]=p;
    }
    //stk[c=0]=0;
    c=0;
    per(i,n,1){
        int p=id[i];
        if(c && x[stk[c]]>x[p]+h)c=0;
        if(stk[c]<=p)cnt[p]++;
        while(c && stk[c]>p)c--;
        r[p]=c;
        stk[++c]=p;
    }
    int prob=1,bs=1ll*modpow(2,n,mod);
    rep(i,1,n){
        //printf("i:%d par:%d cnt:%d l+r:%d ans:%d\n",i,par[i],cnt[i],l[i]+r[i],ans[par[i]]);
        int &p=ans[par[i]];
        if(p)prob=1ll*prob*modpow(p,mod-2,mod)%mod;
        else zero--;
        int add=1ll*cnt[i]*inv2%mod*modpow(inv2,l[i]+r[i],mod)%mod;
        int ans=zero?0:1ll*prob*add%mod*bs%mod;
        printf("%d%c",ans," \n"[i==n]);
        p=(p+add)%mod;
        if(p)prob=1ll*prob*p%mod;
        else zero++;
    }
    return 0;
}
