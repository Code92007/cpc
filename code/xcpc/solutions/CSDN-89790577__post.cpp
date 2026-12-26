#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
ll s,x;
ll solve()
{
	s-=x;//2*(a&b)
	if(s<0||s&1)return 0;//s<x或2*(a&b)是奇数显然无解
	s/=2;//a&b
	//某一位出现a&b==1且a^b==1显然无解 故应该有(a&b)&(a^b)==0成立
	if(s&x)return 0;//每一个a&b==0且a^b==1的位对答案贡献为2 这一位a==1,b==0或a==0,b==1
	ll ans=1;
	for(;x;x/=2)
	if(x&1)ans*=2;
	return s?ans:ans-2;
}
int main()
{
	scanf("%I64d%I64d",&s,&x);//s==a+b,x==a^b
	//s==x时,正整数解,必有解(0,s)和(s,0),故要减去这两个解
	//a+b=a^b+(a&b)*2
	printf("%I64d\n",solve());
	return 0;
}
