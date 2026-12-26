#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e4+10;
int n,a[N],b[N];
void cdq(int l,int r)
{
	if(r-l<=1)return;
	int mid=(l+r+1)>>1;//保证前半边不少于后半边
	//0 2 4 1 3
	for(int i=l;i<r;i++)
	b[i]=a[i];
	int now=l;
	for(int i=l;i<r;i+=2)
	a[now++]=b[i];
	for(int i=l+1;i<r;i+=2)
	a[now++]=b[i];
	cdq(l,mid);cdq(mid,r);
}
int main()
{
	while(~scanf("%d",&n)&&n)
	{
		for(int i=0;i<n;++i)
		a[i]=i;
		cdq(0,n);
		printf("%d:",n);
		for(int i=0;i<n;++i)
		printf(" %d",a[i]);
		puts("");
	}
	return 0;
}
