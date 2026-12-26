#include<iostream>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=3e5+10,mod=998244353;
int n,m,x,ans=1,inv[N];
char s[N],w[5];
//s[i]表示序列的第i个数
//第一个值(插入的第二个数)为?无解，单独维护，否则对答案贡献是1，ans维护[3,n]的?方案乘积
int cal(){
    if(s[2]=='?')return 0;
    return ans;
}
int main(){
    sci(n),sci(m);
    inv[0]=inv[1]=1;
    rep(i,2,n){
        inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    }
    scanf("%s",s+2);
    rep(i,3,n){
        if(s[i]=='?')ans=1ll*ans*(i-2)%mod;
    }
    printf("%d\n",cal());
    while(m--){
        scanf("%d%s",&x,w);
        x++;
        if(x!=2 && s[x]=='?'){
            ans=1ll*ans*inv[x-2]%mod;
        }
        s[x]=w[0];
        if(x!=2 && s[x]=='?'){
            ans=1ll*ans*(x-2)%mod;
        }
        printf("%d\n",cal());
    }
	return 0;
}
