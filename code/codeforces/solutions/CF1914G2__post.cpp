#include<bits/stdc++.h>
// #include<iostream>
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
mt19937_64 rng((ll) chrono::steady_clock::now().time_since_epoch().count());
const int N=2e5+10,mod=998244353;
int t,n,a[N<<1];
ll sum[N],hs[N];
map<ll,int>las;
int main(){
    //freopen("1.out","w",stdout);
    sci(t);
    while(t--){
        sci(n);
        rep(i,1,n)hs[i]=rng();
        int cnt=0,ans=1;
        las.clear();
        rep(i,1,2*n){
            sci(a[i]);
            sum[i]=sum[i-1]^hs[a[i]];
            las[sum[i]]=i;
            if(!sum[i])cnt++;
            //printf("i:%d sum:%d\n",i,sum[i]);
        }
        rep(i,0,2*n-1){
            if(sum[i])continue;
            int j=i+1,c=1; // 1 2 2 1
            while(sum[j]){// 1 2 3 1 3 2
                j=las[sum[j]]; // 走到相同异或值的最后一个位置
                j++;
                c++;
                if(!sum[j])break;
                //printf("i:%d j:%d\n",i,j);
            }
            ans=1ll*ans*c%mod;
        }
        printf("%d %d\n",cnt,ans);
    }
    return 0;
}
