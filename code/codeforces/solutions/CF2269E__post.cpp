#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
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
const int V=1<<18;

int t,n,a[N],s[N];
int l[N<<1],r[N<<1],ls[N],rs[N],keep[N<<1];
int cnt[V];
vector<int>st,ord;

bool check(int m){
    for(auto &u:ord){
        if(u>n){
            if(keep[u])cnt[s[u-n-1]&m]++;
            continue;
        }

        int v=rs[u];
        if((a[u]&m)==m){
            int bad=(r[v]<u?u-1:u);
            rep(i,l[v],r[v]){
                int need=(s[i]&m)^m;
                if(cnt[need]>(i==bad))return true;
            }
        }

        rep(i,l[v],r[v])cnt[s[i]&m]++;
        if(!keep[u]){
            rep(i,l[u],r[u])cnt[s[i]&m]--;
        }
    }
    return false;
}

void solve(){
    sci(n);
    rep(i,1,n){
        sci(a[i]);
        s[i]=s[i-1]^a[i];
    }

    fill(ls,ls+n+1,0);
    fill(rs,rs+n+1,0);
    fill(keep,keep+2*n+2,0);
    st.clear();ord.clear();

    rep(i,1,n){
        l[i]=i-1;r[i]=n;
        while(SZ(st)&&a[st.back()]<a[i]){
            int u=st.back();st.pop_back();
            ls[i]=u;
            l[i]=l[u];
            r[u]=i-1;
        }
        if(SZ(st))rs[st.back()]=i;
        st.pb(i);
    }

    int rt=st[0];
    rep(i,0,n){
        l[n+i+1]=r[n+i+1]=i;
    }

    rep(i,1,n){
        if(!ls[i])ls[i]=n+i;
        if(!rs[i])rs[i]=n+i+1;
        if(r[ls[i]]-l[ls[i]]<r[rs[i]]-l[rs[i]]){
            swap(ls[i],rs[i]);
        }
        keep[ls[i]]=1;
    }

    st.clear();st.pb(rt);
    while(SZ(st)){
        int u=st.back();st.pop_back();
        ord.pb(u);
        if(u<=n){
            st.pb(rs[u]);
            st.pb(ls[u]);
        }
    }
    reverse(ord.begin(),ord.end());

    int ans=0;
    per(bit,17,0){
        int m=ans|(1<<bit);
        if(m>a[rt])continue;
        bool ok=check(m);

        // check 可能提前返回，统一清除桶中残留的数据。
        rep(i,0,n)cnt[s[i]&m]=0;
        if(ok)ans=m;
    }
    pte(ans);
}

int main(){
    sci(t);
    while(t--)solve();
    return 0;
}
