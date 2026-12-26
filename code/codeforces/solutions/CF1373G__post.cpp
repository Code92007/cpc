#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=4e5+10;
int n,k,m,x,y,num[N],pos;
set<ll>cell,now;
struct segtree{
	int n;
	struct node{int l,r,v,add;}e[N<<2];
	#define l(p) e[p].l
	#define r(p) e[p].r
	#define v(p) e[p].v
	#define a(p) e[p].add
	void up(int p){v(p)=max(v(p<<1),v(p<<1|1));}
	void bld(int p,int l,int r){
		l(p)=l;r(p)=r;
		if(l==r){v(p)=l-1;return;}
		int mid=l+r>>1;
		bld(p<<1,l,mid);bld(p<<1|1,mid+1,r);
		up(p);
	}
	void init(int _n){n=_n;bld(1,1,n);}
	void psd(int p){
            if(a(p)){
                 a(p<<1)+=a(p),a(p<<1|1)+=a(p);
                 v(p<<1)+=a(p),v(p<<1|1)+=a(p);
                 a(p)=0;
            }
	}
	void chg(int p,int ql,int qr,int v){
	    if(ql<=l(p)&&r(p)<=qr){
                a(p)+=v;
                v(p)+=v;
                return;
	    }
	    psd(p);
	    int mid=l(p)+r(p)>>1;
	    if(ql<=mid)chg(p<<1,ql,qr,v);
            if(qr>mid)chg(p<<1|1,ql,qr,v);
	    up(p);
	}
	int ask(int p,int ql,int qr){
	    if(ql<=l(p)&&r(p)<=qr)return v(p);
	    psd(p);
	    int mid=l(p)+r(p)>>1,res=0;
	    if(ql<=mid)res=max(res,ask(p<<1,ql,qr));
	    if(qr>mid)res=max(res,ask(p<<1|1,ql,qr));
	    return res;
	}
}seg;
int main(){
    scanf("%d%d%d",&n,&k,&m);
    seg.init(2*n);
    for(int i=1;i<=m;++i){
        scanf("%d%d",&x,&y);
        pos=y+abs(x-k);
        //printf("p:%d\n",pos);
        if(cell.count(1ll*x*N+y)){//
            cell.erase(1ll*x*N+y);
            num[pos]--;
            if(num[pos]==0){
                now.erase(pos);
            }
            seg.chg(1,1,pos,-1);
        }
        else{
            cell.insert(1ll*x*N+y);
            num[pos]++;
            if(num[pos]==1){
                now.insert(pos);
            }
            seg.chg(1,1,pos,1);
        }
        if(now.empty())puts("0");
        else printf("%d\n",max(0,seg.ask(1,1,*now.rbegin())-n));
    }
    return 0;
}
