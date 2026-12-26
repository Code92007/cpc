#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;
typedef long long ll;
const ll mod = 1e9+7;
const ll MOD = 1e9+7;
const int MAXN = 22;
ll d,k,inv,ans;
ll modpow(ll x,ll n,ll mod)
{
	ll res=1;
	for(;n;n/=2,x=x*x%mod)
	if(n&1)res=res*x%mod;
	return res;
}
struct mat {
    ll c[MAXN][MAXN];
    int m, n;
    mat(){
    	memset(c, 0, sizeof(c));
    	m=n=MAXN;
    }
    mat(int a, int b) : m(a), n(b) {
        memset(c, 0, sizeof(c));
    }
    void clear(){
		memset(c, 0, sizeof(c));
    }
    mat operator * (const mat& temp) {
        mat ans(m, temp.n);
        for (int i = 0; i < m; i ++)
            for (int j = 0; j < temp.n; j ++)
            {
                for (int k = 0; k < n; k ++)
                {
					ans.c[i][j] += c[i][k] * temp.c[k][j]%MOD;//能不取模 尽量不取模
                	//这里maxn=2 故不会超过ll 视具体情况 改变取模情况
                	if(ans.c[i][j]>=MOD)ans.c[i][j]%=MOD;
                }
            }
        return ans;
    }
    friend mat operator ^(mat M, ll n)
	{
   		mat ans(M.m, M.m);
    	for (int i = 0; i < M.m; i ++)
        ans.c[i][i] = 1;
   		 while (n > 0) {
        if (n & 1) ans = ans * M;
        M = M * M;
        n >>= 1;
    	}
    return ans;
	}
};
int main()
{
	scanf("%lld%lld",&d,&k);
	mat a(k+1,k+1),b(k+1,1);
	inv=modpow(k,mod-2,mod);

	for(int i=0;i<k;++i)
	a.c[0][i]=inv;
	a.c[0][k]=1;
	for(int i=1;i<k;++i)
	a.c[i][i-1]=1;
	a.c[k][k]=1;
	a=a^(d-k);

	for(int i=0;i<k;++i)
	b.c[i][0]=k;
	b.c[k][0]=1;

	a=a*b;

	printf("%lld\n",a.c[0][0]);
	return 0;
}
