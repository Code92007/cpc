#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=55,M=305,S=M*M,K=1e7+10;
int t,n,m,par[N],x[S],cnt,q[K];
int p,k,a,b,c;
ll ans;
struct edge{
	int u,v,w;
	void rd(){
		sci(u),sci(v),sci(w);
	}
}e[M];
int find(int x){
	return par[x]==x?x:par[x]=find(par[x]);
}
int main(){
	sci(n),sci(m);
	rep(i,1,m)e[i].rd();
	x[cnt++]=0;
	rep(i,1,m){
		rep(j,i,m){
			x[cnt++]=(e[i].w+e[j].w+1)/2;
		}
	}
	sort(x,x+cnt);
	scanf("%d%d%d%d%d",&p,&k,&a,&b,&c);
	rep(i,0,p-1){
		sci(q[i]);
	}
	rep(i,p,k-1){
		q[i]=(1ll*q[i-1]*a+b)%c;
	}
	sort(q,q+k);
	int now=-1;
	ll coef=0,sum=0;
	rep(i,0,k-1){
		int las=now;
		while(now+1<cnt && x[now+1]<=q[i]){
			now++;
		}
		//printf("i:%d q:%d las:%d now:%d\n",i,q[i],las,now);
		if(las<now){
			coef=sum=0;
			rep(j,1,n)par[j]=j;
			sort(e+1,e+m+1,[&](edge &u,edge &v){
				int w1=abs(u.w-x[now]),w2=abs(v.w-x[now]);
				if(w1^w2)return w1<w2;
				else return u.w>v.w; // w1=w2时 在x[now]处贡献相同 但是选大的w coef更小 一次函数y=kx+b x增至q[i]时 k减小 y减小
			});
			rep(j,1,m){
				int u=find(e[j].u),v=find(e[j].v);
				if(u==v)continue;
				par[v]=u;
				int w=e[j].w;
				//w>x[now] +w-x[now]
				//w<=x[now] +x[now]-w
				//printf("i:%d j:%d u:%d v:%d w:%d\n",i,j,u,v,w);
				if(w>x[now]){//q[i]介于x[now]与x[now+1]间 有多少个比x[now]大的，就是有多少个比q[i]大的，所以这么求coef
					coef--;
					sum+=w;
				}
				else{
					coef++;
					sum-=w;
				}
			}
		}
		//printf("i:%d q:%d coef:%lld sum:%lld add:%lld\n",i,q[i],coef,sum,coef*q[i]+sum);
		ans^=coef*q[i]+sum;
	}
	ptlle(ans);
	return 0;
}
