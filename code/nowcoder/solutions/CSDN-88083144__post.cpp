#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
const int maxn=(1<<20)+10;
const int MOD=1e9+7;
const int inv2=(MOD+1)/2;//2*inv2===1 mod(MOD)
int n,N;
int a[maxn],b[maxn],c[maxn];
ll ans;
bool ok[75];
int prime[25],cnt;
void init()
{
	for(int i=2;i<72;++i)
	{
		if(!ok[i])prime[cnt++]=i;
		for(int j=0;j<cnt;++j)
		{
			int k=i*prime[j];
			if(k>72)break;
			ok[k]=1;
			if(i%prime[j]==0)break;
		}
	}
	N=(1<<cnt);
}
void FWT_xor(int *a,int opt)
{
    for(int i=1;i<N;i<<=1)
        for(int p=i<<1,j=0;j<N;j+=p)
            for(int k=0;k<i;++k)
            {
                int X=a[j+k],Y=a[i+j+k];
                a[j+k]=(X+Y)%MOD;a[i+j+k]=(X+MOD-Y)%MOD;
                if(opt==-1)a[j+k]=1ll*a[j+k]*inv2%MOD,a[i+j+k]=1ll*a[i+j+k]*inv2%MOD;
            }
}
void solve(int q[],int n)
{
	for(int i=0;i<n;++i)
	{
		ll v;
	    scanf("%lld",&v);
		int mask=0;
		for(int j=0;j<cnt;++j)
		{
			if(v%prime[j]==0)
			{
				mask|=(1<<j);
				while(v%prime[j]==0)
				v/=prime[j];
			}
		}
		q[mask]++;
	}
	FWT_xor(q,1);
}
int main()
{
	init();
	scanf("%d",&n);
	solve(a,n);solve(b,n);solve(c,n);
	for(int i=0;i<N;++i)
    a[i]=1LL*a[i]*b[i]%MOD*c[i]%MOD;
	FWT_xor(a,-1);
	for(int i=0;i<N;++i)
	{
		ll z=1;
		for(int j=0;j<cnt;++j)
		{
			if(i>>j&1)z*=prime[j];
			if(z>=MOD)z%=MOD;
		}
		ans+=z*a[i]%MOD;
		if(ans>=MOD)ans%=MOD;
	}
	printf("%lld\n",ans);
	return 0;
}
