#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
using namespace std;
typedef long long ll;
const int N=3e5+10;
int t,n,a[N],b[N];
void sol(){
    set<int>l,r;
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        b[i]=i;
    }
    ll ans=0;
    for(int i=1;i<=n;++i){ // 长为i的区间 有n-i+1个 代价为i-1
        ans+=1ll*(i-1)*(n-i+1);
        r.insert(i);
    }
    sort(b+1,b+n+1,[&](int x,int y){
        return a[x]<a[y];
    });
    //(l,r]左侧不存在时，l取0表示左边都取；[l,r)，右侧不存在时，r取n+1表示右边都取
    l.insert(0);l.insert(n+1);
    r.insert(0);r.insert(n+1);
    for(int i=1;i<=n;++i){
        int p=b[i];
        l.insert(p);
        r.erase(p);
        auto it=r.lower_bound(p);
        int R=0,v=*it;
        auto suf=l.lower_bound(v);
        int L=p-(*prev(it));
        if(suf!=l.end()){R=(*suf)-v;}
        ans-=1ll*L*R;
    }
    printf("%lld\n",ans);
}
int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
