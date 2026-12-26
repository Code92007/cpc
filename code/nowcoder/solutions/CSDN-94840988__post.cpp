#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
const int N=1e5+10;
int n,m,a[N],b[N];
int op[N],l[N],r[N];
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i)
	{
		scanf("%d%d%d",&op[i],&l[i],&r[i]);
		if(op[i]==1)a[l[i]]++,a[r[i]+1]--;
		else b[r[i]]++,b[l[i]-1]--;
	}
	for(int i=m;i>=1;--i)
	{
		b[i]=(1ll*b[i]+b[i+1])%mod;
		if(!b[i])continue;
		if(op[i]==1)(a[l[i]]+=b[i])%=mod,(a[r[i]+1]+=mod-b[i])%=mod;
		else (b[r[i]]+=b[i])%=mod,(b[l[i]-1]+=mod-b[i])%=mod;
	}
	for(int i=1;i<=n;++i)
	{
		(a[i]+=a[i-1])%=mod;
		printf("%d%c",a[i]," \n"[i==n]);
	}
	return 0;
}
