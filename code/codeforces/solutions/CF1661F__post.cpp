#include<bits/stdc++.h>
using namespace std;
const int INF=0x3f3f3f3f,N=2e5+10;
#define dbg1(x) cerr<<(#x)<<" "<<(x)<<" ";
#define dbg2(x) cerr<<(#x)<<" "<<(x)<<" "<<endl;
typedef long long ll;
const ll mx=1e18;
int n,a[N];
ll b[N],m,ans,tot1,sum1;
ll sq(ll x){
    return x*x;
}
ll cal(ll x,ll a){//长为x分成m段的代价
    if(a>x)return x;
    ll v=x%a,r=x/a;
    ll ans=v*sq(r+1)+(a-v)*sq(r);
    return ans;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        b[i]=a[i]-a[i-1];
    }
    scanf("%lld",&m);
    ll l=0,r=mx;
    while(l<=r){
        ll mid=(l+r)/2,sum=0;
        for(int i=1;i<=n;++i){
            ll L=1,R=b[i];
            while(L<=R){
                ll M=(L+R)/2;
                if(cal(b[i],M)-cal(b[i],M+1)>=mid){
                    L=M+1;
                }
                else{
                    R=M-1;
                }
            }
            sum+=cal(b[i],L);
        }
        if(sum<=m){
            l=mid+1;
        }
        else{
            r=mid-1;
        }
    }
    for(int i=1;i<=n;++i){
        ll L=1,R=b[i];
        while(L<=R){
            ll M=(L+R)/2;
            if(cal(b[i],M)-cal(b[i],M+1)>=r){
                L=M+1;
            }
            else{
                R=M-1;
            }
        }
        sum1+=cal(b[i],L);
        tot1+=L-1;
    }
    printf("%lld\n",tot1-(m-sum1)/r);
    return 0;
}
