//#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,a[N],tr[N];
ll k,b[N],c[N],sum[N];
void add(int x,int v){
    for(;x;x-=x&-x){
        tr[x]+=v;
    }
}
int ask(int x){
    int res=0;
    for(;x<=n+1;x+=x&-x){
        res+=tr[x];
    }
    return res;
}
ll cal(ll x){
    b[0]=c[0]=0;
    for(int i=1;i<=n;++i){
        b[i]=sum[i]-1ll*x*i;
        c[i]=b[i];
    }
    sort(c,c+n+1);
    for(int i=0;i<=n+1;++i){
        tr[i]=0;
    }
    for(int i=0;i<=n;++i){
        b[i]=lower_bound(c,c+n+1,b[i])-c;
        b[i]++;
    }
    ll ans=0;
    for(int i=0;i<=n;++i){
        if(i)ans+=ask(b[i]+1);
        add(b[i],1);
    }
    return 1ll*n*(n+1)/2-ans;
}
int main(){
    scanf("%d%lld",&n,&k);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        sum[i]=sum[i-1]+a[i];
    }
    int l=1,r=1e9;
    k=1ll*n*(n+1)/2-k+1;
    while(l<=r){
        int mid=(l+r)/2;
        if(cal(mid)>=k)l=mid+1;
        else r=mid-1;
    }
    printf("%d\n",r);
    return 0;
}