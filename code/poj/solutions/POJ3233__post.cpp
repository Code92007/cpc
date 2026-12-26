#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=32;
int mod;
struct Matrix
{
	ll a[65][65];
	int r;
	Matrix():r(64){
		memset(a,0,sizeof a);
	}
	Matrix(int n):r(n)//考虑0次的单位矩阵
	{
		for(int i=0;i<n;++i)
		{
			for(int j=0;j<n;++j)
			{
				a[i][j]=0;
			}
		}
	}
	Matrix operator*(const Matrix &b)const
	{
		Matrix tmp(r);
		for(int i=0;i<r;++i)
		{
			for(int j=0;j<r;++j)
			{
				for(int k=0;k<r;++k)
				{
					tmp.a[i][j]+=(a[i][k]*b.a[k][j])%mod;
					if(tmp.a[i][j]>=mod)tmp.a[i][j]%=mod;
				}
			}
		}
		return tmp;
	}
};
Matrix modpow(Matrix x,ll n)
{
	Matrix p(x.r);
	for(int i=0;i<p.r;++i)p.a[i][i]=1;
	while(n)
	{
		if(n&1)p=p*x;
		x=x*x,n/=2;
	}
	return p;
}
int n,m,k;
int a[maxn][maxn];
int main()
{
	scanf("%d%d%d",&n,&k,&mod);
	Matrix b(2*n);
	for(int i=0;i<n;++i)
	{
		for(int j=0;j<n;++j)
		{
		 scanf("%d",&a[i][j]);
		 b.a[i][j]=a[i][j];
	    }
	    b.a[n+i][i]=b.a[n+i][n+i]=1;
	}
	b=modpow(b,k+1);
	for(int i=0;i<n;++i)
	{
		for(int j=0;j<n;++j)
		{
			int res=b.a[i+n][j]%mod;
			if(i==j)res=(res-1+mod)%mod;
			printf("%d%c",res,j==n-1?'\n':' ');
		}
	}
	return 0;
}
