#include<bits/stdc++.h>
// #include<iostream>
// #include<vector>
// #include<queue>
// #include<map>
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
const int N=1e5+10,M=256,INF=0x3f3f3f3f;
int t,a,b,c,d,m,dp[M][M*M];
int f(int x,int y,int z){
    return x*4+2*y+z;
}
int g(int x,int y){
    return x*256+y;
}
int sol(){
    map<int,array<int,2>>p;
    rep(i,0,30){
        int u=a>>i&1,v=b>>i&1,w=m>>i&1,x=c>>i&1,y=d>>i&1,z=f(u,v,w);
        if(p.count(z)){
            if(p[z][0]!=x || p[z][1]!=y)return -1;
        }
        else{
            p[z]={x,y};
        }
    }
    int h=0,na=0,nb=0,nc=0,nd=0,nm=0;
    rep(i,0,7){
        if(p.count(i)){
            int u=i>>2&1,v=i>>1&1,w=i&1;
            h|=1<<i;
            nc=nc<<1|p[i][0],nd=nd<<1|p[i][1];
            //printf("i:%d u:%d v:%d w:%d x:%d y:%d\n",i,u,v,w,p[i][0],p[i][1]);
            na=na<<1|u,nb=nb<<1|v,nm=nm<<1|w;
        }
    }
    int s=g(na,nb),e=g(nc,nd);
    if(dp[h][s]==0){
        return dp[h][e];
    }
    //printf("h:%d na:%d nb:%d nc:%d nd:%d\n",h,na,nb,nc,nd);
    dp[h][s]=0;
    queue<int>q;
    q.push(s);
    while(!q.empty()){
        int z=q.front();q.pop();
        int x=z/M,y=z%M;
        //if(x==nc && y==nd)return dp[z];
        vector<array<int,2>> nex={{x&y,y},{x|y,y},{x,x^y},{x,y^nm}};
        for(auto &w:nex){
            int nz=g(w[0],w[1]);
            if(dp[h][nz]<0){
                dp[h][nz]=dp[h][z]+1;
                q.push(nz);
            }
        }
    }
    return dp[h][e];
}
int main(){
    // freopen("qiwang.in","r",stdin);
    // freopen("qiwang.out","w",stdout);
    memset(dp,-1,sizeof dp);
    sci(t);
    while(t--){
        sci(a),sci(b),sci(c),sci(d),sci(m);
        printf("%d\n",sol());
    }
	return 0;
}
