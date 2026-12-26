#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+10,M=1e6+10;
int t,n,a[N];
int stk[N],c,lbe[N],rb[N],ls[N],rs[N];
vector<int>fac[M],pos[M];
int main(){
	for(int i=1;i<M;++i){
		for(int j=i;j<M;j+=i){
			fac[j].push_back(i);
		}
	}
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		a[0]=M;
		stk[c=1]=0;
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			pos[a[i]].push_back(i);
			while(c && a[stk[c]]<a[i]){
				c--;
			}
			lbe[i]=stk[c];
			stk[++c]=i;
		}
		a[n+1]=M;
		stk[c=1]=n+1;
		for(int i=n;i>=1;--i){
			while(c && a[stk[c]]<=a[i]){
				c--;
			}
			rb[i]=stk[c];
			stk[++c]=i;
		}
		a[0]=0;
		stk[c=1]=0;
		for(int i=1;i<=n;++i){
			while(c && a[stk[c]]>=a[i]){
				c--;
			}
			ls[i]=stk[c];
			stk[++c]=i;
		}
		a[n+1]=0;
		stk[c=1]=n+1;
		for(int i=n;i>=1;--i){
			while(c && a[stk[c]]>=a[i]){
				c--;
			}
			rs[i]=stk[c];
			stk[++c]=i;
		}
		ll ans=0;
		for(int i=1;i<=n;++i){
			for(auto &d:fac[a[i]]){
				auto &b=pos[d];
				if(!b.size())continue;
				int y=lower_bound(b.begin(),b.end(),i)-b.begin();
				if(y==b.end()-b.begin()){
					if(lbe[i]<b[y-1] && rs[b[y-1]]>i)ans+=1ll*(b[y-1]-max(lbe[i],ls[b[y-1]]))*(min(rb[i],rs[b[y-1]])-i);
					continue;
				}
				if(b[y]==i){
					ans+=1ll*(i-max(lbe[i],ls[i]))*(min(rb[i],rs[i])-i);
					continue;
				}
				if(y==0){
					if(ls[b[y]]<i && rb[i]>b[y])ans+=1ll*(i-max(lbe[i],ls[b[y]]))*(min(rb[i],rs[b[y]])-b[y]);
					continue;
				}
				if(lbe[i]<b[y-1] && rs[b[y-1]]>i)ans+=1ll*(b[y-1]-max(lbe[i],ls[b[y-1]]))*(min(rb[i],rs[b[y-1]])-i);
				if(ls[b[y]]<i && rb[i]>b[y])ans+=1ll*(i-max(b[y-1],max(lbe[i],ls[b[y]])))*(min(rb[i],rs[b[y]])-b[y]);
			}
		}
		printf("%lld\n",ans);
		for(int i=1;i<=n;++i){
			pos[a[i]].clear();
		}
	}
	return 0;
}
