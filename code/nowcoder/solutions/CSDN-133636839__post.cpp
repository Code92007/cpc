#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
//std::mt19937_64 gen(std::chrono::system_clock::now().time_since_epoch().count());
//ll get(ll l, ll r) { std::uniform_int_distribution<ll> dist(l, r); return dist(gen); }
const int N=150010,M=40010,INF=0x3f3f3f3f;
int n,m,cnt;
struct node{
    int v,p,op;
}e[N+M];
bool operator<(node a,node b){
    if(a.v!=b.v)return a.v<b.v;
    return a.op>b.op;
}
bitset<N>tmp,ans;
/*
i-j=k(0<=k<=n-m)
i+m-1-j=k(m-1<=k<=n-1)
*/
int main(){
    //freopen("edu.out","w",stdout);
    sci(n),sci(m);
    rep(i,0,n-1)sci(e[i].v),e[i].p=i,e[i].op=1;
    rep(i,n,n+m-1)sci(e[i].v),e[i].p=i-n,e[i].op=2;
    sort(e,e+n+m);
    rep(i,0,m-1)tmp.set(i);
    rep(i,0,n+m-1){
        int p=e[i].p;
        if(e[i].op==1){
            ans|=(tmp<<p);
        }
        else{
            tmp.reset(m-1-p);
        }
        // cout<<"i:"<<i<<" v:"<<e[i].v<<" p:"<<e[i].p<<endl;
        // cout<<"ans:"<<ans.to_string()<<endl;
        // cout<<"tmp:"<<tmp.to_string()<<endl;
        // cout<<"ans0:"<<ans[0]<<endl;
    }
    //cout<<"ans:"<<ans.to_string()<<endl;
    rep(i,m-1,n-1){
        cnt-=ans[i];
    }
    printf("%d\n",cnt+n-m+1);
	return 0;
}
