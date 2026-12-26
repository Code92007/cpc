#include "bits/stdc++.h"
using namespace std;
template<typename T1,typename T2> istream &operator>>(istream &cin,pair<T1,T2> &a) { return cin>>a.first>>a.second; }
template<typename T1> istream &operator>>(istream &cin,vector<T1> &a) { for (auto &x:a) cin>>x; return cin; }
template<typename T1> istream &operator>>(istream &cin,valarray<T1> &a) { for (auto &x:a) cin>>x; return cin; }
template<typename T1,typename T2> ostream &operator<<(ostream &cout,const pair<T1,T2> &a) { return cout<<a.first<<' '<<a.second; }
template<typename T1,typename T2> ostream &operator<<(ostream &cout,const vector<pair<T1,T2>> &a) { for (auto &x:a) cout<<x<<'\n'; return cout; }
template<typename T1> ostream &operator<<(ostream &cout,const vector<T1> &a) { int n=a.size(); if (!n) return cout; cout<<a[0]; for (int i=1; i<n; i++) cout<<' '<<a[i]; return cout; }
template<typename T1,typename T2> bool cmin(T1 &x,const T2 &y) { if (y<x) { x=y; return 1; } return 0; }
template<typename T1,typename T2> bool cmax(T1 &x,const T2 &y) { if (x<y) { x=y; return 1; } return 0; }
template<typename T1> vector<T1> range(T1 l,T1 r,T1 step=1) { assert(step>0); int n=(r-l+step-1)/step,i; vector<T1> res(n); for (i=0; i<n; i++) res[i]=l+step*i; return res; }
template<typename T1> basic_string<T1> operator*(const basic_string<T1> &s,int m) { auto r=s; m*=s.size(); r.resize(m); for (int i=s.size(); i<m; i++) r[i]=r[i-s.size()]; return r; }
#if !defined(ONLINE_JUDGE)&&defined(LOCAL)
#include "my_header\debug.h"
#else
#define dbg(...) ;
#define dbgn(...) ;
#endif
typedef unsigned int ui;
typedef double db;
typedef long long ll;
#define all(x) (x).begin(),(x).end()
// template<typename T1,typename T2> void inc(T1 &x,const T2 &y) { if ((x+=y)>=p) x-=p; }
// template<typename T1,typename T2> void dec(T1 &x,const T2 &y) { if ((x+=p-y)>=p) x-=p; }
namespace HLD
{
	const int N=2e5+2;
	vector<int> e[N];
	int dfn[N],nfd[N],dep[N],f[N],siz[N],hc[N],top[N];
	int id;
	void dfs1(int u)
	{
		siz[u]=1;
		for (int v:e[u]) if (v!=f[u])
		{
			dep[v]=dep[f[v]=u]+1;
			dfs1(v);
			siz[u]+=siz[v];
			if (siz[v]>siz[hc[u]]) hc[u]=v;
		}
	}
	void dfs2(int u)
	{
		dfn[u]=++id;
		nfd[id]=u;
		if (hc[u])
		{
			top[hc[u]]=top[u];
			dfs2(hc[u]);
			for (int v:e[u]) if (v!=hc[u]&&v!=f[u]) dfs2(top[v]=v);
		}
	}
	int lca(int u,int v)
	{
		while (top[u]!=top[v])
		{
			if (dep[top[u]]<dep[top[v]]) swap(u,v);
			u=f[top[u]];
		}
		if (dep[u]>dep[v]) swap(u,v);
		return u;
	}
	int dis(int u,int v)
	{
		return dep[u]+dep[v]-(dep[lca(u,v)]<<1);
	}
	void init(int n)
	{
		for (int i=1; i<=n; i++)
		{
			e[i].clear();
			f[i]=hc[i]=0;
		}
		id=0;
	}
	void fun(int root)
	{
		dep[root]=1; dfs1(root); dfs2(top[root]=root);
	}
	vector<pair<int,int>> get_path(int u,int v)//u->v，注意可能出现 [r>l]（表示反过来走）
	{
		//cerr<<"path from "<<u<<" to "<<v<<": ";
		vector<pair<int,int>> v1,v2;
		while (top[u]!=top[v])
		{
			if (dep[top[u]]>dep[top[v]]) v1.push_back({dfn[u],dfn[top[u]]}),u=f[top[u]];
			else v2.push_back({dfn[top[v]],dfn[v]}),v=f[top[v]];
		}
		v1.reserve(v1.size()+v2.size()+1);
		v1.push_back({dfn[u],dfn[v]});
		reverse(v2.begin(),v2.end());
		for (auto v:v2) v1.push_back(v);
		//for (auto [x,y]:v1) cerr<<"["<<x<<','<<y<<"] ";cerr<<endl;
		return v1;
	}
}
using HLD::lca,HLD::dis,HLD::dfn,HLD::nfd,HLD::dep,HLD::f,HLD::siz,HLD::get_path;
using HLD::fun,HLD::init;//5e5
const int N=2e5+5;
vector<int> e[N*7];
int in[N*4],out[N*4],deg[N*7],ans[N];
int id,z,y,ver;
void add(int u,int v)
{
	// cerr<<u<<' '<<v<<endl;
	e[u].push_back(v);
	++deg[v];
}
void build(int x,int l,int r)
{
	if (l==r)
	{
		in[x]=out[x]=l;
		return;
	}
	int c=x*2,m=l+r>>1;
	build(c,l,m); build(c+1,m+1,r);
	in[x]=++id; out[x]=++id;
	add(in[x],in[c]);
	add(in[x],in[c+1]);
	add(out[c],out[x]);
	add(out[c+1],out[x]);
}
void addin(int x,int l,int r)
{
	if (z<=l&&r<=y)
	{
		add(ver,in[x]);
		return;
	}
	int c=x*2,m=l+r>>1;
	if (z<=m) addin(c,l,m);
	if (y>m) addin(c+1,m+1,r);
}
void addout(int x,int l,int r)
{
	if (z<=l&&r<=y)
	{
		add(out[x],ver);
		return;
	}
	int c=x*2,m=l+r>>1;
	if (z<=m) addout(c,l,m);
	if (y>m) addout(c+1,m+1,r);
}
int main()
{
	ios::sync_with_stdio(0); cin.tie(0);
	cout<<fixed<<setprecision(15);
	int n,m,i,j;
	cin>>n>>m;
	id=n;
	init(n);
	for (i=1; i<n; i++)
	{
		int u,v;
		cin>>u>>v;
		HLD::e[u].push_back(v);
		HLD::e[v].push_back(u);
	}
	fun(1);
	build(1,1,n);
	while (m--)
	{
		int t,a,b,c;
		cin>>t>>a>>b>>c;
		if (dis(a,b)!=dis(b,c)+dis(a,c))
		{
			cout<<-1<<endl;
			return 0;
		}
		auto v=get_path(a,b);
		ver=dfn[c];
		if (t==1)
		{
			for (auto [l,r]:v)
			{
				if (l>r) swap(l,r);
				if (l<=ver&&ver<=r)
				{
					z=l; y=ver-1;
					if (z<=y) addin(1,1,n);
					z=ver+1; y=r;
					if (z<=y) addin(1,1,n);
					continue;
				}
				z=l; y=r;
				addin(1,1,n);
			}
		}
		else
		{
			for (auto [l,r]:v)
			{
				if (l>r) swap(l,r);
				if (l<=ver&&ver<=r)
				{
					z=l; y=ver-1;
					if (z<=y) addout(1,1,n);
					z=ver+1; y=r;
					if (z<=y) addout(1,1,n);
					continue;
				}
				z=l; y=r;
				addout(1,1,n);
			}
		}
	}
	queue<int> q;
	for (i=1; i<=id; i++) if (!deg[i]) q.push(i);
	id=0;
	while (q.size())
	{
		int u=q.front(); q.pop();
		if (u<=n) ans[nfd[u]]=++id;
		for (int v:e[u]) if (!--deg[v]) q.push(v);
	}
	if (id!=n)
	{
		cout<<-1<<endl;
		return 0;
	}
	for (i=1; i<=n; i++) cout<<ans[i]<<" \n"[i==n];
}
