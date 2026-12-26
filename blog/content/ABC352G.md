## 题目

![原文插图](https://i-blog.csdnimg.cn/blog_migrate/fbd7bffd9d48d80e58bf163609258a17.png)

一盒抽屉，里面有n(n<=3e5)种袜子，第i种有ai(2<=ai<=3000)只

每次抽一只袜子不放回，直到凑齐一双袜子后结束，

求结束时抽取的次数的期望，答案对998244353取模

## 思路来源

元老群全月&starsilk&propane

## 题解

完成目标的期望数=每种未完成的状态的到达概率之和

总步数的期望可以拆成第1 2 3...n步的贡献，

可以把每一步拆开来算然后加起来，

每个式子都是第i步还没结束的概率

相当于有这个概率会有第i步

推导过程：

记p(i) i >= 0为取i次后能够取出一对袜子的概率，则最终期望是

$\sum\limits_{i=0}^\infty (1-p(i))$

0p(0) + p(1) - p(0) + 2(p(2) - p(1)) + 3(p(3) - p(2))+...

=  
p(1)-p(0) + p(2)-p(1)+p(3)-p(2)+...  
+  
p(2) - p(1) + p(3) - p(2) + ...  
+  
p(3) - p(2) + ...

= 1-p(0) + 1-p(1) + 1-p(2) + ...

然后就是分治ntt板子部分了，

对于第k次抽取袜子后游戏还没结束的概率

分子需要支持取k次计算每种袜子只取出来1次的方案数

即生成函数$(a_{1}x+1)*(a_{2}x+1)*...*(a_{n}x+1)[x^k]$

分母需要计算取k次总的方案数，为sum\*(sum-1)\*...\*(sum-k+1)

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
int n,a[N],c,f[N],res,s1,s2,sum;
Z fac[N],ifac[N];
vector<Z>dp;
vector<Z>work(int l, int r){
    if(l==r){
        vector<Z>tmp;
        tmp.push_back(Z(1));
        tmp.push_back(Z(a[l]));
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
    sci(n);
    f[0]=1;
    rep(i,1,n){
        sci(a[i]);
        sum+=a[i];
    }
    rep(i,1,n+2){
        f[i]=1ll*f[i-1]*(sum+1-i)%mod;
    }
    dp=work(1,n);
    rep(j,1,n){
        int w1=1ll*dp[j].x*fac[j].x%mod;
        w1=1ll*w1*modpow(f[j],mod-2,mod)%mod;
        res=(res+1ll*w1%mod)%mod;
    }
    //res=(1-res+mod)%mod;
    pte(1+res);
    return 0;
}
/*
1 1 2 2 2 2
1/2 1/4
1/4 1/3 2
2/cnt*(cnt-1)
*/
// rep(i,1,c){
//     add(dp[i],mod-1ll*dp[i-1]*cnt[v]%mod);
// }
// rep(j,0,c){//前面有j种
//     int w=1ll*fac[j+1]*dp[j]%mod*cnt[v]%mod*(cnt[v]-1+mod)%mod;
//     w=1ll*w*modpow(f[j+2],mod-2,mod)%mod;
//     ans=(ans+w)%mod;
// }
// per(i,c,1){
//     add(dp[i],1ll*dp[i-1]*cnt[v]%mod);
// }
```

---

作者 小衣同学 · [CSDN 原文](https://blog.csdn.net/Code92007/article/details/138466128)
