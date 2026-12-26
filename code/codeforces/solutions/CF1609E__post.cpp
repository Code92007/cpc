#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
const int INF=0x3f3f3f3f;
int n,q,x,v;
char s[N],t[5];
struct mat{
	const static int MAXN = 3;
    int c[MAXN][MAXN];
    int m, n;
    mat(){
        m=n=MAXN;
    	memset(c,0,sizeof (c));
    }
    mat(int a, int b) : m(a), n(b) {
        memset(c, 0, sizeof (c));
    }
    void reset(int a,int b){
    	m=a; n=b;
    }
    void clear(){
		memset(c, 0, sizeof(c));
    }
    mat operator + (const mat& temp) {
        mat ans(m, temp.n);
        for (int i = 0; i < m; i++)
            for (int j = i; j < temp.n; j++) {
				ans.c[i][j] = INF;
                for (int k = i; k <= j; k++){
                    ans.c[i][j] = min(ans.c[i][j] , c[i][k] + temp.c[k][j]);
                }
            }
        return ans;
    }
}dat[N*4];
void pushup(int p) {
	dat[p]=dat[p<<1]+dat[p<<1|1];
}
void init(int p,int l,int r) {
    dat[p].clear();
    int v=s[l]-'a';
    dat[p].c[v][v]=1;
}
void build(int p,int l,int r) {
    dat[p].clear();
	if(l==r) {
		init(p,l,r);
		return;
	}
	int mid=(l+r)/2;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	pushup(p);
}
void chg(int p,int l,int r,int x,int v) {
    if(l==r){
        dat[p].clear();
        dat[p].c[v][v]=1;
        return;
    }
    int mid=(l+r)/2;
    if(x<=mid)chg(p<<1,l,mid,x,v);
    else chg(p<<1|1,mid+1,r,x,v);
    pushup(p);
}
mat ask(int p,int l,int r,int ql,int qr) {
	if(ql<=l && r<=qr)return dat[p];
	int mid=(l+r)/2;
	if(ql>mid)return ask(p<<1|1,mid+1,r,ql,qr);
	if(qr<=mid)return ask(p<<1,l,mid,ql,qr);
	return ask(p<<1,l,mid,ql,mid)+ask(p<<1|1,mid+1,r,mid+1,qr);
}
int main() {
	scanf("%d%d",&n,&q);
	scanf("%s",s+1);
	build(1,1,n);
	while(q--) {
		scanf("%d%s",&x,t);
        chg(1,1,n,x,t[0]-'a');
		mat res=ask(1,1,n,1,n);
		printf("%d\n",min(res.c[0][0],min(res.c[0][1],res.c[0][2])));
	}
	return 0;
}
