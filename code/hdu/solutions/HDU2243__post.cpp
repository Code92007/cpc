#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
struct node
{
  int fail,Next[26];
  bool tag;
}trie[35];
char s[10];
int que[35];//建ac自动机的队列
int root,tot;//根的编号 节点编号
ull ans;
ll n,l;
struct Matrix
{
	ull a[62][62];
	int r;
	Matrix():r(61){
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
					tmp.a[i][j]+=a[i][k]*b.a[k][j];
				}
			}
		}
		return tmp;
	}
}M;
Matrix p(1),q(2),N;
Matrix modpow(Matrix x,ll n)
{
	Matrix p(x.r);
	for(int i=0;i<p.r;++i)
	p.a[i][i]=1;
	while(n)
	{
		if(n&1)p=p*x;
		x=x*x,n/=2;
	}
	return p;
}
Matrix S(Matrix a,ll k)
{
	Matrix b(2*a.r);
	for(int i=0;i<a.r;++i)
	{
		for(int j=0;j<a.r;++j)
		{
		 b.a[i][j]=a.a[i][j];
	    }
	    b.a[a.r+i][i]=b.a[a.r+i][a.r+i]=1;
	}
	b=modpow(b,k+1);
	return b;
}
void init1()
{
	trie[0].tag=0;//向虚节点转移
	p.a[0][0]=26;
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
      if(trie[r].Next[s[i]-'a']==0)
	  {
	   trie[r].Next[s[i]-'a']=++tot;
	   trie[trie[r].Next[s[i]-'a']].tag=0;
      }
      r=trie[r].Next[s[i]-'a'];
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
    for(int i=0;i<26;i++)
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
void debug()
{
	for(int i=0;i<M.r;++i)
    {
    	for(int j=0;j<M.r;++j)
    	printf("%llu ",M.a[i][j]);
    	puts("");
    }
}
void buildMatrix()
{
	 M=Matrix(tot);
	 for(int i=1;i<=tot;++i)
	 {
	   //if(trie[i].tag) printf("%d ",i);
	   for(int j=0;j<26;++j)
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
    while(~scanf("%lld%lld",&n,&l))
    {
    init2();
    for(int i=0;i<n;i++)
    {
      scanf("%s",s);
      insert(root,s);
    }
    build(root);
    buildMatrix();
    //debug();
	N=S(M,l);
    for(int i=0;i<tot;++i)
	ans+=N.a[tot][i];
    //printf("%llu\n",ans);
	q=S(p,l);//26+26^2+...+26^k 左下角为答案
    ans=q.a[1][0]-ans;//两个左上角-I的抵消 就都不减了
    printf("%llu\n",ans);
    }
    return 0;
}
