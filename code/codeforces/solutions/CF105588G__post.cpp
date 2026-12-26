#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef double db;
typedef pair<ull,ull> P;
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
const int N=5e3+10,M=5e3;
int t,f[N][N],g[N][N],up;
ll a,b;
bool dfs(int x,ll y,int s){
	if(s>up)return 0;
	if(x%y==0 || y%x==0)return 1;
	int w=g[y%x][x];
	return dfs(x-w,y,s+1) || dfs(x,y-w,s+1);
}
int main(){
	sci(t);
	rep(i,0,M){
		g[i][0]=g[0][i]=i;
	}
	rep(i,1,M){
		rep(j,1,M){
			g[i][j]=g[j%i][i];
		}
	}
	while(t--){
		scanf("%lld%lld",&a,&b);
		up=0;
		while(!dfs(a,b,0))up++;
		printf("%d\n",up+2);
	}
	return 0;
}
