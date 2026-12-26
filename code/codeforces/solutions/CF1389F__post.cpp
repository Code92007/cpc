#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=4e5+10;
int n,a[N],c;
struct segtree{
	int n;
	struct node{int l,r,v,c;}e[N<<2];
	#define l(p) e[p].l
	#define r(p) e[p].r
	#define v(p) e[p].v
	#define c(p) e[p].c
	void up(int p){v(p)=max(v(p<<1),v(p<<1|1));}
	void bld(int p,int l,int r){
		l(p)=l;r(p)=r;
		c(p)=0;
		if(l==r){v(p)=0;return;}
		int mid=l+r>>1;
		bld(p<<1,l,mid);bld(p<<1|1,mid+1,r);
		up(p);
	}
	void init(int _n){n=_n;bld(1,0,n);}
	void psd(int p){
        v(p<<1)+=c(p);v(p<<1|1)+=c(p);
        c(p<<1)+=c(p);c(p<<1|1)+=c(p);
        c(p)=0;
	}
	void chg(int p,int x,int w){
		if(l(p)==r(p)){v(p)=max(v(p),w);return;}
		int mid=l(p)+r(p)>>1;
		chg(p<<1|(x>mid),x,w);
		up(p);
	}
	void add(int p,int ql,int qr,int w){
		if(ql<=l(p)&&r(p)<=qr){
            v(p)+=w;
            c(p)+=w;
            return;
		}
		int mid=l(p)+r(p)>>1;
		psd(p);
		if(ql<=mid)add(p<<1,ql,qr,w);
		if(qr>mid)add(p<<1|1,ql,qr,w);
		up(p);
	}
	int ask(int p,int ql,int qr){
		if(ql<=l(p)&&r(p)<=qr)return v(p);
		int mid=l(p)+r(p)>>1,res=0;
		psd(p);
		if(ql<=mid)res=max(res,ask(p<<1,ql,qr));
		if(qr>mid)res=max(res,ask(p<<1|1,ql,qr));
		return res;
	}
}dp[2];
struct node{
    ll l,r,op;
}e[N];
bool operator<(node a,node b){
    return a.r<b.r||(a.r==b.r && a.l>b.l);
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d%d%d",&e[i].l,&e[i].r,&e[i].op);
        a[++c]=e[i].l;a[++c]=e[i].r;
        e[i].op--;
    }
    sort(a+1,a+c+1);
    c=unique(a+1,a+c+1)-(a+1);
    for(int i=0;i<2;++i){
        dp[i].init(c);
    }
    for(int i=1;i<=n;++i){
        e[i].l=lower_bound(a+1,a+c+1,e[i].l)-a;
        e[i].r=lower_bound(a+1,a+c+1,e[i].r)-a;
    }
    sort(e+1,e+n+1);
    for(int i=1;i<=n;){
        int j=i;
        while(j+1<=n && e[j+1].r==e[i].r){
            j++;
        }
        for(int k=i;k<=j;++k){
            int l=e[k].l,r=e[k].r,op=e[k].op;
            dp[op^1].add(1,0,l-1,1);
        }
        int ans[2]={0,0};
        for(int k=i;k<=j;++k){
            int l=e[k].l,r=e[k].r,op=e[k].op;
            ans[op]=max(ans[op],dp[op^1].ask(1,0,l-1));
        }
        for(int k=0;k<2;++k){
            dp[k].chg(1,e[i].r,ans[k]);
        }
        i=j+1;
    }
    printf("%d\n",max(dp[0].ask(1,0,c),dp[1].ask(1,0,c)));
    return 0;
}
