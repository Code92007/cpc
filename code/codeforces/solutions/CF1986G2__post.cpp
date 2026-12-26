#include<bits/stdc++.h>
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
//(pi/i)*(pj/j)=k
//(4/5)*(15/4)=3
//(4/3)*(6/2)=4
//(2/3)*(3/2)=1
const int N=5e5+10;
int t,n,p[N];
map<P,int>mp;
vector<int>fac[N];
int gcd(int x,int y){return !y?x:gcd(y,x%y);}
int main(){
    for(int i=1;i<N;++i){
        for(int j=i;j<N;j+=i){
            fac[j].pb(i);
        }
    }
    sci(t);
    while(t--){
        sci(n);
        ll ans=0;
        mp.clear();
        rep(i,1,n){
            sci(p[i]);
            int x=p[i],y=i,g=gcd(x,y);
            x/=g,y/=g;
            for(auto &v:fac[x]){//y/x
                if(mp.count({y,v})){
                    ans+=mp[{y,v}];
                }
            }
            for(auto &v:fac[x]){//x/y
                mp[{v,y}]++;
            }
        }
        ptlle(ans);
    }
    return 0;
}
