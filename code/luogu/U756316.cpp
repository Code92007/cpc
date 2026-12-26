//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
#include<queue>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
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
const int N=7,M=128;
int step[N],b[M],now;
bool ok;
void dfs(int x,int lim){
    if(x==7){
        ok=1;
        rep(i,0,6){
            rep(j,0,6){
                printf("%d ",step[i]>>j&1);
            }
            puts("");
        }
        return;
    }
    if(ok)return;
    if(now+7-x>lim)return;
    if(x==0){
        step[0]=1;
        now=1;
        dfs(1,lim);
        return;
    }
    rep(i,step[i],127){
        bool no=0;
        rep(j,0,x-1){
            rep(k,j+1,x-1){
                int w=step[j]|step[k]|i;
                if(b[w]<5)no=1;
            }
        }
        if(no)continue;
        if(now+b[i]>lim)continue;
        now+=b[i];
        step[x]=i;
        dfs(x+1,lim);
        now-=b[i];
    }
}
int main(){
    rep(i,1,M-1){
        b[i]=b[i>>1]+(i&1);
    }
    rep(i,1,49){
        dfs(0,i);
        if(ok){
            printf("min step: %d\n",i);
            break;
        }
    }
    return 0;
}