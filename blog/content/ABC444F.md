### 题目

![原文配图](https://pic1.zhimg.com/v2-19f9be50a760df80dd661b1e8b5417d5_r.jpg?source=d16d100b)

### 思路来源

StarSilk代码、Yawn\_Sean代码、官方题解

### 题解

基础又不那么基础的中位数二分+贪心的题，idea很典，

但是在常规做法上做了一些变形，有一些细节的讨论，导致赛中ac率很低，很容易WA

首先二分答案mid，考虑让>=mid的个数超过(n+m+1)/2个，

赛中的想法是，从大到小操作，将相同的数用map合并，

这样用完m次操作次数的时候，得到的>=mid的数一定是最多的，

结果map被轻微卡常TLE了，于是考虑离散化

考虑将数不断除以2下取整和上取整的数预处理出来离散化，把map干掉，

每除以2的时候，一层要么一个数要么两个数，

比如15->(7,8)->(3,4)->(1,2)，感觉最坏是6e6左右的量级，但是开4e6也过了，说明有大量重复

改过来离散化之后还是wa了，后来发现没有考虑<mid的部分，

也就是，虽然>=mid的>=(n+m+1)/2个，但是如果<mid的个数超过(n+m-1)/2的话，还是无解

并且，为了想让<mid的总长尽可能的大，应该使>=mid的(n+m+1)/2个的总长尽可能的小，

而我从大到小能分裂就分裂，到总次数就不操作的方式不一定优，

比如1 15 15 15 15 25这种样例，25有可能直接被切碎成1 1 1 1这些段用来凑数，

最后>=mid的最小的(n+m+1)/2个很可能是没操作的15这些，

所以，考虑转化限制条件，从样例中得到启发，

> 10 1  
> 10 6 7 6 2 20 9 16 3 3

样例的第二个给的很好，如果mid=8的话，

其实10、20、9、16这些都切是能凑够6个的，10、10、10、9、8、8

但是，6、7、6、2、3、3已经有6个不超过8的了，切成11个数的时候，要求<mid的数最多应该只有5个

所以，不要考虑动态操作去限制m次操作次数是否超限，而是考虑操作次数限制了总根数，

大于等于mid的根数合法时，一定可以正好取到(n+m+1)/2根，

此时若总根数不合法，一定是小于mid的根数不合法，

所以考虑限制小于mid的根数，

让<mid的棍子根数小于等于(n+m-1)/2根，>=mid的棍子根数等于(n+m+1)/2根

这样，有两个约束：

【约束A】：<mid的棍子根数小于等于(n+m-1)/2根

【约束B】：尽可能最小化>=mid的最短的(n+m+1)/2根木棍的总长度s，如果>=mid的达不到(n+m+1)/2根自然是无解，此时剩下的长度是sum-s，拆给那些<mid的棍子，因为每根棍子长度至少为1，这要求sum-s>=(n+m-1)/2

将总共切m次的条件转化成【约束A】后，就可以能切就切了，将原有的长度分为4类：

(1）>=2\*mid的长度，能折半就折半，因为两半都>=mid

(2）=2\*mid-1的，可以折也可以不折，因为切前后不会让>=mid的个数增加，但是切之后会让<mid的个数增加、会让>=mid的最短长度变小，所以要放到最后讨论，要在满足【约束A】的前提条件下，让【约束B】尽可能小

(3）[mid,2\*mid-1)的，不折，统计进>=mid的根数里

(4) <mid的，不折，统计进<mid的根数里

具体实现可以看代码，

【约束A】：smallcnt<=smalllim

【约束B】：sum-s>=smalllim && need==0

总复杂度 $O(n(logmax(A_{i}))^2+nlognlogmax(A_{i}))$

### 代码

```cpp
//#include<bits/stdc++.h>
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
const int N=1e5+10,M=4e6+10;
int t,n,a[N],b[M],c,id[N];
P son[M];
ll m,now[M],sum;
map<int,bool>mp;
void dfs(int x){
    if(mp.count(x))return;
    mp[x]=true;
    b[c++]=x;
    if(x>=2){
        int w=x/2;
        dfs(w);
        if(w!=x-w)dfs(x-w);
    }
}
/*
1. 不要考虑去限制m次操作次数是否超限，而操作次数限制了总根数，大于等于mid的根数合法时，一定可以正好取到(n+m+1)/2根，
此时若总根数不合法，一定是小于mid的根数不合法，所以考虑限制小于mid的根数，让<mid的棍子根数小于等于(n+m-1)/2根，>=mid的棍子根数等于(n+m+1)/2
【约束A】：<mid的棍子根数小于等于(n+m-1)/2根
【约束B】：最小化>=mid的(n+m+1)/2的长度s，
【约束C】：剩下的长度是sum-s，sum-s>=(n+m-1)/2，每根最短长度是1
2.
(1）>=2*mid的长度，能折半就折半，因为两半都够长
(2）=2*mid-1的，可以折也可以不折，放到最后讨论，要在满足【约束A】的情况下，让【约束B】尽可能小
(3）[mid,2*mid-1)的，一定是不折，但统计答案
(4) <mid的，一定是不折，也不统计答案
*/
bool ok(int mid){
    rep(i,0,c-1)now[i]=0;
    ll smallcnt=0,bigsum=0,smalllim=(n+m-1)/2;
    rep(i,1,n){
        int p=id[i];
        if(b[p]<mid)smallcnt++;
        else now[p]++;
    }
    //printf("mid:%d smallcnt:%lld smalllim:%lld\n",mid,smallcnt,smalllim);
    if(smallcnt>smalllim)return 0;
    ll all=0;
    per(i,c-1,0){
        //if(b[i]<2*mid-1)break;
        int ls=son[i].fi,rs=son[i].se;
        if(~ls && b[ls]>=mid){//>=2*mid
            now[ls]+=now[i];
            now[rs]+=now[i];
            now[i]=0;
        }
        else if(~rs && b[rs]>=mid){//=2*mid-1
            ll v=min(smalllim-smallcnt,now[i]);
            now[ls]+=v;
            now[rs]+=v;
            now[i]-=v;
        }
        else{//<2*mid-1
            break;
        }
    }
    //统计最短的(n+m+1)/2根的长度
    ll s=0,need=(n+m+1)/2;
    rep(i,0,c-1){
        if(b[i]>=mid){
            ll v=min(need,now[i]);
            s+=1ll*v*b[i];
            need-=v;
        }
    }
    //printf("mid:%d s:%lld sum:%lld\n",mid,s,sum);
    return sum-s>=smalllim && need==0;
}
int main(){
    sci(t);
    while(t--){
        sci(n);
        scanf("%lld",&m);
        mp.clear();
        c=0;
        sum=0;
        rep(i,1,n){
            sci(a[i]);
            sum+=a[i];
            dfs(a[i]);
        }
        sort(b,b+c);
        c=unique(b,b+c)-b;
        rep(i,0,c-1){
            if(b[i]==1){
                son[i]=P(-1,-1);
            }
            else{
                int sm=b[i]/2,bg=b[i]-sm;
                int ls=lower_bound(b,b+c,sm)-b;
                int rs=lower_bound(b,b+c,bg)-b;
                son[i]=P(ls,rs);
            }
        }
        rep(i,1,n){
            id[i]=lower_bound(b,b+c,a[i])-b;
        }
        int l=1,r=1e9,ans=0;
        while(l<=r){
            int mid=(l+r)/2;
            if(ok(mid))ans=mid,l=mid+1;//不满足的棍子每根长度切为1
            else r=mid-1;
        }
        printf("%d\n",ans);
    }
    return 0;
}
//30 15 15 7 7 8 8 3 3 4 4 4 4 4 4
//
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2004019793183913890)
