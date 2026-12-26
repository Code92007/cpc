#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
const int N=1e5+5;
int ans[N],cnt,ca;
namespace SA{
	char s[N];
	int n,m;
	int *x,*y,X[N],Y[N],c[N],sa[N],height[N],Rank[N];
	int dp[N][18],lg[N];
	void get_sa(int _m=30){
		m=_m;
	    x=X,y=Y;
	    for (int i=0;i<m;++i) c[i]=0;
	    for (int i=0;i<n;++i) x[i]=s[i]-'a',++c[x[i]];
	    for (int i=0;i<m;++i) c[i]+=c[i-1];
	    for (int i=n-1;i>=0;--i) sa[--c[x[i]]]=i;

	    for (int k=1;k<=n;k<<=1){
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
	void get_height(){
	    for (int i=0;i<n;++i) Rank[sa[i]]=i;
	    int k=0;height[0]=0;
	    for (int i=0;i<n;++i){
	        if (!Rank[i]) continue;
	        if (k) --k;
	        int j=sa[Rank[i]-1];
	        while (i+k<n&&j+k<n&&s[i+k]==s[j+k]) ++k;
	        height[Rank[i]]=k;
	    }
	}
	void get_Log(){
		lg[0]=-1;
		for(int i=1;i<N;++i){
			lg[i]=lg[i>>1]+1;
		}
	}
	void get_ST(){
		for(int i=0;i<n;++i){
			dp[i][0]=height[i];
		}
		for(int len=1;(1<<len)<=n;++len){
			for(int l=0;l+(1<<len)-1<n;++l){
				dp[l][len]=min(dp[l][len-1],dp[l+(1<<(len-1))][len-1]);
			}
		}
	}
	int rmq(int l,int r){
		int k=lg[r-l+1];
		return min(dp[l][k],dp[r-(1<<k)+1][k]);
	}
	int lcp(int l,int r){
		l=Rank[l],r=Rank[r];
		if(l==r)return n-sa[l];
		if(l>r)swap(l,r);
		return rmq(l+1,r);
	}
	//Rank[i]:下标位置在i的后缀的排名
	//sa[i]:后缀排名第i的下标位置
	//Rank和sa互为反函数 范围均在[0,n-1]
	//height[i]:排名第i和排名第i-1的LCP长度
	void PR(){
		string p(s);
		for(int i=0;i<n;++i)
		printf("Rank[%d]:%d\n",i,Rank[i]);
		for(int i=0;i<n;++i){
		 	printf("sa[%d]:%d ",i,sa[i]);
		 	cout<<p.substr(sa[i])<<endl;
		}
		for(int i=0;i<n;++i)
		printf("height[%d]:%d\n",i,height[i]);
	}
};

using namespace SA;
int main(){
	get_Log();
	while(~scanf("%s",s) && strcmp(s,"#")){
        n=strlen(s);
        get_sa();
        get_height();
        get_ST();
        //PR();
        int mx=1;
        ans[cnt=1]=1;
        for(int i=1;i<=n/2;++i){//枚举长度
        	for(int j=i;j<n;j+=i){
        		int x=lcp(j-i,j);
        		if(x<i)continue;//说明只出现了一次
        		int num=(i+x)/i;
        		if(x%i){
        			int off=i-x%i;//凑齐一个循环节
        			if(j-i-off>=0 && lcp(j-i-off,j-off)>=off){
        				num++;
        			}
        		}
        		if(num>mx){
        			mx=num;
        			ans[cnt=1]=i;//记录可行的长度
        		}
        		else if(num==mx){
        			if(i!=ans[cnt-1]){//长度去重
        				ans[++cnt]=i;
        			}
        		}
        	}
        }
        bool f=1;
        for(int i=0;i<n && f;++i){//增序枚举rank 字典序最小
        	for(int j=1;j<=cnt && f;++j){
        		int len=ans[j];
        		if(lcp(sa[i],sa[i]+len)>=(mx-1)*len){
        			printf("Case %d: ",++ca);
        			for(int k=1;k<=mx;++k){
        				for(int l=sa[i];l<sa[i]+len;++l){
        					putchar(s[l]);
        				}
        			}
        			puts("");
					f=0;
        		}
        	}
        }
    }
    return 0;
}
