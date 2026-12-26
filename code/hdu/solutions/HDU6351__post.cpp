#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
typedef long long ll;
const int maxn=11;
int t,k;
char s[maxn];
int num[maxn];
int pos[maxn];
bool vis[maxn];
ll ans1,ans2,n;
//01234 原pos数组
//10342 某个全排列
//则i=pos[i]会找到环
//每个cnt的节点的环需要cnt-1次交换才能归位
bool check(int len)
{
	int res=0,cnt=0;;
	memset(vis,0,sizeof(vis));
	for(int i=0;i<len;++i)
	{
		if(vis[i])continue;
		while(!vis[i])
		{
			cnt++;
			vis[i]=1;
			i=pos[i];
		}
		res+=cnt-1;
		if(res>k)return 0;
		cnt=0;
	}
	return 1;
}
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		scanf("%s%d",s,&k);
		int len=strlen(s);
		n=0;
		for(int i=0;i<len;++i)
		{
			num[i]=s[i]-'0';
			n=n*10+num[i];
			pos[i]=i;
		}
		ans1=ans2=n;
		//注意全排列对下标全排列，不要对num[]全排列
		//num中有相同的元素不好处理 下标一定不会重复
		do
		{
			ll tmp=0;
			for(int i=0;i<len;++i)
			tmp=tmp*10+num[pos[i]];
			if(num[pos[0]]&&check(len))//无前导零且可行
			{
			 if(tmp<ans1)ans1=tmp;
			 if(tmp>ans2)ans2=tmp;
		    }
		}while(next_permutation(pos,pos+len));
		printf("%lld %lld\n",ans1,ans2);
	}
	return 0;
}
