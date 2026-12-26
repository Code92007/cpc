## 题目

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/84c8fdb7ee3fadec9363003763318f5c.png)

给一个不超过1的实数r，r最多18位小数，

和一个分母n(n<=1e10)，求分母不超过n的与该有理实数的最优逼近，即二者绝对值之差最小

有理实数显然可以转成分数

## 思路来源

官方题解

farey序列论文 [一类分数问题的研究.pdf](https://max.book118.com/html/2019/1216/7162102150002110.shtm "一类分数问题的研究.pdf")

## 题解

1. 采用python的limit\_denominator的函数，注意加上一个eps

2. 采用Yang Zhe《一类分数问题的研究》一论文中提供的方式

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/41b092eb68acae3f23801f8e020b4490.png)

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/1a208c743eac713608b057c0e13b8b81.png)

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/47fdae27e41b577064044ecb3cb2782f.png)

3. 在stern-brocot树上二分套二分，或考虑参考官方题解

## 代码

~~人生苦短，我选python~~

```python
from fractions import Fraction
a=input().split(".")[1]
n=int(input())
r=(Fraction(int(a),10**len(a))-Fraction(1,10**100)).limit_denominator(n)
print(r.numerator,r.denominator)
```

```python
from fractions import *
from decimal import *
x=Fraction(Decimal(input())-Decimal(1e-25)).limit_denominator(int(input()))
print(x.numerator,x.denominator)
```

---

作者 小衣同学 · [CSDN 原文](https://blog.csdn.net/Code92007/article/details/135053808)
