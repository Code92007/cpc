### 题目

![原文配图](https://picx.zhimg.com/v2-a7601ed1cdfe063a4f29921ee7ff7307_r.jpg?source=d16d100b)

给定n,m（n,m<=1e12)，

求最少个斐波那契数列里的元素，使得异或和是n，和是m，无解输出-1

注意，数列里的元素可以被多次重复选取

### 思路来源

官方题解

### 题解

![原文配图](https://pic1.zhimg.com/v2-4dd4ea5c0ba41a8ec140feb4005c04eb_r.jpg?source=d16d100b)

![原文配图](https://picx.zhimg.com/v2-872d0b68e6612614968e6f940d81289b_r.jpg?source=d16d100b)

注意，不要真的像插入线性基那样做异或消去， 因为会影响到个数的计算

这里因为斐波那契每一位都会有一个线性基上的元素，所以直接插入就是对的

### 代码

```cpp
#include<bits/stdc++.h>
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
typedef array<int,3> A;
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
const int N=65,K=60,B=39,mod=1e9+7;
const ll INF=1e12;
ll n,m,f[N];
int used[N],cnt=mod;
vector<int>no;
void dfs(int i,ll xo,int c,ll sum){
    if(i==SZ(no)){
        ll v=xo^n;
        per(j,B,0){
            if(v>>j&1){
                if(!used[j])return;
                v^=f[used[j]];
                sum+=f[used[j]];
                c++;
            }
        }
        if(v || sum>m)return;
        ll del=m-sum;
        if(del%2)return;
        del/=2;
        //printf("i:%d no:%lld c:%d sum:%lld\n",i,xo,c,sum);
        //printf("v:%lld del:%lld\n",v,del);
        per(i,K,1){
            if(del>=f[i]){
                del-=f[i];
                c+=2;
            }
        }
        cnt=min(cnt,c);
        return;
    }
    dfs(i+1,xo,c,sum);
    ll v=f[no[i]];
    dfs(i+1,xo^v,c+1,sum+v);
}
void sol(){
    if(n>m){
        puts("-1");
        return;
    }
    f[1]=1;
    rep(i,2,K){
        f[i]=f[i-1]+f[i-2];
    }
    rep(i,1,K){
        if(f[i]>INF)continue;
        int b=0;
        per(j,B,0){
            if(f[i]>>j&1){
                b=j;
                break;
            }
        }
        if(!used[b]){
            used[b]=i;
            //printf("i:%d b:%d fusedb:%lld\n",i,b,f[i]);
        }
        else{
            no.pb(i);
        }
    }
    // rep(i,0,B){
    //     printf("i:%d used:%d v:%lld\n",i,used[i],f[used[i]]);
    // }
    // pte(SZ(no));
    // for(auto &v:no){
    //     printf("%d ",v);
    // }
    // puts("");
    dfs(0,0,0,0);
    //printf("cnt:%d\n",cnt);
    if(cnt>=mod)puts("-1");
    else pte(cnt);
}
int main(){
    scanf("%lld%lld",&n,&m);
    sol();
    return 0;
}
/*
1 1 2 3 5 8 13 21 34 55 89
*/
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2046814087628248704)
