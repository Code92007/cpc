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
const int N=1e3+10;
int n,a[N],st,m,b[N][N];
vector<int>p[N];
/*
10110
11011
11101
11111
2个3
x个y可以构造y+1步完成 前x步第i步第i个不选其余全选 1步是所有1全选 所以y-x步是重复的
前x步是不重复的
x≤y的时候一定是可以的
x＞y的时候你给拆成若干个长为x=y的块让每个x≤y然后独立做
maxy=n sumx=n maxy-sumx=0
*/
/*
sz=1或v=1，都只能占一个格，要特殊处理
*/
void sol(vector<int>&tmp,int v){
    int sz=SZ(tmp);
    if(sz==1 || v==1){
        rep(x,0,v-1){
            for(auto &w:tmp){
                b[(st+x)%m][w]=1;
            }
        }
        st++;
    }
    else{
        rep(x,0,v){
            for(auto &w:tmp){
                b[(st+x)%m][w]=1;
            }
            if(x<SZ(tmp)){
                b[(st+x)%m][tmp[x]]=0;
            }
        }
        st+=SZ(tmp)+1;
    }
}
int main(){
    sci(n);
    rep(i,0,n-1){
        sci(a[i]);
        p[a[i]].pb(i);
    }
    per(i,n,1){
        int sz=p[i].size();
        if(sz==0)continue;
        if(sz==1)m=i;
        else m=i+1;
        break;
    }
    per(v,n,1){
        int sz=p[v].size();
        if(sz==0)continue;
        if(sz==1){
            sol(p[v],v);
        }
        else{
            int blk=min(v,sz);//v=1或sz=1的时候，要参考sz=1的处理方式
            for(int j=0;j<sz;j+=blk){
                int r=min(j+blk-1,sz-1);
                vector<int>tmp;
                rep(x,j,r){
                    tmp.pb(p[v][x]);
                }
                sol(tmp,v);
                //printf("st:%d sz:%d tmpsz:%d blk:%d v:%d r:%d\n",st,sz,SZ(tmp),blk,v,r);
            }
        }
    }
    printf("%d\n",m);
    rep(i,0,m-1){
        rep(j,0,n-1){
            printf("%d",b[i][j]);
        }
        puts("");
    }
    return 0;
}
