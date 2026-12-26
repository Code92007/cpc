#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,m,l,r,a[N],pos[N];
int root[N],ls[50*N],rs[50*N],sum[50*N],c;
int lasans;
void upd(int l,int r,int &cur,int las,int pos){
	cur=++c;
        ls[cur]=ls[las];rs[cur]=rs[las];
	sum[cur]=sum[las]+1;
	if(l==r)return;
	int mid=(l+r)/2;
	if(pos<=mid)upd(l,mid,ls[cur],ls[las],pos);
	else upd(mid+1,r,rs[cur],rs[las],pos);
}
int ask(int l,int r,int cur,int las,int ql,int qr){
	if(ql<=l&&r<=qr)return sum[cur]-sum[las];
	int ans=0;
	int mid=(l+r)/2;
	if(ql<=mid)ans+=ask(l,mid,ls[cur],ls[las],ql,qr);
	if(qr>mid)ans+=ask(mid+1,r,rs[cur],rs[las],ql,qr);
	return ans;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        pos[a[i]]=i;
    }
    for(int i=1;i<=n;++i){
        //printf("%d: pos:%d\n",i,pos[a[i]+1]);
        upd(0,n,root[i],root[i-1],pos[a[i]+1]);
    }
    scanf("%d",&m);
    while(m--){
        scanf("%d%d",&l,&r);
        l^=lasans;r^=lasans;
        if(l<1 || l>r || r>n)continue;
        printf("%d\n",lasans=((r-l+1)-ask(0,n,root[r],root[l-1],l,r)));
    }
    return 0;
}
