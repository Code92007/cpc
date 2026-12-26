#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MP make_pair
mt19937 rnd(time(0));
const int MAXN=4e5+5;
const int lim=2e5;
ll a[MAXN],h[MAXN],n,lg[MAXN];
ll ans[MAXN];
struct node{int x,y;}s[20][MAXN];
node operator +(node x,node y){
	for(int i:{y.x,y.y})if(i&&i!=x.x&&i!=x.y){
		if(h[x.x]<h[i]){
			x.y=x.x;x.x=i;
		}else if(h[x.y]<h[i]) x.y=i;
	}
	return x;
}
node ask(int l,int r){
	int k=lg[r-l+1];
	return s[k][l]+s[k][r-(1<<k)+1];
}
void solve(){
	cin>>n;
	memset(ans,0,sizeof(ans));
	for(int i=1;i<=n;i++) cin>>h[i];
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<MAXN;i++) s[0][i]={0,0};
	for(int i=1;i<=n;i++) s[0][a[i]]=s[0][a[i]]+(node){i,0};
	for(int i=1;i<20;i++){
		for(int j=1;j+(1<<i)-1<MAXN;j++)
			s[i][j]=s[i-1][j]+s[i-1][j+(1<<i-1)];
	}
	for(int i=1;i<=lim;i++){
		auto val=[&](int x){return h[x]*((a[x]+i-1)/i);};
		int mx1=0,mx2=0;
		for(int l=1,r=i;l<=lim;l+=i,r+=i){
			auto it=ask(l,r);
//			cout<<"gp "<<it.x<<' '<<it.y<<endl;
			for(int j:{it.x,it.y}) if(j){
				if(val(j)>val(mx1)) mx2=mx1,mx1=j;
				else if(val(j)>val(mx2)) mx2=j;
			}
		}
//		cout<<i<<' '<<mx1<<' '<<mx2<<endl;
		ans[mx1]=max(ans[mx1],val(mx1)-val(mx2));
	}
	for(int i=1;i<=n;i++) cout<<ans[i]<<' ';cout<<endl;
}
int main(){
	ios::sync_with_stdio(false);
	for(int i=2;i<MAXN;i++) lg[i]=lg[i>>1]+1;
	int _;cin>>_;
	while(_--) solve();
}
