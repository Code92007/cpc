// #include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
// #include<map>
// #include<random>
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
const int N=2e5+10,M=4e5+10;
/*
col:当前几种颜色
now[i]:i当前占了几个值，从而确定i占了几个盒子，从而确定i总共有多少个值在盒子里，每次加/删一个值最多改变一个盒子
1 1 1 2 3
双指针维护连续的一段在盒子里的球 即第一个不在盒子里的球的位置 删球指针一定是不会向左挪的
*/
int n,m,k,cnt[N],c[M],col,sum,now[N];
void add(int w,int v){
    int x=(now[w]+k-1)/k;//w当前占了的盒子数
    col-=x;
    sum-=min(x*k,cnt[w]);//w当前在盒子里的数量
    now[w]+=v;
    x=(now[w]+k-1)/k;
    col+=x;
    sum+=min(x*k,cnt[w]);
}
int main(){
    sci(n),sci(m),sci(k);
    rep(i,1,n){
        sci(c[i]);
        c[n+i]=c[i];
        cnt[c[i]]++;
    }
    int r=0;
    rep(l,1,n){
        while(r+1<=l+n-1 && col<m){
            add(c[++r],1);
        }
        printf("%d\n",sum);
        add(c[l],-1);
    }
    return 0;
}
