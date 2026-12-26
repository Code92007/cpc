#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
typedef long long ll;
int t,n,a[N],b[N],stk[N];
char s[N];
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%d%s",&n,s+1);
		int v=0,c=0;
		a[0]=b[0]=0;
		stk[++c]=0;
		vector<int>l(n+1,-1),r(n+1,n+1);
		for(int i=1;i<=n;++i){
			v+=(s[i]=='('?1:-1);
			a[i]=v;
			b[i]=a[i];
			while(c && a[stk[c]]>a[i]){
				r[stk[c]]=i;
				c--;
			}
			if(c)l[i]=stk[c];
			stk[++c]=i;
		}
		sort(b,b+n+1);
		ll ans=0;
		for(int i=0;i<=n;++i){
			ans+=1ll*i*b[i];
			ans-=1ll*(i-l[i])*(r[i]-i)*a[i];
			ans+=a[i];
		}
		printf("%lld\n",ans);
	}
	return 0;
}
