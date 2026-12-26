#include <iostream>
#include <algorithm>
#include <cstring>
#include <string.h>
#include <cstdio>
#include <cmath>
#include <set>
#include <vector>
#include <stack>
#include <queue>
#include <map>
const double INF=0x3f3f3f3f;
const int maxn=1e5+10;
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
char tmp[9];
int sudoku[9][9];
bool square[9][10];//第i个3*3块,数j是否已经出现
bool checkrow[9][10];//第i行,数j是否已经出现
bool checkcol[9][10];//第i列,数j是否已经出现
bool isdone;//是否搜到一个可行解
void init()
{
	mem(checkrow,0);
	mem(checkcol,0);
	mem(square,0);
	isdone=0;
}
void dfs(int i,int j)//当前判sodaku[i][j]是否合法
{
	if(i==9)
	{
		isdone=1;//搜到一个答案
		rep(i,0,8)
		{
			rep(j,0,8)
			{
			    printf("%d",sudoku[i][j]);
			}
			puts("");
		}
		return;
	}
	if(isdone)return;//已经搜到一个可行解了,把剩下的剪枝
	if(sudoku[i][j])//这里已经置入一个数了
	{
		if(j==8)dfs(i+1,0);//搜到行末了，新开一行
		else dfs(i,j+1);
	}
	else
	{
		rep(v,1,9)
		{
			int k=i/3*3+j/3;//第k块
			if(!checkrow[i][v]&&!checkcol[j][v]&&!square[k][v])//o(1)查重的操作
			{
				//先试试，v能不能行
				sudoku[i][j]=v;
				checkrow[i][v]=1;
				checkcol[j][v]=1;
				square[k][v]=1;
				//向后续搜索
				if(j==8)dfs(i+1,0);
				else dfs(i,j+1);
				//能运行到这句，说明不行，改回来
				sudoku[i][j]=0;
				checkrow[i][v]=0;
				checkcol[j][v]=0;
				square[k][v]=0;
			}
		}
	}
}
int main()
{
	int t;
	sci(t);
	while(t--)
	{
		init();
		rep(i,0,8)
		{
			scanf("%s",tmp);
			rep(j,0,8)
			{
				int v=tmp[j]-'0';
				sudoku[i][j]=v;
				if(v)
				{
					int k=i/3*3+j/3;//第k块
					checkrow[i][v]=1;//i行出现过v
					checkcol[j][v]=1;//j列出现过v
					square[k][v]=1;//k块出现过v
				}
			}
		}
		dfs(0,0);
	}
    return 0;
}
