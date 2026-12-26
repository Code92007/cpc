#include<iostream>
#include<cstdio>
#include<map>
#define LL __int128
using namespace std;
typedef long long ll;
const int MAXN = 1e6+10;//最大方程数
LL p,q;
LL K, C[MAXN], M[MAXN], x, y;
LL gcd(LL a, LL b)
{
    return b == 0 ? a : gcd(b, a % b);
}
LL exgcd(LL a, LL b, LL &x, LL &y)
{
    if (b == 0) {x = 1, y = 0; return a;}
    LL r = exgcd(b, a % b, x, y), tmp;
    tmp = x; x = y; y = tmp - (a / b) * y;
    return r;
}
LL inv(LL a, LL b)
{
    LL r = exgcd(a, b, x, y);
    while (x < 0) x += b;
    return x;
}
LL excrt(LL K)
{
    for (LL i = 1; i <= K; i++)
	{
		scanf("%lld%lld",&p, &q);//x==c[i](mod m[i])
		M[i]=p; C[i]=q;
	}
    bool flag = 1;
    for (LL i = 2; i <= K; i++)
	{
        LL M1 = M[i - 1], M2 = M[i], C2 = C[i], C1 = C[i - 1], T = gcd(M1, M2);
        if ((C2 - C1) % T != 0) {flag = 0; break;}
        M[i] = (M1 * M2) / T;
        C[i] = ( inv( M1 / T , M2 / T ) * (C2 - C1) / T ) % (M2 / T) * M1 + C1;
        C[i] = (C[i] % M[i] + M[i]) % M[i];
    }
    return flag ? C[K] : -1;
}
int main()
{
    while (~scanf("%lld", &K))
	printf("%lld\n",(ll)(excrt(K)));
    return 0;
}
