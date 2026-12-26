#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,ans;
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>n;
	for(int i=1;i<=n;i++)
		ans+=i*(n-i+1);
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		ans-=min(x,y)*(n-max(x,y)+1);
	}
	cout<<ans;
}
