#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define sci(x) scanf("%d",&(x))
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
const int N=1e6+10,M=1e6+10,INF=0x3f3f3f3f,mod=1e9+7;//998244353
int n,x,stk[N],c;
ll ans;
//维护一个单减栈 用栈顶最小值点弹栈来计算贡献
int main(){
	sci(n);
	stk[0]=INF;
	rep(i,1,n){
		sci(x);
		while(c && x>=stk[c]){
			if(x>=stk[c-1])ans+=stk[c-1];
			else ans+=x;
			c--;
		}
		stk[++c]=x;
	}
	per(i,c-1,1){
		ans+=stk[i];
	}
	printf("%lld\n",ans);
	return 0;
}
