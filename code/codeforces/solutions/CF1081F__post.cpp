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
const int N=305,M=33;
int n,t,a[M],b[N];
char ans[N];
int ask(int l,int r){
	printf("? %d %d\n",l,r);
	fflush(stdout);
	int v;
	scanf("%d",&v);
	return v;
}
void out(){
	rep(i,1,n)ans[i]=b[i]+'0';
	ans[n+1]='\0';
	printf("! %s",ans+1);
	fflush(stdout);
}
void sol(){
	sci(n),sci(t);
	int pre=0,suf=t;
	rep(i,1,n-1){
		int mn=n,mx=0,lasj=0;
		rep(j,1,32){
			a[j]=ask(i+1,n);
			if(j%2==0){
				mn=min(mn,a[j]);
				mx=max(mx,a[j]);
				if(mn!=mx){lasj=j;break;}
			}
		}
		int now=a[lasj];
		while(now!=t)now=ask(i+1,n),now=ask(i+1,n);
		int one=i-1-pre+suf-1;// zero=i-1-pre+suf+1;
		if(one==(mn^mx^t))b[i]=1;
		else b[i]=0;
		//printf("mn:%d mx:%d mn^mx^t:%d one:%d zero:%d b:%d\n",mn,mx,mn^mx^t,one,zero,b[i]);
		pre+=b[i];suf-=b[i];
	}
	b[n]=suf;
	out();
}
int main(){
	sol();
	return 0;
}
