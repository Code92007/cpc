#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
const int N=3e5+10,INF=0x3f3f3f3f;
int t,n,k,a[N],x[N],l[N],r[N],w[N],cnt[N],val[N],sum[N];
vector<int>add[N],del[N];
multiset<int>q;
void sol(){
	int c=0;
	sci(n),sci(k);
	x[c++]=-INF;
	rep(i,1,n){
		sci(a[i]);
		x[c++]=a[i];
	}
	rep(i,1,k){
		scanf("%d%d%d",&l[i],&r[i],&w[i]);
		x[c++]=l[i];
		x[c++]=r[i];
	}
	sort(x,x+c);
	c=unique(x,x+c)-x;
	rep(i,0,c){
		add[i].clear();
		del[i].clear();
		cnt[i]=0;
	}
	rep(i,1,k){
		l[i]=lower_bound(x,x+c,l[i])-x;
		r[i]=lower_bound(x,x+c,r[i])-x;
		add[l[i]].pb(i);
		del[r[i]].pb(i);
	}
	q.clear();
	rep(i,1,n){
		a[i]=lower_bound(x,x+c,a[i])-x;
		cnt[a[i]]++;
	}
	rep(i,0,c){
		sum[i]=cnt[i];
		if(i)sum[i]+=sum[i-1];
	}
	int ans=0;
	rep(i,1,c-1){
		for(auto &id:add[i]){
			int ori=sum[r[id]]-sum[i-1];
			val[id]=ori-w[id]+ans;
			//printf("i:%d id:%d ori:%d val:%d ans:%d\n",i,id,ori,val[id],ans);
			q.insert(val[id]);
		}
		rep(j,1,cnt[i]){
			if(!q.empty()){
				int y=*q.begin();
				if(y<=ans)break;
				//printf("i:%d j:%d\n",i,j);
				ans++;
			}
			else{
				ans++;
			}
		}
		for(auto &id:del[i]){
			q.erase(q.find(val[id]));
		}
	}
	printf("%d\n",ans);
}
int main(){
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
