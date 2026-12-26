#include <bits/stdc++.h>
using namespace std;
const int N=(1<<18)+5;
typedef long long ll;
int n,q,op,x,y,rev[20],swp[20];
struct segtree{
	int n;
	struct node{int ls,rs,dep;ll v;}e[N<<2];
	#define ls(p) e[p].ls
	#define rs(p) e[p].rs
	#define d(p) e[p].dep
	#define v(p) e[p].v
	void up(int p){v(p)=v(ls(p))+v(rs(p));}
	void bld(int p,int l,int r){
		if(l==r){scanf("%lld",&(v(p)));d(p)=0;return;}
		int mid=l+r>>1;
		bld(ls(p)=(p<<1),l,mid);
		bld(rs(p)=(p<<1|1),mid+1,r);
		d(p)=d(ls(p))+1;
		up(p);
	}
	void init(int _n){n=_n;bld(1,1,n);}
	void chg(int p,int l,int r,int x,ll v){
	    if(rev[d(p)]){
            x=r-(x-l);
	    }
		if(l==r){v(p)=v;return;}
		int mid=(l+r)/2,len=mid-l+1;
        if(swp[d(p)]){
            if(x<=mid)x+=len;
            else x-=len;
        }
		if(x<=mid)chg(ls(p),l,mid,x,v);
		else chg(rs(p),mid+1,r,x,v);
		up(p);
	}
	ll cnt(int p,int l,int r,int ql,int qr){
	    if(rev[d(p)]){
             ql=r-(ql-l);
             qr=r-(qr-l);
             swap(ql,qr);
	    }
		if(ql<=l && r<=qr)return v(p);
		int mid=(l+r)/2,len=mid-l+1;
		ll res=0;
		if(swp[d(p)]){
            if(qr<=mid){
                return cnt(rs(p),mid+1,r,ql+len,qr+len);
            }
            else if(ql>mid){
                return cnt(ls(p),l,mid,ql-len,qr-len);
            }
            else{
                return cnt(ls(p),l,mid,l,qr-len)+cnt(rs(p),mid+1,r,ql+len,r);
            }
		}
		else{
            if(qr<=mid){
                return cnt(ls(p),l,mid,ql,qr);
            }
            else if(ql>mid){
                return cnt(rs(p),mid+1,r,ql,qr);
            }
            else{
                return cnt(ls(p),l,mid,ql,mid)+cnt(rs(p),mid+1,r,mid+1,qr);
            }
		}
	}
}seg;
int main(){
    scanf("%d%d",&n,&q);
    n=1<<n;
    seg.init(n);
    while(q--){
        scanf("%d%d",&op,&x);
        if(op==1){
            scanf("%d",&y);
            seg.chg(1,1,n,x,y);
        }
        else if(op==2){
            rev[x]^=1;
        }
        else if(op==3){
            swp[x+1]^=1;
        }
        else{
            scanf("%d",&y);
            printf("%lld\n",seg.cnt(1,1,n,x,y));
        }
    }
    return 0;
}
