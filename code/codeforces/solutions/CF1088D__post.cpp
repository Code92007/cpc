#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <set>
#include <map>
#include <vector>
#include <stack>
#include <queue>
#include <functional>
const int INF=0x3f3f3f3f;
const int maxn=2e4+10;
const int mod=1e9+7;
const int MOD=998244353;
const double eps=1e-7;
typedef long long ll;
#define vi vector<int>
#define si set<int>
#define pii pair<int,int>
#define pi acos(-1.0)
#define pb push_back
#define mp make_pair
#define lowbit(x) (x&(-x))
#define sci(x) scanf("%d",&(x))
#define scll(x) scanf("%lld",&(x))
#define sclf(x) scanf("%lf",&(x))
#define pri(x) printf("%d",(x))
#define rep(i,j,k) for(int i=j;i<=k;++i)
#define per(i,j,k) for(int i=j;i>=k;--i)
#define mem(a,b) memset(a,b,sizeof(a))
using namespace std;
int a[50],b[50],op,now1,now2;
void check(int pos)
{
	int tmp=1<<pos,op1,op2;
	if(op==0)
	{
		printf("? %d %d\n",now1^tmp,now2);//判断00 11
		fflush(stdout);
		scanf("%d",&op1);
		if(op1==1)a[pos]=b[pos]=0;
		else a[pos]=b[pos]=1;
		now1^=(a[pos]<<pos);now2^=(b[pos]<<pos);
		return;
	}
	printf("? %d %d\n",now1^tmp,now2^tmp);//00 01 10 11
	fflush(stdout);
	scanf("%d",&op1);
	if(op==1)//不可能是01
	{
		if(op1==1)//不可能是10
		{
		printf("? %d %d\n",now1^tmp,now2);//00 11
	        fflush(stdout);
	        scanf("%d",&op2);
	        if(op2==-1)a[pos]=b[pos]=1;
	        else a[pos]=b[pos]=0;
	        now1^=(a[pos]<<pos);now2^=(b[pos]<<pos);
		}
		else//本大于,因最高位而翻转
		{
                a[pos]=1,b[pos]=0;
	        now1^=(a[pos]<<pos);now2^=(b[pos]<<pos);
	        printf("? %d %d\n",now1,now2);
	        fflush(stdout);
	        scanf("%d",&op);
		}
	}
	else//不可能是10
	{
		if(op1==-1)//不可能是01
		{
		printf("? %d %d\n",now1^tmp,now2);//00 11
	        fflush(stdout);
	        scanf("%d",&op2);
	        if(op2==1)a[pos]=b[pos]=0;
	        else a[pos]=b[pos]=1;
	        now1^=(a[pos]<<pos);now2^=(b[pos]<<pos);
		}
		else
		{
			a[pos]=0,b[pos]=1;
			now1^=(a[pos]<<pos);now2^=(b[pos]<<pos);
			printf("? %d %d\n",now1,now2);
			fflush(stdout);
	                scanf("%d",&op);
		}
	}
}
int main()
{
   printf("? %d %d\n",now1,now2);
   fflush(stdout);
   scanf("%d",&op);
   for(int i=29;i>=0;--i)
   {
   	check(i);
   }
   printf("! %d %d\n",now1,now2);
   fflush(stdout);
   return 0;
}
