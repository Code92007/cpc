// Problem: G - Palindrome Construction
// Contest: AtCoder - AtCoder Beginner Contest 349
// URL: https://atcoder.jp/contests/abc349/tasks/abc349_g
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
const int N=2e5+10;
int n,mx,pos,p[N],a[N],par[N],ans[N];
vector<P>no;
vector<int>ban[N];
int find(int x){
	return par[x]==x?x:par[x]=find(par[x]);
}
void NO(){
	puts("No");
	exit(0);
}
void un(int x,int y){
	x=find(x),y=find(y);
	if(x==y)return;
	par[y]=x;
}
int main(){
	sci(n);
	rep(i,1,n){
		sci(a[i]);
		a[i]++;
		par[i]=i;
	}
	rep(i,1,n){
		if(i<mx){
			p[i]=min(p[2*pos-i],mx-i);
		}
		else{
			p[i]=1;
		}
		if(p[i]>a[i])NO();
		while(p[i]<a[i]){
			un(i-p[i],i+p[i]);
			p[i]++;
		}
		if(i+p[i]>mx){
			pos=i;
			mx=i+p[i];
		}
		if(i-a[i]>=1 && i+a[i]<=n){
			no.pb(P(i-a[i],i+a[i]));
		}
	}
	for(auto &x:no){
		int u=x.fi,v=x.se;
		u=find(u),v=find(v);
		if(u==v)NO();
		ban[u].pb(v);
		ban[v].pb(u);
	}
	puts("Yes");
	rep(i,1,n){
		int f=find(i);
		if(!ans[f]){
			set<int>q;
			for(auto &v:ban[f]){
				q.insert(ans[v]);
			}
			ans[f]=1;
			while(q.count(ans[f]))ans[f]++;
		}
		printf("%d%c",ans[f]," \n"[i==n]);
	}
	return 0;
}
