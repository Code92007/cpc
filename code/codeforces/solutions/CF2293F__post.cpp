#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1<<20,M=19;
const ll INF=0x3f3f3f3f3f3f3f3fll;
struct info{
    ll s,fl[3][2],fr[3][2],fm[3][2],cs[2];
};
info val[N];
int n,q;
info merge(const info &l,const info &r){
    info a;
    a.s=(l.s+r.s)%3;
    for(int i=0;i<3;++i){
        int k=(i+l.s)%3;
        for(int j=0;j<2;++j){
            a.fl[i][j]=min(l.fl[i][j]+r.cs[j],r.fl[k][j]);
            a.fr[i][j]=min(l.fr[i][j],r.fr[k][j]+l.cs[j]);
            a.fm[i][j]=min(l.fm[i][j],r.fm[k][j]);
            a.fm[i][j]=min(a.fm[i][j],l.fl[i][j]+r.fr[k][j]);
        }
    }
    for(int j=0;j<2;++j){
        a.cs[j]=l.cs[j]+r.cs[j];
    }
    return a;
}
info gen(int p,ll x){
    info a;
    p%=2;
    a.s=x%3;
    a.cs[p]=x;
    a.cs[p^1]=-(x/2+x%2*2);
    for(int i=0;i<3;++i){
        a.fl[i][p^1]=a.fr[i][p^1]=a.fm[i][p^1]=INF;
        a.fl[i][p]=x-(3-i)%3;
        a.fr[i][p]=x-(i+x)%3;
        a.fm[i][p]=min(a.fl[i][p],a.fr[i][p]);
    }
    return a;
}
void update(int t,int dep,int p,int id,ll x){
    if(!dep){
        val[t]=gen(id,x);
        return;
    }
    int mid=1<<(dep-1);
    if(p<mid)update(t*2+1,dep-1,p,id,x);
    else update(t*2+2,dep-1,p-mid,id,x);
    val[t]=merge(val[t*2+1],val[t*2+2]);
}
info query(int t,int dep,int l,int r){
    if(l==0 && r==(1<<dep))return val[t];
    int mid=1<<(dep-1);
    if(l>=mid)return query(t*2+2,dep-1,l-mid,r-mid);
    if(r<=mid)return query(t*2+1,dep-1,l,r);
    return merge(query(t*2+1,dep-1,l,mid),
        query(t*2+2,dep-1,0,r-mid));
}
bool check(const info &a){
    if(a.s)return false;
    for(int j=0;j<2;++j){
        if(a.cs[j]<0 || a.fl[0][j]<0 || a.fr[0][j]<0 || a.fm[0][j]<0)return false;
    }
    return true;
}
int main(){
    scanf("%d%d",&n,&q);
    for(int i=0;i<n;++i){
        ll x;
        scanf("%lld",&x);
        update(0,M,i,i,x);
    }
    while(q--){
        int op,l;
        ll r;
        scanf("%d%d%lld",&op,&l,&r);
        if(op==1)update(0,M,l-1,l-1,r);
        else{
            info cur=query(0,M,l-1,(int)r);
            puts(check(cur)?"YES":"NO");
        }
    }
    return 0;
}
