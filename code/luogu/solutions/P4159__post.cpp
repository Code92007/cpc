#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;
typedef long long ll;
const int MOD = 2009;
const int MAXN = 102;
const int N = 13;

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
                    ans.c[i][j] += c[i][k] * temp.c[k][j];//能不取模 尽量不取模
                //这里maxn=2 故不会超过ll 视具体情况 改变取模情况
                ans.c[i][j]%=MOD;
            }
        return ans;
    }
    friend mat operator ^(mat M, ll n) //幂次一般为ll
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
int n,m,t;
char s[N];
int main(){
    scanf("%d%d",&n,&t);
    mat a(9*n,9*n);
    for(int i=0;i<n;++i){
        for(int j=0;j<8;++j){//0-8
            a.c[9*i+j][9*i+j+1]=1;
        }
        scanf("%s",s);
        int v;
        for(int j=0;j<n;++j){
            v=s[j]-'0';
            if(!v)continue;
            a.c[9*i+v-1][9*j]=1;
        }
    }
    a=a^(a,t);
    printf("%lld\n",a.c[0][9*(n-1)]);
    return 0;
}
