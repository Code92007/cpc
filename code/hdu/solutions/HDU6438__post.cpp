#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<cmath>
#include<map>
using namespace std;
typedef long long ll;
const int maxn=1e5+10;
int T,n,a[maxn],cnt;
ll ans;
map<int,int>sell;
priority_queue<int,vector<int>,greater<int> >q;
void init()
{
	ans=cnt=0;
	sell.clear();
	while(!q.empty())q.pop();
}
int main()
{
	scanf("%d",&T);
	while(T--)
	{
		scanf("%d",&n);
		init();
		for(int i=0;i<n;++i)
		{
		 scanf("%d",&a[i]);
		 if(!q.empty()&&q.top()<a[i])
		 {
		 	int x=q.top();q.pop();
		 	ans+=a[i]-x,cnt++;
		 	q.push(a[i]);
		 	//卖一次获利，卖了之后立刻买入，等以后可能的获利
		 	sell[a[i]]++;
			//但此刻卖过一次 之后再卖可以抵消这次的次数
			if(sell[x])sell[x]--,cnt--;
			//第一个值只能被买一次;但后面的值可以被买一次，还可以当一次跳板(实质是卖一次)，故可以买两次
			//这里恰好与q.empty()对应
		 }
		 q.push(a[i]);//每个值都可以被买一次
	    }
	    printf("%lld %d\n",ans,cnt*2);
	}
	return 0;
}
