### 题目

链接：[A-数字方阵\_牛客小白月赛2](https://ac.nowcoder.com/acm/contest/86/A)  
来源：牛客网

$Etereo 总是对数字的神秘感感到好奇。这次，他在纸上写下了 {K}^2 个从 1 到 {K}^2 的数字，并把这些数字排成了 {K} \times{K} 的方阵。他惊奇地发现，这个方阵中每行、每列和两条主对角线上的数字之和都不一样。他想要更多的方阵，但他再写不出来了。于是他㕛跑来找你，请你给他一个边长为 K\times K 的满足上述性质的方阵。$

### 思路来源

乱搞ac

### 题解

随机至成立即可……

对这个idea比较难绷，所以记录一下

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10,M=N*N;
int n,m,a[N][N],b[M];
bool check(){
    random_shuffle(b+1,b+m+1);
    int c=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            a[i][j]=b[++c];
        }
    }
    unordered_map<int,bool>mp;
    auto add=[&](int x){
        if(mp.count(x))return false;
        mp[x]=true;
        return true;
    };
    int s3=0,s4=0;
    for(int i=1;i<=n;++i){
        int s=0,s2=0;
        s3+=a[i][i],s4+=a[i][n+1-i];
        for(int j=1;j<=n;++j){
            s+=a[i][j],s2+=a[j][i];
        }
        if(!add(s))return 0;
        if(!add(s2))return 0;
    }
    if(!add(s3))return 0;
    if(!add(s4))return 0;
    return 1;
}
int main(){
    scanf("%d",&n);
    m=n*n;
    for(int i=1;i<=m;++i){
        b[i]=i;
    }
    while(!check());
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            printf("%d%c",a[i][j]," \n"[j==n]);
        }
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2088427970981521387)
