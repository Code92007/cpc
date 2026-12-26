#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=1e5+10;
int n,m,k,x,now[N],nex[N],tmp[N],ans[N],to[N],pos;
struct segtree{
	int n;
	struct node{int l,r,v;}e[N<<2];
	#define l(p) e[p].l
	#define r(p) e[p].r
	#define v(p) e[p].v
	void up(int p){v(p)=v(p<<1)+v(p<<1|1);}
	void bld(int p,int l,int r){
		l(p)=l;r(p)=r;
		if(l==r){v(p)=1;return;}
		int mid=l+r>>1;
		bld(p<<1,l,mid);bld(p<<1|1,mid+1,r);
		up(p);
	}
	void init(int _n){n=_n;bld(1,1,n);}
	void chg(int p,int x,int v){
		if(l(p)==r(p)){v(p)=v;return;}
		int mid=l(p)+r(p)>>1;
		chg(p<<1|(x>mid),x,v);
		up(p);
	}
	int cnt(int p,int ql,int qr){
		if(ql<=l(p)&&r(p)<=qr)return v(p);
		int mid=l(p)+r(p)>>1,res=0;
		if(ql<=mid)res+=cnt(p<<1,ql,qr);
		if(qr>mid)res+=cnt(p<<1|1,ql,qr);
		return res;
	}
	int kth(int p,int rk){
		if(l(p)==r(p))return l(p);
		if(v(p<<1)>=rk)return kth(p<<1,rk);
        return kth(p<<1|1,rk-v(p<<1));
	}
}seg;
void ksm(int *ans,int *x,int w){//倍增x^w
    for(int i=1;i<=n;++i){
        ans[i]=i;
    }
    for(;w;w>>=1){
        if(w&1){
            for(int i=1;i<=n;++i){
                tmp[i]=ans[x[i]];//ans=ans*x
            }
            for(int i=1;i<=n;++i){
                ans[i]=tmp[i];
            }
        }
        for(int i=1;i<=n;++i){
            tmp[i]=x[x[i]];//x=x*x
        }
        for(int i=1;i<=n;++i){
            x[i]=tmp[i];
        }
    }
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i){
        now[i]=i;
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d",&k,&x);
        seg.init(n);
        int c=0;
        pos=k;
        seg.chg(1,pos,0);
        nex[++c]=now[pos];
        for(int j=n-1;j;j--){//还剩j个人没被安排 往后走nk步
            int nk=(k%j==0?j:k%j),bac=seg.cnt(1,pos,n),fro=j-bac;
            if(bac>=nk){//后面back个 从后一半找
                pos=seg.kth(1,fro+nk);
            }
            else{//后面不够 从前一半找
                pos=seg.kth(1,nk-bac);
            }
            seg.chg(1,pos,0);
            nex[++c]=now[pos];
        }
        for(int j=1;j<=n;++j){
            to[now[j]]=j;
        }
        for(int j=1;j<=n;++j){
            ans[j]=to[nex[j]];//映射序列ans
        }
        ksm(nex,ans,x);//x次映射序列nex
        for(int j=1;j<=n;++j){
            ans[j]=now[nex[j]];
        }
        for(int j=1;j<=n;++j){
            now[j]=ans[j];
        }
    }
    for(int i=1;i<=n;++i){
        printf("%d%c",now[i]," \n"[i==n]);
    }
    return 0;
}
