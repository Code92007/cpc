#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,m;
ll t,a[N];
char s[N];
ll cal(char x){
	return 1<<(x-'a');
}
int main(){
	scanf("%d%lld",&n,&t);
	scanf("%s",s+1);
	t-=cal(s[n]);
	t+=cal(s[n-1]);
	m=n-2;
	for(int i=1;i<=m;++i){
		a[i]=cal(s[i]);
	}
	sort(a+1,a+m+1,greater<ll>());
	for(int i=1;i<=m;++i){
		if(t>=0)t-=a[i];
		else t+=a[i];
	}
	puts(!t?"Yes":"No");
	return 0;
}
