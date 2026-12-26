// Problem: F - Xor Sum 3
// Contest: AtCoder - AtCoder Beginner Contest 141
// URL: https://atcoder.jp/contests/abc141/tasks/abc141_f
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
//
// Powered by CP Editor (https://cpeditor.org)
#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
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
const int N=1e5+10,M=62;
int n;
ll s,a[N],k[M];
void ins(ll x){
    per(i,60,0){
        if(x&(1ll<<i)){
            if(k[i])x=x^k[i];
            else{
                k[i]=x;
                return;
            }
        }
    }
}
ll ask(ll x){
	per(i,60,0){
		if((x^k[i])>x)x^=k[i];
	}
	return x;
}
int main(){
	sci(n);
	rep(i,1,n){
		scanf("%lld",&a[i]);
		s^=a[i];
	}
	rep(i,1,n){
		ins(a[i]&(~s));
	}
	printf("%lld\n",2ll*ask(0)+s);
    return 0;
}
