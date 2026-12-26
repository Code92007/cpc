#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
#include<algorithm>
using namespace std;
const int maxn=1e5+10;
int n,a[maxn],b[maxn];
bool solve()
{
	sort(a+1,a+n);
	sort(b+1,b+n);
	for(int i=0;i<n;++i)
	if(a[i]!=b[i])return 0;
	return 1;
}
int main()
{
    scanf("%d",&n);
    for(int i=0;i<n;++i)scanf("%d",&a[i]);
    for(int i=n;i>=1;--i)a[i]=a[i]-a[i-1];//倒序构造差分数组 an到a1
    for(int i=0;i<n;++i)scanf("%d",&b[i]);
    for(int i=n;i>=1;--i)b[i]=b[i]-b[i-1];
    if(solve())puts("Yes");
    else puts("No");
	return 0;
}
