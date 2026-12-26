### 题目

![原文配图](https://pic1.zhimg.com/v2-34d1caa9fda64e52abbfbd661a2463d7_r.jpg?source=d16d100b)

### 思路来源

洛谷题解YLWang

[题解 CF11E 【Forward, march!】](https://www.luogu.com.cn/article/wzfjdlo1)

### 题解

先把相同字符中间插入一个x，然后将序列划分成若干段

然后开头结尾字母相同的，也需要单独插入x，这里贪心插入，保留一定能匹配的那个l/r

如果开头是l结尾是l，就往结尾插入x

如果开头是r结尾是r，就往开头插入x

处理完考虑后续怎么做，贪心不对，

考虑xlxxlrlrlr，不操作是6/10，操作成xxlxxxlrlr是7/12

然后想到，处理成若干段

其中第i段是与lrlrlrlr序列不匹配的长度，第i+1是匹配的长度，如此交替

因为最后是个分数，并且这个匹配长度可以看成是价值，全长可以看成是代价，

所以自然想到二分答案转成01分数规划问题

但是二分的check不会写，感觉贪心sort那些长的也不对，

匹配长度价值是固定的，但是代价=价值+加x的个数，加x的个数是不确定的

因为加一个x对后面的段有影响，换言之每一段都可以通过加x或者不加x从而决定要不要进匹配

然后就不会写了，就去看了题解

刷新了对01分数规划的认知

把传统01分数规划的（价值a，代价b）a-b×mid，转化成：

价值是匹配的字符个数和，代价是每选一个X代价减一个mid

之前完全没想过这两个东西，都是能剁碎成一份一份的

于是dp即可，因为最后全长一定是选偶数比选奇数优的，

证明可以考虑奇数必有一半被浪费了，并且偶数答案一定是>=50%的，

奇数答案再/=2就不优了，换言之偶数不劣，详细证明可以看洛谷

代码里dpi0表示长为i匹配到了L，dpi1表示匹配到了r

### 代码

```cpp
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
#include<cstring>
#include<cmath>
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

const db eps = 1e-9;
const int N = 1e6 + 5;

db f[N << 1][2];
int n, tot;
char s[N], w[N << 1];

bool check(db mid) {
    f[0][0] = -mid, f[0][1] = 0;
    rep(i, 1, tot) {
        f[i][0] = f[i - 1][1] + (w[i] == 'L') - mid;
        f[i][1] = f[i - 1][0] + (w[i] == 'R') - mid;
        f[i][0] = max(f[i][0], f[i][1] - mid);
        f[i][1] = max(f[i][1], f[i][0] - mid);
    }
    return f[tot][1] >= 0;
}

int main() {
    scanf("%s", s + 1);
    n = strlen(s + 1);
    if (s[1] == s[n] && s[1] == 'R') {// 如果RXXR，循环序列RXXRRXXR相邻，需要开头补X
        w[++tot] = 'X';
    }
    rep(i, 1, n) {
        if (s[i] == s[i - 1] && s[i] != 'X') {
            w[++tot] = 'X';
        }
        w[++tot] = s[i];
    }
    if (s[1] == s[n] && s[1] == 'L') {//同理LXXL，LXXLLXXL，需要结尾补X
        w[++tot] = 'X';
    }
    db l = 0, r = 100;
    while (fabs(l - r) > eps) {
        db mid = (l + r) / 2;
        if (check(mid / 100)) l = mid;
        else r = mid;
    }
    printf("%.6lf", (int)(r * 1e6) / (1e6)); // 这里没有spj，所以需要这么处理
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2053850998515429633)
