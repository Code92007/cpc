#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef pair<ll,ll> P;
#define fi first
#define se second
#define pb push_back
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))

const int N=2e5+10;
int n;
ll a[N],b[N];

ll gcd(ll x,ll y){
    return !y?x:gcd(y,x%y);
}

// 将分母变成正数，并约分；调用时 q 非零。
P frac(ll p,ll q){
    if(q<0)p=-p,q=-q;
    ll g=gcd(abs(p),q);
    return P(p/g,q/g);
}

bool cmp(P x,P y){
    return (__int128)x.fi*y.se<(__int128)y.fi*x.se;
}

void upd(P &x,P y){
    if(cmp(y,x))x=y;
}

// 求 k∈[-1,1] 时，Σ|b[i]-k*a[i]| 的最小值。
P cal(){
    ll pre=0;
    vector<pair<P,ll>> v;
    v.reserve(n);

    rep(i,1,n){
        if(!a[i])pre+=abs(b[i]);
        else v.pb({frac(b[i],a[i]),abs(a[i])});
    }

    if(!SZ(v))return P(pre,1);

    sort(v.begin(),v.end(),[&](const pair<P,ll> &x,const pair<P,ll> &y){
        return cmp(x.fi,y.fi);
    });

    ll tot=0,now=0;
    for(auto &z:v){
      tot+=z.se;
    }

    int w=0;
    rep(i,0,SZ(v)-1){
        now+=v[i].se;
        if(2ll*now>=tot){
            w=i;
            break;
        }
    }

    P tar=v[w].fi;
    if(cmp(tar,P(-1,1)))tar=P(-1,1);
    if(cmp(P(1,1),tar))tar=P(1,1);

    ll p=pre*tar.se,q=tar.se;
    rep(i,1,n){
        if(!a[i])continue;
        p+=abs(b[i]*q-a[i]*tar.fi);
    }

    return P(p,q);
}

int main(){
    sci(n);
    rep(i,1,n)scanf("%lld",&a[i]);
    rep(i,1,n)scanf("%lld",&b[i]);

    P ans=cal();
    rep(i,1,n)swap(a[i],b[i]);
    upd(ans,cal());

    ll g=gcd(ans.fi,ans.se);
    ans.fi/=g,ans.se/=g;
    printf("%lld %lld\n",ans.fi,ans.se);
    return 0;
}
