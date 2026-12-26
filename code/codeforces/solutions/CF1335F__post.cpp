#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
typedef long long ll;
typedef double db;
#define fi first
#define se second
#define pb push_back
#define vi vector<int>
#define SZ(x) (int)(x.size())
#define sci(x) scanf("%d",&(x))
#define all(v) (v).begin(),(v).end()
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define syn ios::sync_with_stdio(false);cin.tie(0);cout.tie(0)
ll modpow(ll x,ll n,ll mod){ll res=1;for(;n;n>>=1,x=x*x%mod)if(n&1)res=res*x%mod;return res;}
const db eps=1e-8,PI=acos(-1.0);
const int N=1e6+10,M=201,INF=0x3f3f3f3f,mod=1e9+7;//998244353
int t,n,m,c,x,y,sz,now,nex,fa;
int par[N],to[N],dfn[N],tot,len,ans[N],b[N],d[N];
char col[N],dir[N],w[N];
int vis[N];
vi sm[N];
int find(int x){
	return par[x]==x?x:par[x]=find(par[x]);
}
int f(int x,int y){
	return x*m+y;
}
void g(int v,int &x,int &y){
	x=v/m;y=v%m;
}
void unite(int x,int y){
	x=find(x),y=find(y);
	if(x==y)return;
	if(x>y)swap(x,y);
	par[y]=x;
}
void dfs(int u){
//	printf("u:%d\n",u);
	dfn[u]=++tot;
	vis[u]=1;
	if(!vis[to[u]]){
		dfs(to[u]);
	}
	else if(vis[to[u]]==1){
		len=dfn[u]-dfn[to[u]]+1;
		d[to[u]]=0;
	}
//	printf("len:%d\n",len);
	d[u]=(d[to[u]]+1)%len;
	if(!ans[d[u]]){
		ans[d[u]]=1;
	}
	if(col[u]=='0'){
		ans[d[u]]=2;
	}
//	printf("uU:%d\n",u);
	vis[u]=2;
	tot--;
}
void add(int u,int v){
	to[u]=v;
	unite(u,v);
}
int main(){
	sci(t);
	while(t--){
		sci(n),sci(m);sz=n*m;
		rep(i,0,sz-1){
			to[i]=-1;
			sm[i].clear();
			par[i]=i;
			vis[i]=0;
		}
		c=0;
		rep(i,0,n-1){
			scanf("%s",w);
			for(int j=0;w[j];j++){
				col[c++]=w[j];
			}
		}
		col[c]='\0';
		c=0;
//		printf("01:%s\n",col);
		rep(i,0,n-1){
			scanf("%s",w);
			for(int j=0;w[j];j++){
				dir[c++]=w[j];
			}
		}
		dir[c]='\0';
//		printf("dir:%s\n",dir);
		rep(i,0,n-1){
			rep(j,0,m-1){
				now=f(i,j);
				if(dir[now]=='U')nex=f(i-1,j);
				else if(dir[now]=='R')nex=f(i,j+1);
				else if(dir[now]=='D')nex=f(i+1,j);
				else if(dir[now]=='L')nex=f(i,j-1);
				add(now,nex);
			}
		}
		rep(i,0,sz-1){
			fa=find(i);
			sm[fa].pb(i);
		}
		tot=0;
		int all=0,blk=0;
		rep(i,0,sz-1){
			if(par[i]==i){
//				puts("gg");
				len=0;
				for(auto &v:sm[i]){
//					printf("v:%d\n",v);
					if(!vis[v]){
						dfs(v);
					}
				}
				rep(j,0,len-1){
					if(ans[j])all++;
					if(ans[j]==2)blk++;
					ans[j]=0;
				}
			}
		}
		printf("%d %d\n",all,blk);
	}
	return 0;
}
