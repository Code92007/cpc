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
const int N=1e5+5,M=N*2,K=1e4+10;
int n,m,a[N],b[N],x[M],c;
int l,r,pos[N],sz;
ll res;
struct BitPre{
	int n;
	ll tr[M];
	void init(int _n){
		n=_n;
		memset(tr,0,(n+1)*sizeof(*tr));
	}
	void add(int x,ll v){
		for(int i=x;i<=n;i+=i&-i)
		tr[i]+=v;
	}
	ll sum(int x){
		ll ans=0;
		for(int i=x;i;i-=i&-i)
		ans+=tr[i];
		return ans;
	}
}sa,ca,sb,cb;//suma,cnta
struct node{
	int l,r,id;
	ll ans;
}e[K];
bool cmp1(node a,node b){
	if(pos[a.l]==pos[b.l])return a.r<b.r;
	return a.l<b.l;
}
bool cmp2(node a,node b){
	return a.id<b.id;
}
void opa(int p,int op){
	//printf("p:%d op:%d ",p,op);
	p=a[p];
	int v=cb.sum(p);
	ll w=(2ll*v-r)*x[p]+sb.sum(c)-2*sb.sum(p);
	res+=w*op;
	//printf("wa:%lld\n",w*op);
	sa.add(p,op*x[p]);
	ca.add(p,op);
}
void opb(int p,int op){
	//printf("p:%d op:%d ",p,op);
	p=b[p];
	int v=ca.sum(p);
	ll w=(2ll*v-l)*x[p]+sa.sum(c)-2*sa.sum(p);
	res+=w*op;
	//printf("wb:%lld\n",w*op);
	sb.add(p,op*x[p]);
	cb.add(p,op);
}
int main(){
	sci(n);
	rep(i,1,n){
		sci(a[i]);
		x[++c]=a[i];
    }
    rep(i,1,n){
    	sci(b[i]);
    	x[++c]=b[i];
    }
    sort(x+1,x+c+1);
    c=unique(x+1,x+c+1)-(x+1);
    sa.init(c);
    ca.init(c);
    sb.init(c);
    cb.init(c);
    // printf("c:%d\n",c);
    // rep(i,1,c){
    	// printf("i:%d x:%d\n",i,x[i]);
    // }
    rep(i,1,n){
    	a[i]=lower_bound(x+1,x+c+1,a[i])-x;
    	b[i]=lower_bound(x+1,x+c+1,b[i])-x;
    	//printf("i:%d ai:%d bi:%d\n",i,a[i],b[i]);
    }
    sci(m);
	//sz=sqrt(n);
	sz=n/pow(m,0.25);
	if(sz<1)sz=1;
	rep(i,1,n){
		pos[i]=1+(i-1)/sz;
	}
    rep(i,1,m){
		scanf("%d%d",&e[i].l,&e[i].r);
		e[i].id=i;
	}
	sort(e+1,e+m+1,cmp1);
	l=1;r=0;
	sa.add(a[1],x[a[1]]);
	ca.add(a[1],1);
	rep(i,1,m){
		for(;r<e[i].r;r++)opb(r+1,1);
		for(;r>e[i].r;r--)opb(r,-1);
		for(;l<e[i].l;l++)opa(l+1,1);
		for(;l>e[i].l;l--)opa(l,-1);
		//printf("l:%d r:%d\n",l,r);
		e[i].ans=res;
	}
	sort(e+1,e+m+1,cmp2);
	rep(i,1,m){
		printf("%lld\n",e[i].ans);
	}
	return 0;
}
