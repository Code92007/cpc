#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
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
typedef unsigned ui;
//typedef __uint128_t L;
typedef unsigned long long L;
typedef unsigned long long ull;
const int N=3e3+10;
int t,n,k,f[N],d[N];
int sol(int p){
    int res=n;
    vector<int>add(2*k+5,0),nd(2*k+5,0);
    ll mid=1ll*f[p]*d[p],l=mid-k,r=mid+k;//[w,w+k]
    int tmp=1,cnt=0,now=0;
    rep(j,1,n){
        if(j==p)continue;
        ll v=1ll*f[j]*d[j];
        if(l<=v && v<=r)add[r-v]++;
        tmp+=(mid<=v && v<=r);
        if(f[j]>=k+2){
            cnt++;
            ll x=r/f[j]*f[j];
            if(!x || x<l)return res;
            nd[r-x]++;
            if(x-f[j] && x-f[j]>=l)nd[r-(x-f[j])]++;
            now+=(mid<=x && x<=r);
        }
    }
    if(now==cnt)res=min(res,n-tmp);
    rep(j,1,k){
        now-=nd[j-1];
        tmp-=add[j-1];
        tmp+=add[j+k];
        now+=nd[j+k];
        if(now==cnt)res=min(res,n-tmp);
    }
    return res;
}
int main(){
    sci(t);
    while(t--){
        sci(n);sci(k);
        rep(i,1,n)sci(f[i]);
        rep(i,1,n)sci(d[i]);
        int ans=n;
        rep(i,1,n)ans=min(ans,sol(i));
        printf("%d\n",ans);
    }
    return 0;
}
/*
3 5
19 11 9
13 63 731
*/
