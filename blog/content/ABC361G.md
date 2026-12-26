## 题目

![原文插图](https://i-blog.csdnimg.cn/direct/62650db4e3bf420d82c96031189c7c42.png)

## 思路来源

tourist代码

## 题解

![原文插图](https://i-blog.csdnimg.cn/direct/5cc58aaac004404f8f29fd40cbcadc26.png)

给每行的一段创建一条线段

相邻行线段相交的话就合并一下

记最底下一行的线段点号是1（y=-1所在的行的线段，与（-1，-1）联通）

最后答案就是和点号1不在同一个并查集内的线段长度之和

合在一起的都是在多边形外的，

只有没合到的部分才是在多边形内的

## 代码

```cpp
//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<queue>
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
const int N=2e5+10,M=6e5+10;
int n,par[M],x,y,c;
vector<int>e[N];
array<int,3>now[M];
ll ans;
int find(int x){return par[x]==x?x:par[x]=find(par[x]);}
void unite(int x,int y){x=find(x);y=find(y);par[y]=x;}
int main(){
    sci(n);
    rep(i,1,n){
        sci(x);sci(y);
        y++;
        e[y].pb(x);
    }
    rep(y,0,N-1){
        e[y].pb(-N);
        e[y].pb(N);
        sort(e[y].begin(),e[y].end());
        int sz=SZ(e[y]);
        rep(i,0,sz-2){
            int l=e[y][i],r=e[y][i+1];
            if(r-l>1){
                now[++c]={y,l+1,r-1};
                par[c]=c;
            }
        }
    }
    int j=1;
    rep(i,1,c){
        while(j<=c && (now[j][0]<now[i][0]+1) || (now[j][0]==now[i][0]+1 && now[j][2]<now[i][1])){
            j++;
        }
        while(j<=c && now[j][0]==now[i][0]+1 && now[j][1]<=now[i][2]){
            unite(i,j);
            j++;
        }
        j--;//同时和i、i+1相交的区间最多只有一个
    }
    rep(i,2,c){
        if(find(i)!=find(1)){
            ans+=now[i][2]-now[i][1]+1;
        }
    }
    ptlle(ans);
    return 0;
}
```

---

作者 小衣同学 · [CSDN 原文](https://blog.csdn.net/Code92007/article/details/140238874)
