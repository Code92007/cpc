## 题目

给定n(n<=2e5)，求长为n的排列L(p)-R(p)=k的方案数，其中|k|<=n-1，答案取模998244353

L(p)定义为，将排列每个数定义为楼房高度，从序列左侧往右侧看能看到的楼房数量，

即贪心地选择下一次出现的比当前大的数，可选择的次数

R(p)定义为从序列右侧往左侧看时的楼房数量

## 思路来源

官方题解

## 题解

自己赛时想了个做法，就是枚举最大值在哪，然后分治左右，

比如f[i][j]表示长为i的序列里L(p)=j的方案数，g[i][j]表示R(p)=j的，然后合并，

但是这样最暴力是O(n^3)的，优化一下可能能优化到O(n^2)，就不能再进一步优化了

![原文配图](https://pic1.zhimg.com/v2-9ea39314dcf21b2eb32125ce10cfad9f_r.jpg?source=d16d100b)

于是看了题解，发现是ntt优化dp，抄完分治ntt板子写了三行就过了，难绷

这个题小日子的官方题解写的还是挺清楚的，

也可以拓展到相邻项ntt优化dp的所有情形

具有比较强的edu意义

![原文配图](https://picx.zhimg.com/v2-e7586e43a4e5e7d2c08b08c114c9b026_r.jpg?source=d16d100b)

https://atcoder.jp/contests/abc385/editorial/11663

翻译一下他这个题解，

首先 $dp[i][k]$ 表示只考虑 $(n-i,n-i+1,...,n-1,n)$ 这些项时， $L(p)-R(p)=k$ 时的方案数，

考虑把 $n-i-1$ 插进当前的序列里，

（1）如果插到开头位置， $L(p)$ 加1， $L(p)-R(p)$ 整体加1

（2）插到结尾位置， $R(p)$ 加1， $L(p)-R(p)$ 整体减1，

（3）插到其他位置，这步观察比较关键，

因为左侧右侧都有比它大的值挡住它，所以插到剩下i个位置里都是 $L(p)-R(p)$ 不变

所以，有暴力转移：

$dp[i+1][k]=dp[i][k-1]+dp[i][k+1]+i*dp[i][k]$

然后是经典ntt优化dp部分，

令 $f_{i}(x)$ 为多项式，满足 $[x^k]f_{i}(x)=dp[i][k]$ ，

根据刚才的转移式，有 $f_{i+1}(x)=(x^{-1}+i+x)f_i(x)$

已知 $f_{0}(x)=1$ ，即 $dp[0][0]=1,dp[0][i]=0(i>0)$

现在需要求 $f_{n-1}(x)$ 的 $x^k$ 的系数，记作 $[x^k]f_{n-1}(x)$ ，实际是 $n-1$ 个多项式相乘，

$[x^k]f_{n-1}(x)\\=[x^k]\prod_{i=0}^{n-2}(x^{-1}+i+x)f_{0}(x) \\=[x^k]\prod_{i=0}^{n-2}(x^{-1}+i+x) \\=[x^{k+n-1}](1+i*x+x^2)$

现在要求第 $k$ 项系数，给原有的多项式每一项多分配一项 $x$ ，

整体多分配了 $(n-1)$ 个x，新多项式的系数就是第 $k+n-1$ 项的了

然后套分治ntt板子合并[0,n-2]的多项式输出第k+n-1项系数即可，

注意特判n=1

## 代码

```cpp
#include<iostream>
#include<cstdio>
#include<vector>
#include<cmath>
#include<algorithm>
#include<random>
using namespace std;
#define ll long long
#define ull unsigned ll
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef double db;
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
const int N = 6e5+10, P = 998244353, mod=P;
const int Primitive_root = 3;//先用Get_root求出来原根然后当const用
struct Z{
    int x;
    Z(const int _x=0):x(_x){}
    Z operator +(const Z &r)const{ return x+r.x<P?x+r.x:x+r.x-P;}
    Z operator -(const Z &r)const{ return x<r.x?x-r.x+P:x-r.x;}
    Z operator -()const{ return x?P-x:0;}
    Z operator *(const Z &r)const{ return static_cast<ull>(x)*r.x%P;}
    Z operator +=(const Z &r){ return x=x+r.x<P?x+r.x:x+r.x-P, *this;}
    Z operator -=(const Z &r){ return x=x<r.x?x-r.x+P:x-r.x, *this;}
    Z operator *=(const Z &r){ return x=static_cast<ull>(x)*r.x%P, *this;}
    friend Z Pow(Z, int);
    pair<Z,Z> Mul(pair<Z,Z> x, pair<Z,Z> y, Z f)const{
        return make_pair(
            x.first*y.first+x.second*y.second*f,
            x.second*y.first+x.first*y.second
        );
    }
    Z Quadratic_residue()const{
        if(x<=1) return x;
        if(Pow((Z)x, (P-1)/2).x!=1) return -1;
        Z y, f;
        mt19937 rng(20030226);
        do y=rng()%(x-1)+1; while(Pow(f=y*y-x, (P-1)/2).x==1);
        pair<Z,Z> ans=make_pair(1, 0), t=make_pair(y, 1);
        for(int i=(P+1)/2; i; i>>=1, t=Mul(t, t, f)) if(i&1) ans=Mul(ans, t, f);
        return min(ans.first.x, P-ans.first.x);
    }
};
Z Pow(Z x, int y=P-2){
    Z ans=1;
    for(; y; y>>=1, x=x*x) if(y&1) ans=ans*x;
    return ans;
}
namespace Poly{
    Z w[N<<1];
    Z Inv[N];
    vector<Z> ans;
    vector<vector<Z> > p;
    ull F[N];
    int Get_root(){
		static int pr[N],cnt;
		int n=P-1,sz=(int)(sqrt(n)),root=-1;
		for(int i=2;i<=sz;++i){if(n%i==0)pr[cnt++]=i;while(n%i==0)n/=i;}
		if(n>1)pr[cnt++]=n;
		for(int i=1;i<P;++i){
			if(Pow((Z)i,P-1).x==1){
				bool fl=true;
				for(int j=0;j<cnt;++j){
					if(Pow(i,(P-1)/pr[j]).x==1){
						fl=false;break;
					}
				}
				if(fl){root=i;break;}
			}
		}
		return root;
	}
    void Init(){
    	//printf("root:%d\n",Primitive_root=Get_root()); 先求出来原根然后当const用
        for(int i=1; i<N; i<<=1){
            w[i]=1;
            Z t=Pow((Z)Primitive_root, (P-1)/i/2);
            for(int j=1; j<i; ++j) w[i+j]=w[i+j-1]*t;
        }
        Inv[1]=1;
        for(int i=2; i<N; ++i) Inv[i]=Inv[P%i]*(P-P/i);
    }
    int Get(int x){ int n=1; while(n<=x) n<<=1; return n;}
    int Mod(int x){ return x<P?x:x-P;}
    void DFT(vector<Z> &f, int n){
        if((int)f.size()!=n) f.resize(n);
        for(int i=0, j=0; i<n; ++i){
            F[i]=f[j].x;
            for(int k=n>>1; (j^=k)<k; k>>=1);
        }
        if(n<=4){
            for(int i=1; i<n; i<<=1) for(int j=0; j<n; j+=i<<1){
                Z *W=w+i;
                ull *F0=F+j, *F1=F+j+i;
                for(int k=j; k<j+i; ++k, ++W, ++F0, ++F1){
                    ull t=(*F1)*(W->x)%P;
                    (*F1)=*F0+P-t, (*F0)+=t;
                }
            }
        }
        else{
            for(int j=0; j<n; j+=2){
                int t=F[j+1];
                F[j+1]=Mod(F[j]+P-t), F[j]=Mod(F[j]+t);
            }
            for(int j=0; j<n; j+=4){
                int t0=F[j+2], t1=F[j+3]*w[3].x%P;
                F[j+2]=F[j]+P-t0, F[j]+=t0;
                F[j+3]=F[j+1]+P-t1, F[j+1]+=t1;
            }
            for(int i=4; i<n; i<<=1) for(int j=0; j<n; j+=i<<1){
                Z *W=w+i;
                ull *F0=F+j, *F1=F+j+i;
                for(int k=j; k<j+i; k+=4, W+=4, F0+=4, F1+=4){
                    int t0=(W->x)**F1%P;
                    int t1=(W+1)->x**(F1+1)%P;
                    int t2=(W+2)->x**(F1+2)%P;
                    int t3=(W+3)->x**(F1+3)%P;
                    *F1=*F0+P-t0, *F0+=t0;
                    *(F1+1)=*(F0+1)+P-t1, *(F0+1)+=t1;
                    *(F1+2)=*(F0+2)+P-t2, *(F0+2)+=t2;
                    *(F1+3)=*(F0+3)+P-t3, *(F0+3)+=t3;
                }
            }
        }
        for(int i=0; i<n; ++i) f[i]=F[i]%P;
    }
    void IDFT(vector<Z> &f, int n){
        f.resize(n), reverse(f.begin()+1, f.end()), DFT(f, n);
        Z I=1;
        for(int i=1; i<n; i<<=1) I*=(P+1)/2;
        for(int i=0; i<n; ++i) f[i]*=I;
    }
    vector<Z> operator +(const vector<Z> &f, const vector<Z> &g){
        vector<Z> ans=f;
        ans.resize(max(f.size(), g.size()));
        for(int i=0; i<(int)g.size(); ++i) ans[i]+=g[i];
        return ans;
    }
    vector<Z> operator *(const vector<Z> &f, const vector<Z> &g){
        static vector<Z> F, G;
        F=f, G=g;
        int p=Get(f.size()+g.size()-2);
        DFT(F, p), DFT(G, p);
        for(int i=0; i<p; ++i) F[i]*=G[i];
        IDFT(F, p);
        return F.resize(f.size()+g.size()-1), F;
    }
    vector<Z> operator *(const vector<Z> &f, Z g){
        vector<Z> ans=f;
        for(Z &i:ans) i*=g;
        return ans;
    }
}
using namespace Poly;
int n,k,a[N],c,f[N],res,s1,s2,sum;
Z fac[N],ifac[N];
vector<Z>dp;
vector<Z>work(int l, int r){
    if(l==r){
        vector<Z>tmp;
        tmp.push_back(Z(1));
        tmp.push_back(Z(l));
        tmp.push_back(Z(1));
		return tmp;
    }
	int mid=(l+r)>>1;
    return work(l,mid)*work(mid+1,r);
}
void init(int n){
	fac[0]=1;
    for(int i=1;i<=n;++i){
		fac[i]=fac[i-1]*i;
    }
	ifac[n]=Pow(fac[n]);
    for(int i=n;i;--i){
    	ifac[i-1]=ifac[i]*i;
    }
}
void add(int &x,int y){x=(x+y)%mod;}
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int main(){
    Init();
    init(N-1);
    sci(n);sci(k);
    if(n==1)pte(1);
    else{
    	dp=work(0,n-2);
   		pte(dp[k+n-1]);
	}
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/13949808866)
