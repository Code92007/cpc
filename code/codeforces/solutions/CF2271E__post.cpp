#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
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
const int N=2e5+10;
int t,n,k,a[N],cnt[N];
bool ok(int x){
    rep(i,1,n){
        cnt[i]=a[i];
    }
    ll lim=k+n+2ll*x;
    int removed=0,splits=0;
    per(i,n,1){
        ll capacity=max(0ll,lim-i-removed);
        int keep=min<ll>(cnt[i],capacity);
        int need=cnt[i]-keep;
        removed+=keep;
        splits+=need;
        if(splits>x)return 0;
        if(need){
            if(i==1)return 0;
            cnt[(i+1)/2]+=2*need;
        }
    }
    return 1;
}

int main(){
    sci(t);
    while(t--){
        sci(n),sci(k);
        rep(i,1,n){
            a[i]=0;
        }
        rep(i,1,n){
            int x;
            sci(x);
            a[x]++;
        }
        int l=0,r=n-k;
        while(l<r){
            int mid=(l+r)/2;
            if(ok(mid))r=mid;
            else l=mid+1;
        }
        ptlle(n+2ll*l);
    }
    return 0;
}
