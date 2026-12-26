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
const double INF=0x3f3f3f3f;
const int maxn=370005;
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
int jc[10],Hash[maxn],ans[10],endv;
int dx[]={1,0,-1,0},dy[]={0,1,0,-1};
int pre[maxn];
char res[maxn];
char query[105];
char dir[5]="uldr";//由逆操作，记录(x+dx,y+dy)的反方向
struct node
{
	int s[9];//记录每个位置的值
	int pos;//记录x的位置,也就是9的位置
	int v;//记录hash值
};
queue<node>q;
void init()
{
	jc[0]=1;
	rep(i,1,9)jc[i]=i*jc[i-1];
}
int cantor(int s[])
{
   int sum=0,len=9;
   rep(i,0,len-1)
   {
   	int num=0;
   	rep(j,i+1,len-1)
   	{
   		if(s[i]>s[j])num++;//后面有多少个数比s[i]小
   	}
   	sum+=num*jc[len-1-i];
   }
   return sum;
}
bool check(int x,int y)
{
	if(x>=0&&x<=2&&y>=0&&y<=2)return 1;
	return 0;
}
void bfs()
{
	node tmp,now;
	rep(i,0,8)tmp.s[i]=i+1;
	tmp.pos=8;
	tmp.v=cantor(tmp.s);
	endv=tmp.v;
	q.push(tmp);
	while(!q.empty())
	{
		tmp=q.front();
		q.pop();
		int x=tmp.pos/3,y=tmp.pos%3;
		rep(i,0,3)
		{
			int xx=x+dx[i],yy=y+dy[i];
			if(check(xx,yy))
			{
				now=tmp;
				now.pos=xx*3+yy;
				//把(x,y)和(xx,yy)互换
				now.s[tmp.pos]=now.s[now.pos];//将原x处置现x数
				now.s[now.pos]=9;//将现x数置x
				now.v=cantor(now.s);
				if(!Hash[now.v])
				{
					Hash[now.v]=1;
					pre[now.v]=tmp.v;
					res[now.v]=dir[i];
					q.push(now);
				}
			}
		}
	}
}
int main()
{
   init();
   bfs();
   while(gets(query))
   {
   	 mem(ans,0);
   	 int len=strlen(query);
   	 int sum=0,cnt=0;
   	 rep(i,0,len-1)
   	 {
   	 	if(query[i]>='1'&&query[i]<='8')ans[cnt++]=query[i]-'0';
   	 	else if(query[i]=='x')ans[cnt++]=9;
   	 }
   	 int t=cantor(ans);
   	 if(Hash[t])
   	 {
   	 	for(int i=t;i!=endv;i=pre[i])
   	 	putchar(res[i]);
   	 	puts("");
   	 }
   	 else puts("unsolvable");
   }
   return 0;
}
