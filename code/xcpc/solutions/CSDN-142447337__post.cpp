#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<map>
#include<bitset>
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
const int N=105,M=1e5+5,INF=0x3f3f3f3f,mod=998244353;
int p,v,l,r,lv,rv,c,pl[N],pr[N];
char s[5];
bool in(int l,int r){
    printf("check %d %d\n",l,r);
    fflush(stdout);
    scanf("%s",s);
    return s[0]=='Y';
}
void out(int l){
    printf("answer %d\n",l);
    fflush(stdout);
}
int main(){
    sci(p),sci(v);
    l=0,r=p;
    lv=0,rv=v;
    while(l<r){
        int mid=(l+r)/2;
        if(in(l,mid))r=mid;
        else l=mid+1;
        //printf("l:%d r:%d lv:%d rv:%d\n",l,r,lv,rv);
        pl[++c]=l;
        pr[c]=r;
        rep(i,1,c-1){
            lv=max(lv,(l-pr[i])/(c-i));
            rv=min(rv,(r-pl[i])/(c-i));
        }
        l+=lv;r+=rv;
    }
    out(l);
    return 0;
}
