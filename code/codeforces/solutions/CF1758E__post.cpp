#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
typedef long long ll;
const int maxn=4e5+10,mod=1e9+7;
int t,n,m,h,par[maxn];
ll pos[maxn];
void init(int x){
	for(int i=0;i<x;++i){
		par[i]=i;
		pos[i]=0;
	}
}
int find(int x){
	if(par[x]==x)return x;
	int fa=par[x];//直接基类
	par[x]=find(par[x]);//路径压缩
	(pos[x]+=pos[fa])%=h;//树上前缀和 两链变一链 直接连树根
	return par[x];//返回树根
}
//y比x大v
bool unite(int x,int y,ll v){
	int px=find(x),py=find(y);
	if(px==py){
		if((pos[x]+v-pos[y])%h)return 0;
		return 1;
	}
	//把y所在树的树根挂在x所在树的树根上 只改树根py
	par[py]=px;//rank[py]=rank[y现在]-rank[y之前]==(rank[x]+v)-rank[y]
	pos[py]=((pos[x]+v-pos[y])%h+h)%h;//注意rank可能有负 与将负旋为0的根是等价的
	return 1;
}
int solve(){
    vector<vector<ll> >a(n+1,vector<ll>(m+1,0));
    int all=0,cnt=0;
    init(m);
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            scanf("%lld",&a[i][j]);
        }
    }
    for(int i=0;i<n;++i){
        int las=-1;
        for(int j=0;j<m;++j){
            if(a[i][j]==-1)continue;
            if(~las && !unite(las,j,(a[i][j]-a[i][las]+h)%h)){
                return 0;
            }
            las=j;
        }
    }
    /*
    init(n);
    for(int j=0;j<m;++j){
        int las=-1;
        for(int i=0;i<n;++i){
            if(a[i][j]==-1)continue;
            if(~las && !unite(las,i,a[i][j]-a[las][j])){
                return 0;
            }
            las=i;
        }
    }*/
    init(n+m);
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            if(~a[i][j])par[find(n+j)]=find(i);
        }
    }
    for(int i=0;i<n+m;++i){
        if(find(i)==i)cnt++;
    }
    int res=1;
    for(int i=1;i<cnt;++i){
        res=1ll*h*res%mod;
    }
    //printf("res:%d h:%d\n",res,h);
    //printf("res:%d\n",res);
    return res;
}
int main(){
    scanf("%d",&t);
    for(int i=1;i<=t;++i){
        scanf("%d%d%d",&n,&m,&h);
        printf("%d\n",solve());
    }
	return 0;
}
/*
hdu3047 带权并查集
1 2
-1 -1
1 -1
-1 2
1 0 -1
-1 -1 2
n+m-1个点 现在有3个点
-1 -1 -1
-1 -1 -1
n+m-1个点 现在有0个点
*/
