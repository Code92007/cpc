#include<bits/stdc++.h>
using namespace std;
const int N=20,M=1<<20,INF=0x3f3f3f3f;
int n,m,k,a,b,x,y,o1,o2;
int ans,pl,pr;
int dp[2][M+5],p[N+5];
char s[N+5],t[N+5];
void g(int &x,int &y){
    x=y=0;
    for(int j=0;j<k;++j){
        if(s[j]=='1')x|=(1<<p[j]);
        if(t[j]=='1')y|=(1<<p[j]);
    }
}
int main(){
    scanf("%d%d%d",&n,&m,&k);
    scanf("%s%s",s,t);
    for(int i=0;i<k;++i){
        p[i]=i;
        o1+=(s[i]=='1');
        o2+=(t[i]=='1');
    }
    memset(dp[0],INF,sizeof dp[0]);//min
    memset(dp[1],0,sizeof dp[1]);//max
    g(x,y);dp[0][x]=0;dp[1][y]=0;
    for(int i=1;i<=n;++i){
        scanf("%d%d",&a,&b);
        a--;b--;swap(p[a],p[b]);
        g(x,y);dp[0][x]=min(dp[0][x],i);dp[1][y]=max(dp[1][y],i);
    }
    for(int i=(1<<k)-1;i>=0;--i){
        int tmp=k-(o1+o2-2*__builtin_popcount(i));
        if(dp[1][i]-dp[0][i]>=m){
            if(ans<tmp){
                ans=tmp;
                pl=dp[0][i]+1;//dp[0][i]:[1,l-1]
                pr=dp[1][i];//dp[1][i]:[1,r]
            }
        }
        for(int j=0;j<k;++j){
            if(i>>j&1){
                dp[0][i^(1<<j)]=min(dp[0][i^(1<<j)],dp[0][i]);
                dp[1][i^(1<<j)]=max(dp[1][i^(1<<j)],dp[1][i]);
            }
        }
    }
    printf("%d\n",ans);
    printf("%d %d",pl,pr);
	return 0;
}
