#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,m,l,r,a[N];
int root[N],ls[50*N],rs[50*N],rig[50*N],c;
//每棵主席树维护每个值出现的当前最右位置
void upd(int l,int r,int &cur,int las,int pos,int v){
	cur=++c;
    ls[cur]=ls[las];rs[cur]=rs[las];
	if(l==r){
        rig[cur]=v;
        return;
	}
	int mid=(l+r)/2;
	if(pos<=mid)upd(l,mid,ls[cur],ls[las],pos,v);
	else upd(mid+1,r,rs[cur],rs[las],pos,v);
	rig[cur]=min(rig[ls[cur]],rig[rs[cur]]);//若区间min>=l 则所有>=l
}
int ask(int cur,int l,int r,int v){
    if(!cur || l==r){
        return l;
    }
    int mid=(l+r)/2;
	if(rig[ls[cur]]<v){
        return ask(ls[cur],l,mid,v);
	}
	return ask(rs[cur],mid+1,r,v);
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        if(a[i]>n){
            root[i]=root[i-1];
        }
        else{
            upd(0,n,root[i],root[i-1],a[i],i);//值域区间中 当前区间出现的最大位置
        }
    }
    while(m--){
        scanf("%d%d",&l,&r);
        printf("%d\n",ask(root[r],0,n,l));//最小的值域区间中 位置<l的值
    }
    return 0;
}
