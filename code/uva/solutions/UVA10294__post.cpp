#include<iostream>
#include<cstdio>
using namespace std;
typedef long long ll;
const int N=55;
int n,t;
ll f[N],cyc,rev;//t的阶乘,旋转,翻转
int gcd(int a,int b){
    return b==0?a:gcd(b,a%b);
}
int main(){
    while(~scanf("%d%d",&n,&t) && n){
        f[0]=1;
        for(int i=1;i<=n;++i){
            f[i]=f[i-1]*t;
        }
        cyc=rev=0;
        for(int i=0;i<n;++i){
            cyc+=f[gcd(i,n)];//旋转
        }
        if(n&1)rev=n*f[(n+1)/2];//翻转奇数
        else rev=n/2*(f[n/2+1]+f[n/2]);//翻转偶数
        printf("%lld %lld\n",cyc/n,(cyc+rev)/2/n);//所有置换方案的平均数
    }
    return 0;
}
