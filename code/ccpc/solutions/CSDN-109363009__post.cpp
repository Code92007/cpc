#include <bits/stdc++.h>
using namespace std;
const int N=4e5+10;
const int INF=0x3f3f3f3f;
#define fi first
#define se second
#define pb push_back
typedef pair<int,int> P;
P a,b;
vector<int>nex[N];
int t,n,m,c,nowl,l[N],d[N],X[N],Y[N],x[N],p;
int mx[N],mn[N],par[N];
bool vis[N];
int find(int x){
	return par[x]==x?x:par[x]=find(par[x]);
}
bool in(P a,P b){
	return b.fi<=a.fi && a.fi<=b.se && b.fi<=a.se && a.se<=b.se;
}
void mer(int x,int y){
	x=find(x),y=find(y);
	if(x==y)return;
	par[y]=x;
	mn[x]=min(mn[x],mn[y]);
	mx[x]=max(mx[x],mx[y]);
}
bool same(int x,int y){
	x=find(x),y=find(y);
	return x==y;
}
int main(){
	scanf("%d",&t);
	for(int ca=1;ca<=t;++ca){
		c=0;p=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=2*n;++i){
			par[i]=i;
			nex[i].clear();
			vis[i]=0;
		}
		for(int i=1;i<=m;++i){
			scanf("%d%d",&X[i],&Y[i]);
		}
		for(int i=1;i<=n;++i){
			scanf("%d%d",&l[i],&d[i]);
			x[++p]=l[i];x[++p]=d[i];
		}
		sort(x+1,x+p+1);
		p=unique(x+1,x+p+1)-(x+1);
		for(int i=1;i<=n;++i){
			l[i]=lower_bound(x+1,x+p+1,l[i])-x;
			d[i]=lower_bound(x+1,x+p+1,d[i])-x;
			mx[i]=mn[i]=l[i];
			mx[i+n]=mn[i+n]=d[i];
		}
		bool ok=1;
		for(int i=1;i<=m;++i){
			if(same(X[i],Y[i])){
				ok=0;
				break;
			}
			mer(X[i],Y[i]+n);
			mer(X[i]+n,Y[i]);
		}
		printf("Case %d: ",ca);
		if(!ok){
			puts("IMPOSSIBLE");
			continue;
		}
		int lim=0,nowl=INF;
		for(int i=1;i<=n;++i){
			int f1=find(i),f2=find(i+n);
			if(vis[f1]||vis[f2])continue;
			vis[f1]=vis[f2]=1;
			lim=max(lim,min(mx[f1],mx[f2]));
			a=P(mn[f1],mx[f1]);
			b=P(mn[f2],mx[f2]);
			if(in(a,b)){
				nowl=min(nowl,mn[f1]);
			}
			else if(in(b,a)){
				nowl=min(nowl,mn[f2]);
			}
			else{
				if(mx[f2]>mx[f1])nowl=min(nowl,mn[f2]),nex[mx[f2]].pb(mn[f1]);
				else nowl=min(nowl,mn[f1]),nex[mx[f1]].pb(mn[f2]);
			}
		}
		int ans=INF;
		for(int i=p;i>=lim;--i){
			nowl=min(nowl,i);
			ans=min(ans,x[i]-x[nowl]);
			for(auto &v:nex[i]){
				nowl=min(nowl,v);
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
