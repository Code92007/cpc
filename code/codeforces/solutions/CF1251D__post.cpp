#include<bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
#define lson p<<1,l,mid
#define rson p<<1|1,mid+1,r
using namespace std;
typedef long long ll;
const int N=2e5+10;
typedef pair<ll,ll> P;
ll s;
int t,n;
P a[N];
bool ok(int x){
    int ls=0,rs=0,in=0;
    ll sum=0;
    for(int i=1;i<=n;++i){
        if(a[i].se<x)ls++,sum+=a[i].fi;
        else if(a[i].fi>x)rs++,sum+=a[i].fi;
        else in++;
    }
    if(ls>(n-1)/2)return 0;//小的太多 只能往小
    if(rs>(n-1)/2)return 1;//只能往大
    for(int i=1;i<=n;++i){
        if(a[i].fi<=x && a[i].se>=x){
            if(ls<(n-1)/2){
                sum+=a[i].fi;
                ls++;
            }
            else{
                sum+=x;
            }
        }
    }
    if(sum<=s)return 1;//合法 可以往大
    return 0;//不合法 只能往小
}
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d%lld",&n,&s);
        for(int i=1;i<=n;++i){
            scanf("%d%d",&a[i].fi,&a[i].se);
        }
        sort(a+1,a+n+1);
        int L=0,R=1e9;
        while(L<=R){
            int mid=(L+R)/2;
            if(ok(mid))L=mid+1;
            else R=mid-1;
        }
        printf("%d\n",R);
    }
    return 0;
}
