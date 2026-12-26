#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
using namespace std;
const int N=2e6+10;
int n,q,k,p,x,y,z,a[N],b[N],_a[N],_b[N],id[N],lg[N];
int stk[N],ls[N],rs[N],lb[N],rb[N],par[N];
ll sum[N],ans[N];
ll cal(ll l,ll r){
    return sum[r]-sum[l-1];
}
void dfs(int L,int R,int rt,ll lim){
    if(L>R)return;
    if(L==R){
        ans[L]=max(ans[L],lim);
        return;
    }
    ll llim=lim,rlim=lim;
    llim=max(llim,a[rt]-cal(lb[rt]+1,rt-1));
    rlim=max(rlim,a[rt]-cal(rt+1,rb[rt]-1));
    dfs(L,rt-1,ls[rt],llim);
    dfs(rt,R,rs[rt],rlim);
}
int main(){
    scanf("%d",&n);
    rep(i,1,n)scanf("%d",&_a[i]);
    rep(i,1,n)scanf("%d",&_b[i]);
    scanf("%d",&q);
    while(q--){
        scanf("%d",&k);
        rep(i,1,n){
            a[i]=_a[i];
            b[i]=_b[i];
        }
        rep(i,1,k){
            scanf("%d%d%d",&x,&y,&z);
            a[x]=y,b[x]=z;
        }
        int c=0;
        rep(i,1,n){
            ls[i]=rs[i]=par[i]=0;
            sum[i]=sum[i-1]+b[i];
            ans[i]=min(a[i],a[i+1]);
            lb[i]=0;rb[i]=n+1;
        }
        rep(i,1,n){
            while(c && a[stk[c]]<a[i]){
                ls[i]=stk[c];
                rb[stk[c--]]=i;
            }
            par[i]=stk[c];
            lb[i]=stk[c];
		    par[ls[i]]=i;
            if(par[i])rs[par[i]]=i;
            stk[++c]=i;
        }
        dfs(1,n-1,stk[1],0);
        ll res=0;
        rep(i,1,n-1){
            res^=ans[i];
            //printf("%lld%c",ans[i]," \n"[i==n-1]);
        }
        printf("%lld\n",res);
    }
    return 0;
}
