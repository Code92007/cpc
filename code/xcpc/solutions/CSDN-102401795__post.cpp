#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
#define Q 5005
#define N 410005
#define M 200005
int T,ans[Q],head[N];
int sum,len,sz[N],to[N];
char tmp[M];
struct SuffixArray
{
	#define N 410005
	#define M 200005
	char s[N],t[M];
	int n,m;
	int *x,*y,X[N],Y[N],c[N],sa[N];
	/*int height[N],Rank[N];
	void clear()
	{
	    memset(X,0,sizeof(X));memset(Y,0,sizeof(Y));memset(c,0,sizeof(c));
	    memset(sa,0,sizeof(sa));memset(height,0,sizeof(height));memset(Rank,0,sizeof(Rank));
	}*/
	void init()
	{
		scanf("%d",&T);
    	        scanf("%s",tmp);
		for(int i=1;i<=T;++i)
		{
			scanf("%s",s+sum);
			sz[i]=len=strlen(s+sum);
			head[i]=sum;
			to[head[i]]=i;
			strcat(s,"{");
			sum+=len+1;
		}
		sz[0]=len=strlen(tmp);
		head[0]=sum;
		strcat(s,tmp);
		sum+=len;
		n=sum;
		//printf("s:%s\n",s);
		//for(int i=0;i<=T;++i)
		//printf("head[%d]:%d\n",i,head[i]);
	}
	void get_sa(int _m=30)//_m为字符集大小
	{
	    m=_m;
	    x=X,y=Y;
	    for (int i=0;i<m;++i) c[i]=0;
	    for (int i=0;i<n;++i) x[i]=s[i]-'a',++c[x[i]];
	    for (int i=0;i<m;++i) c[i]+=c[i-1];
	    for (int i=n-1;i>=0;--i) sa[--c[x[i]]]=i;

	    for (int k=1;k<=n;k<<=1)
	    {
	        int p=0;
	        for (int i=n-k;i<n;++i) y[p++]=i;
	        for (int i=0;i<n;++i) if (sa[i]>=k) y[p++]=sa[i]-k;

	        for (int i=0;i<m;++i) c[i]=0;
	        for (int i=0;i<n;++i) ++c[x[y[i]]];
	        for (int i=0;i<m;++i) c[i]+=c[i-1];
	        for (int i=n-1;i>=0;--i) sa[--c[x[y[i]]]]=y[i];

	        swap(x,y);
	        p=1;x[sa[0]]=0;
	        for (int i=1;i<n;++i)
	            x[sa[i]]=y[sa[i-1]]==y[sa[i]]&&((sa[i-1]+k<n?y[sa[i-1]+k]:-1)==(sa[i]+k<n?y[sa[i]+k]:-1))?p-1:p++;
	        if (p>n) break;
	        m=p;
	    }
	}
	/*
	void get_height()
	{
	    for (int i=0;i<n;++i) Rank[sa[i]]=i;
	    int k=0;height[0]=0;
	    for (int i=0;i<n;++i)
	    {
	        if (!Rank[i]) continue;
	        if (k) --k;
	        int j=sa[Rank[i]-1];
	        while (i+k<n&&j+k<n&&s[i+k]==s[j+k]) ++k;
	        height[Rank[i]]=k;
	    }
	}*/
	//Rank[i]:下标位置在i的后缀的排名
	//sa[i]:后缀排名第i的下标位置
	//Rank和sa互为反函数 范围均在[0,n-1]
	//height[i]:排名第i和排名第i-1的LCP长度
	/*void PR()
	{
		string p(s);
		for(int i=0;i<n;++i)
		printf("Rank[%d]:%d\n",i,Rank[i]);
		for(int i=0;i<n;++i)
		{
		 	printf("sa[%d]:%d ",i,sa[i]);
		 	cout<<p.substr(sa[i])<<endl;
		}
		for(int i=0;i<n;++i)
		printf("height[%d]:%d\n",i,height[i]);
	}*/
	void solve()
	{
		int mn=0x3f3f3f3f;
		for(int i=n-1;i>=0;--i)
		{
			if(sa[i]>=head[0])mn=min(mn,sa[i]);
			int id=to[sa[i]];
			if(id)
			{
				if(mn+sz[id]-1>=sum)ans[id]=-1;
				else ans[id]=mn-head[0];
			}
		}
		for(int i=1;i<=T;++i)
		printf("%d\n",ans[i]);
	}
}sa;

int main()
{
    //sa.clear();
    sa.init();
    sa.get_sa(30);
    //sa.get_height();
    //sa.PR();
    sa.solve();
    return 0;
}
