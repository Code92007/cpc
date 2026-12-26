### 题目

![原文配图](https://picx.zhimg.com/v2-dfb05b752dc338d9bb86907668df94ab_r.jpg?source=d16d100b)

### 思路来源

乱搞ac

### 题解

不妨称第一段为X，第二段为Y，第三段为Z，则至多七种情况，

（1）XYZ，用一次XY，后面全用Z

（2）X、XYZ，即用一次XYZ，剩下的全用X填满

（3）XY、XYZ，即用一次XYZ，剩下的全用XY填满

（4）X、XY，用一次XY，剩下的用X填满

这里可能有三种情况，

第一种是X达到d/X的上限，此时如果Y够用的话，检查答案；

第二种是达到d/(X+Y)的上限，此时可能还是少一点点，如果还少，就再多用一个X补足，

多一个X就可能会导致总数多一些，此时再退掉一些Y，

实际写代码不用退，X的个数只能是{d/(X+Y),d/(X+Y)+1}，分别更新答案

（5）X，全用X，向上取整

### 代码

```python
t = int(input())
while t > 0:
    t -= 1
    a, b, c, x, y, d = map(int, input().split())
    ans = (d+x-1)//x * a
    if d >= x+y:
        ans = min(ans, a+b*y+(d-x-y)*c)
        d2 = (d-(x+y))//x
        d3 = d-d2*x
        ans = min(ans, d2*a+a+b*y+(d3-x-y)*c)
        d4 = (d-(x+y))//(x+y)
        d5 = d-d4*(x+y)
        ans = min(ans, d4 * (a+b*y) + a + b * y + (d5 - x - y) * c)
    if d >= x:
        k = d//x
        if d <= k*(x+y):
            d6 = d-k*x
            ans = min(ans, k*a+d6*b)
        k2 = (d+x+y-1)//(x+y)
        if d >= k2*x and d <= k2*(x+y):
            d7 = d-k2*x
            ans = min(ans, k2*a+d7*b)
        k2 -= 1
        if d >= k2*x and d <= k2*(x+y):
            d7 = d-k2*x
            ans = min(ans, k2*a+d7*b)
    print(ans)
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/7414847581)
