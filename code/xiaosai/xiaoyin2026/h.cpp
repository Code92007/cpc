//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<map>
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
const int N=1e4+10;
int n,diff,cnt1,cnt2,add[N];
char s[N],t[N];
vector<P> r;
int main(){
    scanf("%d",&n);
    scanf("%s%s",s+1,t+1);
    for(int i=1;i<=n;++i){
        int w=(s[i]=='1'?1:-1);
        if(diff+w>1 || diff+w<-1){
            r.push_back(P(1,i-1));
            add[i-1]++;
            diff=-diff;
        }
        diff+=w;
    }
    for(int i=n;i>=1;--i){
        add[i]+=add[i-1];
        add[i]%=2;
        if(add[i])s[i]^='0'^'1';
    }
    for(int i=n;i>=1;--i){
        if(i>=2){
            int all=(cnt1+cnt2)%2;
            if(all)s[i]^='0'^'1';
        }
        else{
            if(cnt1%2)s[i]^='0'^'1';
        }
        if(i>=3){
            if(s[i]!=t[i]){
                if(i&1)r.push_back(P(1,i)),cnt1++;
                else r.push_back(P(2,i)),cnt2++;
            }
        }
        else{
            if(s[i]!=t[i]){
                r.push_back(P(i,i));
            }
        }
    }
    printf("%d\n",(int)r.size());
    for(auto &x:r){
        printf("%d %d\n",x.fi,x.se);
    }
    return 0;
}