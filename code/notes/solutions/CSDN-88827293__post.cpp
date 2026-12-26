#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=1e5+10;
int n,len,rt;
char s[maxn],t[maxn];
int par[maxn];
int head[26],last[26];
int ch[maxn][26];
void add(int x)
{
    par[++rt]=last[x];
    if(!last[x])head[x]=rt;
    for(int i=0;i<26;i++)
      for(int j=last[i];j&&!ch[j][x];j=par[j])
         ch[j][x]=rt;
//共用多个节点 在每个子序列的结尾后续一个 枚举上一个串的结尾的节点是哪个
//复杂度应该为 所有本质不同的子序列长度之和 毕竟是在每个后面续字符构成新序列和新的ch关系
    last[x]=rt;
}
bool find(char s[])
{
	int rt,len=strlen(s);
	for(int i=0;i<len;++i)
	{
		int x=s[i]-'a';
		if(!i)rt=head[x];
		else rt=ch[rt][x];
		if(!rt)return 0;
	}
	return 1;
}
//模式串s n个串t 判断t是不是s的子序列
int main()
{
	scanf("%s",s);
	len=strlen(s);
	for(int i=0;i<len;++i)
	{
		int x=s[i]-'a';
		add(x);
	}
	scanf("%d",&n);
	for(int i=0;i<n;++i)
	{
		scanf("%s",t);
		puts(find(t)?"YES":"NO");
	}
	return 0;
}
