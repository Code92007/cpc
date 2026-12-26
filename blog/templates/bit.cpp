#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;

struct BIT{
    int n;
    ll tr[N];
    void init(int m){
        n=m;
        memset(tr,0,sizeof(ll)*(n+1));
    }
    void add(int x,ll v){
        for(;x<=n;x+=x&-x){
            tr[x]+=v;
        }
    }
    ll sum(int x){
        ll res=0;
        for(;x;x-=x&-x){
            res+=tr[x];
        }
        return res;
    }
    // 单点权值非负，1 <= k <= sum(n)
    int kth(ll k){
        int x=0;
        for(int i=1<<(31-__builtin_clz(n));i;i>>=1){
            if(x+i<=n && tr[x+i]<k){
                x+=i;
                k-=tr[x];
            }
        }
        return x+1;
    }
}tr;
