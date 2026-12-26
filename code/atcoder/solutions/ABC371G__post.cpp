#include <bits/stdc++.h>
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
const int N=2e5+10;
vector<int>fac[N];
int n,p[N],a[N],ans[N],rem[N];
bool vis[N];
int gcd(int x,int y){return !y?x:gcd(y,x%y);}
void sol(){
    memset(rem,-1,sizeof rem);
    for(int i=1;i<N;i++){
        for(int j=i;j<N;j+=i){
            fac[j].pb(i);
        }
    }
    sci(n);
    rep(i,1,n)sci(p[i]);
    rep(i,1,n)sci(a[i]);
    rep(i,1,n){
        if(p[i]==i){ans[i]=a[i];continue;}
        if(vis[i])continue;
        int mn=n+1,nc,c=0;
        vector<int>tmp;
        for(int j=i;!vis[j];j=p[j],c++){
            tmp.pb(j);
            vis[j]=1;
        }
        //printf("mn:%d nc:%d\n",mn,nc);
        int sz=SZ(tmp);//x%sz=nc
        rep(j,0,sz-1){
            bool ok=1;
            for(auto &d:fac[sz]){
                if(rem[d]==-1)continue;
                if((j%d)!=rem[d]){
                    ok=0;
                    break;
                }
            }
            if(!ok)continue;
            if(mn>a[tmp[j]])mn=a[tmp[j]],nc=j;
        }
        rep(j,0,sz-1){
            ans[tmp[j]]=a[tmp[(j+nc)%sz]];
        }
        for(auto &d:fac[sz]){
            rem[d]=nc%d;
        }
    }
    rep(i,1,n){
        printf("%d%c",ans[i]," \n"[i==n]);
    }
}
int main(){
    sol();
    return 0;
}
/*
1->3
2->1
3->5
5->2
4 3 1 6
1 4 2 5
ai=api
1 2 3 4
1 2 3 4 5 6
gcd(4,6)=2
*/
