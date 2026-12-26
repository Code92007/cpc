#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;
const int INF=0x3f3f3f3f;
const int N = 1e5+10;
char s[N];
int sa[N], t[N], t2[N], c[N], n;
int Rank[N], high[N];
int dp[N][20];
ll ans;
void build(int m)
{
    int i, *x = t, *y = t2;
    for(i = 0; i < m; i++) c[i] = 0;
    for(i = 0; i < n; i++) c[x[i] = s[i]]++;
    for(i = 1; i < m; i++) c[i] += c[i-1];
    for(i = n-1; i >= 0; i--) sa[--c[x[i]]] = i;
    for(int k = 1, p; k <= n; k<<=1, m=p) {
        p = 0;
        for(i = n-k; i < n; i++) y[p++] = i;
        for(i = 0; i < n; i++) if(sa[i] >= k) y[p++] = sa[i] - k;
        for(i = 0; i < m; i++) c[i] = 0;
        for(i = 0; i < n; i++) c[x[y[i]]]++;
        for(i = 1; i < m; i++) c[i] += c[i-1];
        for(i = n-1; i >= 0; i--) sa[--c[x[y[i]]]] = y[i];
        swap(x, y);
        p = 1; x[sa[0]] = 0;
        for(i = 1; i < n; i++) {
            x[sa[i]] = (y[sa[i-1]] == y[sa[i]] && y[sa[i-1]+k] == y[sa[i]+k]) ? p-1 : p++;
        }
        if(p >= n) break;
    }
}

void get_high()
{
    int k = 0;
    for(int i = 1; i < n; i++) Rank[sa[i]] = i;
    for(int i = 0; i < n-1; i++) {
        if(k) k--;
        int j = sa[Rank[i]-1];
        while(s[i+k] == s[j+k]) k++;
        high[Rank[i]] = k;
        //if(Rank[i]==0)printf("...%d\n",i);
    }
}
void ST(int n,int high[])
{
	for(int i=1;i<n;++i)dp[i][0]=high[i];
	for(int j=1;(1<<j)<n;++j)
	{
		for(int i=1;i+(1<<j)-1<n;++i)
		{
			dp[i][j]=min(dp[i][j-1],dp[i+(1<<(j-1))][j-1]);
		}
	}
}
int RMQ(int l,int r)
{
	int k=log2(r-l+1);
	return min(dp[l][k],dp[r-(1<<k)+1][k]);
}
void PR()
{
    printf("The rank is:\n");
    printf("%d", Rank[0]);
    //string p(s);
    for(int i = 1; i <= n-1; i++)
	{
	 printf(" %d", Rank[i]);
	 //cout<<p.substr(sa[i])<<endl;
    }
    puts("");
}
void init()
{
	memset(sa,0,sizeof(sa));
	memset(t,0,sizeof(t));
	memset(t2,0,sizeof(t2));
	memset(c,0,sizeof(c));
	memset(Rank,0,sizeof(Rank));
	memset(high,0,sizeof(high));
	memset(dp,INF,sizeof(dp));
    ans=0;
}
int T,k;
int main()
{
	scanf("%d",&T);
	while(T--)
	{
	init();
	scanf("%d",&k);
	scanf("%s", s);
	n = strlen(s) + 1;
	int maxi = 0;
	for(int i = 0; i < n; i++) {
		maxi = maxi > s[i] ? maxi : s[i];
	}
	s[n-1] = 0;
    build(maxi+1);
    get_high();
    //PR()
    /*后续操作*/
    high[n]=0;
    //for(int i=1;i<n;++i)
    //printf("%d:%d\n",i,high[i]);
    ST(n,high);
    for(int i=1;i+k-1<n;++i)
    ans+=max(0,(k==1?n-1-sa[i]:RMQ(i+1,i+k-1))-max(high[i],high[i+k]));
	printf("%lld\n",ans);
    }
   	return 0;
}
