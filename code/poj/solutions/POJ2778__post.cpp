#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
typedef long long ll;
const int mod=100000;
struct node
{
  int fail,Next[4];
  bool tag;
}trie[105];
char s[105];
int que[105];//建ac自动机的队列
int root,tot;//根的编号 节点编号
map<char,int>id;
ll m,n,ans;
struct Matrix
{
	ll a[110][110];
	int r;
	Matrix():r(105){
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
}M;
Matrix modpow(Matrix x,ll n,ll mod)
{
	/*
	if(n==1)return x;
	Matrix p(x.r);
	p=modpow(x,n/2,mod);
	Matrix res(x.r);
	res=p*p;
	if(n&1)res=res*x;
	return res;*/
	Matrix p(x.r);
	for(int i=0;i<p.r;++i)p.a[i][i]=1;
	while(n)
	{
		if(n&1)p=p*x;
		x=x*x,n/=2;
	}
	return p;
}
void init1()
{
	id['A']=0,id['T']=1;
	id['C']=2,id['G']=3;
	trie[0].tag=0;//向虚节点转移
}
void init2()
{
	memset(trie,0,sizeof trie);//只刷一个,之后插入的时候再刷
	ans=tot=0;
	root=++tot;
}
void insert(int r,char *s)//(root,串),trie树插入
{
   int len=strlen(s);
   for(int i=0;i<len;i++)
   {
      if(trie[r].Next[id[s[i]]]==0)
	  {
	   trie[r].Next[id[s[i]]]=++tot;
	   trie[trie[r].Next[id[s[i]]]].tag=0;
      }
      r=trie[r].Next[id[s[i]]];
   }
   trie[r].tag=1;//是病毒的结尾
   //if(trie[r].tag)printf("%d\n",r);
}
void build(int r)//建ac自动机
{
  int head=0,tail=0;
  trie[r].fail=r;//root自己连自己
  que[tail++]=r;
  while(head<tail)
  {
    r=que[head++];
    if(trie[trie[r].fail].tag)trie[r].tag=1;//后缀的最后一个字母是病毒 那么自己也是 importance1
    for(int i=0;i<4;i++)
    {
      int ch=trie[r].Next[i],failp;
      if(ch)
      {
        que[tail++]=ch;
        for(failp=trie[r].fail;failp!=root&&trie[failp].Next[i]==0;failp=trie[failp].fail);//向前回跳
        if(trie[failp].Next[i]==0||trie[failp].Next[i]==ch)trie[ch].fail=failp;//接到根或者自己
		else trie[ch].fail=trie[failp].Next[i];//可以后接
      }
      else trie[r].Next[i]=trie[trie[r].fail].Next[i];//和fail续一个一模一样的后继 importance2
    }
  }
}
/*
void debug()
{
	for(int i=0;i<M.r;++i)
    {
    	for(int j=0;j<M.c;++j)
    	printf("%lld ",M.a[i][j]);
    	puts("");
    }
}*/
void buildMatrix()
{
	 M=Matrix(tot);
	 for(int i=1;i<=tot;++i)
	 {
	   //if(trie[i].tag) printf("%d ",i);
	   for(int j=0;j<4;++j)
	   {
	  	 if(!trie[i].tag&&!trie[trie[i].Next[j]].tag)
	  	 M.a[i-1][max(trie[i].Next[j]-1,0)]++;
	   }
	 }
	 //debug();
}
int main()
{
	init1();
    while(~scanf("%d%d",&m,&n))
    {
    init2();
    for(int i=0;i<m;i++)
    {
      scanf("%s",s);
      insert(root,s);
    }
    build(root);
    buildMatrix();
    M=modpow(M,n,mod);
    //debug();
    for(int i=0;i<tot;++i)
    {
    	ans+=M.a[0][i];
    	if(ans>=mod)ans%=mod;
    }
    printf("%lld\n",ans);
    }
    return 0;
}
