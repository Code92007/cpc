#include <bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
#include<array>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
const int N=2e5+10,M=20;
int t,n,lg[N];
int gcd(int x,int y){return !y?x:gcd(y,x%y);}
void init(){
    rep(i,2,N-5)lg[i]=lg[i>>1]+1;
}
struct RMQ{
    int a[N],b[N][M];
    void init(int n){
        rep(i,1,n)b[i][0]=a[i];
        for(int j=1;j<M;++j){
            for(int i=1;i+(1<<j)-1<=n;++i){
                b[i][j]=gcd(b[i][j-1],b[i+(1<<(j-1))][j-1]);
            }
        }
    }
    int G(int l,int r){
        if(l>r)return 0;
        int k=lg[r-l+1];
        return gcd(b[l][k],b[r-(1<<k)+1][k]);
    }
}f,g;
int main(){
    init();
    sci(t);
    while(t--){
        sci(n);
        rep(i,1,n)sci(f.a[i]);
        rep(i,1,n)sci(g.a[i]);
        // if(n==1){
        //     printf("%lld 1\n",f.a[1]+g.a[1]);
        //     continue;
        // }
        f.init(n);g.init(n);
        ll ans=0,cnt=0;
        rep(i,1,n){
            vector<array<int,5>>all;
            all.pb({0,0,g.G(1,i),0,f.G(1,i)});
            if(i>1)all.pb({1,f.G(1,1),g.G(2,i),g.G(1,1),f.G(2,i)});
            while(true){
                array<int,5>las=all.back();
                int l=las[0]+1,r=i-1;
                if(l>r)break;
                while(l<=r){
                    int mid=(l+r)/2;
                    //printf("l:%d r:%d mid:%d\n",l,r,mid);
                    int g1=f.G(1,mid),g2=g.G(mid+1,i),g3=g.G(1,mid),g4=f.G(mid+1,i);
                    if(array<int,4>{g1,g2,g3,g4}==array<int,4>{las[1],las[2],las[3],las[4]})l=mid+1;
                    else r=mid-1;
                }
                if(l>=i)break;
                int g1=f.G(1,l),g2=g.G(l+1,i),g3=g.G(1,l),g4=f.G(l+1,i);
                all.pb({l,g1,g2,g3,g4});
            }
            all.pb({i,0,0,0,0});
            int sz=SZ(all);
            rep(j,0,sz-2){
                //printf("{%d %lld %lld}\n",all[j][0],all[j][1],all[j][2]);
                array<int,5>x=all[j];
                int g1=gcd(gcd(x[1],x[2]),f.G(i+1,n)),g2=gcd(gcd(x[3],x[4]),g.G(i+1,n));
                if(ans<g1+g2)ans=g1+g2,cnt=all[j+1][0]-all[j][0];
                else if(ans==g1+g2)cnt+=all[j+1][0]-all[j][0];
                //printf("i:%d pos:%d [%d,%d] g1:%d g2:%d\n",i,x[0],i,x[0],x[1],x[2]);
            }
        }
        printf("%lld %lld\n",ans,cnt);
    }
    return 0;
}
