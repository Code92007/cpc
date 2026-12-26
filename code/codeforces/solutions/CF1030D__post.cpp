#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
ll n,m,k;
void solve(ll gcd)
{
    if(2*n*m%k)
	{
	 puts("NO");
	 return;
    }
    puts("YES");
	puts("0 0");//固定原点
	if(2*n%k==0)printf("%I64d %I64d\n%I64d %I64d\n",2*n/k,(ll)0,(ll)0,m);
	else if(2*m%k==0)printf("%I64d %I64d\n%I64d %I64d\n",n,(ll)0,(ll)0,2*m/k);
	else printf("%I64d %I64d\n%I64d %I64d\n",2*n/gcd,(ll)0,(ll)0,m/(k/gcd));
}
int main()
{
	scanf("%I64d%I64d%I64d",&n,&m,&k);
	solve(__gcd(2*n,k));
	return 0;
}
