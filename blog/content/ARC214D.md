### 题目

![原文配图](https://pica.zhimg.com/v2-1ca370dbb5be2bd79b804ae155510c4b_r.jpg?source=d16d100b)

### 思路来源

洛谷题解

### 题解

不妨路径是从右下角往左上角走的，

当前在(i+1,j+1)，钦定往左走的字典序大于往上走的字典序

那么，考虑康托展开，

记(0,0)到(i,j)的方案数为w，

要使走(i+1,j)->(i,j)的方案数比走(i,j+1)->(i,j)的路径和大w

就输出以下图了

![原文配图](https://pic1.zhimg.com/v2-31fe0e128af687bacec3d03eefc3e625_r.jpg?source=d16d100b)

### 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=25;
int n,a[N][N],c[N][N];
int main(){
    scanf("%d",&n);
    c[0][0]=1;
    for(int i=1;i<N;++i){
        c[i][0]=c[i][i]=1;
        for(int j=1;j<=i;++j){
            c[i][j]=c[i-1][j]+c[i-1][j-1];
        }
    }
    for(int i=1;i<n;++i){
        for(int j=1;j<n;++j){
            a[i+1][j]=a[i][j+1]+c[i-1+j-1][j-1];
        }
    }
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            printf("%d%c",a[i][j]," \n"[j==n]);
        }
    }
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2102151925789626915)
