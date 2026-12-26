### 题目

![原文配图](https://picx.zhimg.com/v2-be08dc058219a2a3370f0cda573fda7b_r.jpg?source=d16d100b)

### 思路来源

官方题解+deepseek

### 题解

先贴官方题解

![原文配图](https://pic1.zhimg.com/v2-7434008bfa08f49bcf8b706cbc8abcb6_r.jpg?source=d16d100b)

手玩不难发现，至少需要满足：

1. 奇数项需要是非递减的，即a1<=a3<=a5<=...

2. 偶数项同理，即a2<=a4<=a6<=...

直接统计，会导致计数有重复，比如：

a：0，1，0

a：1，0，1

都会得到相同的s序列1，0

考虑怎么去重，钦定只统计a1=0或a[最后一个偶数项]=m的序列，

因为不满足这个条件的，可以被转化成满足这个条件的，从而起到唯一计数的作用，

![原文配图](https://pica.zhimg.com/v2-4f1971243ffbc37f2bf346a30c25c095_r.jpg?source=d16d100b)

注意，a[last]=m但a1>0的序列也是可能存在的，

比如m=3，a序列1，3，1得到s序列4，4，此时无论怎么调整都无法使a1=0得到相同序列S

### 代码1

容斥，

第一部分：a1>0，a[最后一个偶数项]随便选

第二部分：a[最后一个偶数项]=m，a1随便选

第三部分：a1=0，a[最后一个偶数项]=m

答案=第一部分+第二部分-第三部分

```cpp
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
const int mod=1e9+7;
const int N=2e7+10;
int n,m,Finv[N],fac[N],inv[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;x=1ll*x*x%mod,n>>=1)
	if(n&1)res=1ll*res*x%mod;
	return res;
}
void init(int n){ //n<N
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
	//Finv[n]=modpow(fac[n],mod-2,mod);
	//for(int i=n-1;i>=1;--i)Finv[i]=1ll*Finv[i+1]*(i+1)%mod;
}
int C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
int main(){
    init(N-5);
    scanf("%d%d",&n,&m);
    n++;
    int odd=n-n/2,even=n/2;
    //printf("odd:%d even:%d\n",odd,even);
    odd--;
    int ans1=1ll*C(m+odd,odd)*C(m+even,even)%mod;
    odd++;
    even--;
    int ans2=1ll*C(m+odd,odd)*C(m+even,even)%mod;
    even++;
    odd--;
    even--;
    int ans3=1ll*C(m+odd,odd)*C(m+even,even)%mod;
    int ans4=((ans1+ans2)%mod-ans3+mod)%mod;
    //printf("ans1:%d ans2:%d ans3:%d\n",ans1,ans2,ans3);
    printf("%lld\n",ans4);
	return 0;
}
```

### 代码2

同样容斥，用随便选-非法

第一部分：随便选

第二部分：a1>0且a[最后一个偶数项]<m，

也就是奇数项只能在[1,m]选，偶数项只能在[0,m-1]选，都是只能选m个值

答案=第一部分-第二部分

```cpp
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
const int mod=1e9+7;
const int N=2e7+10;
int n,m,Finv[N],fac[N],inv[N];
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;x=1ll*x*x%mod,n>>=1)
	if(n&1)res=1ll*res*x%mod;
	return res;
}
void init(int n){ //n<N
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
	//Finv[n]=modpow(fac[n],mod-2,mod);
	//for(int i=n-1;i>=1;--i)Finv[i]=1ll*Finv[i+1]*(i+1)%mod;
}
int C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
int main(){
    init(N-5);
    scanf("%d%d",&n,&m);
    int even=n-n/2,odd=n/2+1;
    int ans1=1ll*C(m+odd,odd)*C(m+even,even)%mod;
    int ans2=1ll*C(m+odd-1,odd)*C(m+even-1,even)%mod;
    printf("%lld\n",(ans1-ans2+mod)%mod);
	return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2009061376165949558)
