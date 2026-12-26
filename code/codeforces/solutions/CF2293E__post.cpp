#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ull,ull> P;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
const int N=5e5+10;
char s[N];
int n,m;
vector<P> v,w;
ull x[N],y[N];
ll count(vector<P> &v){
    sort(v.begin(),v.end());
    ll ans=0;
    int sz=(int)v.size();
    for(int i=0,j;i<sz;i=j){
        j=i+1;
        while(j<sz && v[j]==v[i])++j;
        ans+=1ll*(j-i)*(j-i-1)/2;
    }
    return ans;
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<=m;++i){
        x[i]=rng()*rng();
        y[i]=rng()*rng();
    }
    v.reserve(1ll*n*(m+1));
    w.reserve(n);
    for(int i=0;i<n;++i){
        scanf("%s",s);
        P h={0,0};
        int pre=0;
        for(int j=0;j<=m;++j){
            int cur=0;
            if(j<m)cur=s[j]-'0';
            if(cur!=pre){
                h.first^=x[j];
                h.second^=y[j];
            }
            pre=cur;
        }
        w.push_back(h);
        for(int j=0;j<=m;++j){
            v.push_back({h.first^x[j],h.second^y[j]});
        }
    }
    ll ans=(count(v)-1ll*(m+1)*count(w))/2;
    printf("%lld\n",ans);
    return 0;
}
