#include<bits/stdc++.h>
// #include<iostream>
// #include<map>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=1e3+10,M=200,W=205,mod=998244353;
int t,n;
ll a[N];
bool ok(){
    sci(n);
    rep(i,1,n)scanf("%lld",&a[i]);
    sort(a+1,a+n+1);
    rep(i,2,n)if(a[i]==a[i-1])return 0;
    rep(i,2,50){
        vector<int>cnt(i,0);
        rep(j,1,n)cnt[a[j]%i]++;
        if(*min_element(cnt.begin(),cnt.end())>=2)return 0;
    }
    return 1;
}
int main(){
    sci(t);
    while(t--){
        puts(ok()?"Yes":"No");
    }
    return 0;
}
