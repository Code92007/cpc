#include<bits/stdc++.h>
using namespace std;
const int N=1e6;
int op,u,v,w,root[55],cnt;
//主席树动态开点思想
struct node{
	int l,r,mn;
	node():l(0),r(0),mn(N){}
}e[N*4];
void newnode(int &p){
	p=++cnt;
	e[p].l=e[p].r=0;
	e[p].mn=N;
}
void upd(int &p,int l,int r,int x,int v){
	if(!p){
		newnode(p);
	}
	if(l==r){
		e[p].mn=min(e[p].mn,v);
		return;
	}
	int mid=(l+r)/2;
	if(x<=mid)upd(e[p].l,l,mid,x,v);
	else upd(e[p].r,mid+1,r,x,v);
	e[p].mn=min(e[e[p].l].mn,e[e[p].r].mn);
}
bool ask(int p,int l,int r,int ql,int qr,int v){
	if(ql>qr)return 0;
	if(!p)return 0;
	if(ql<=l&&r<=qr){
		return e[p].mn<=v;
	}
	int mid=(l+r)/2;
	if(ql<=mid && ask(e[p].l,l,mid,ql,qr,v))return 1;
	if(qr>mid && ask(e[p].r,mid+1,r,ql,qr,v))return 1;
	return 0;
}
int main(){
	while(~scanf("%d",&op) && op!=3){
		if(op==0){
			for(int i=0;i<=50;++i){
				root[i]=0;
			}
			cnt=0;
		}
		else if(op==1){
			scanf("%d%d%d",&u,&v,&w);
			upd(root[w],1,N,v,u);//按y轴建 维护x的最小值
		}
		else if(op==2){
			scanf("%d%d%d",&u,&v,&w);
			int ans=0;
			for(int i=0;i<=50;++i){
				ans+=ask(root[i],1,N,v,w,u);
			}
			printf("%d\n",ans);
		}
	}
	return 0;
}
