//#include <bits/stdc++.h>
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
//#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
namespace fastIO
{
    static char buf[100000],*h=buf,*d=buf;//缓存开大可减少读入时间，看题目给的空间
    #define gc h==d&&(d=(h=buf)+fread(buf,1,100000,stdin),h==d)?EOF:*h++//不能用fread则换成getchar
    template<typename T>
    inline void sci(T&x)
    {
        int f = 1;x = 0;
        register char c(gc);
        while(c>'9'||c<'0'){
            if(c == '-') f = -1;
            c=gc;
        }
        while(c<='9'&&c>='0')x=(x<<1)+(x<<3)+(c^48),c=gc;
        x *= f;
    }
    template<typename T>
    void output(T x)
    {
        if(x<0){putchar('-');x=~(x-1);}
        static int s[20],top=0;
        while(x){s[++top]=x%10;x/=10;}
        if(!top)s[++top]=0;
        while(top)putchar(s[top--]+'0');
    }
}
using namespace fastIO;
const int N=1505;
int t,l,n,m,a[N],b[N][N],sg[N],nsg[N],mn[N*N];
vector<P>win[N*N];
void sol(){
    sci(l);sci(n);sci(m);
    rep(i,1,l){
        sci(a[i]);
    }
    rep(i,1,n){
        rep(j,1,m){
            sci(b[i][j]);
        }
    }
    rep(i,1,n*m)win[i].clear(),mn[i]=0;
    per(i,n,1){
        per(j,m,1){
            int v=b[i][j];
            if(j>mn[v]){
                win[v].pb(P(i,j));
                mn[v]=j;
            }
        }
    }
    memset(sg,0,sizeof sg);
    memset(nsg,0,sizeof nsg);
    per(i,l,1){
        vector<P>&now=win[a[i]],&nex=win[a[i+1]];
        int p=SZ(now),q=(i==l?0:SZ(nex)),l=0,r=-1;
        rep(j,0,p-1){
            P v=now[j];
            while(r+1<q && nex[r+1].fi>v.fi)r++;//[0,r] >v.fi
            while(l<q && nex[l].se<=v.se)l++;//[l,q) >v.se
            nsg[j+1]=(sg[r+1]-sg[l]<=0);//[l,r]
        }
        sg[0]=nsg[0],nsg[0]=0;
        rep(j,1,p)sg[j]=sg[j-1]+nsg[j],nsg[j]=0;
        if(i==1){
            printf("%c\n","NT"[sg[p]>0]);
            return;
        }
    }
}
int main(){
    sci(t);
    while(t--){
        sol();
    }
    return 0;
}
