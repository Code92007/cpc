#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10,M=8,INF=0x3f3f3f3f;
int n,k,d[N],dp[M],f[M];
int sol(){
    int g=gcd(n,k);
    memset(dp,INF,sizeof dp);
    dp[0]=0;
    for(int i=0;i<g;++i){
        memset(f,INF,sizeof f);
        for(int s=0;s<M;++s){
            int u=i,x=s,cost=0,sum=0;
            do{
                cost+=x;
                if(u<k)sum+=x;
                u=(u+k)%n;
                x=(x+d[u]-d[(u+n-1)%n]+M)%M;
            }while(u!=i);
            if(x!=s)return -1;
            for(int j=0;j<M;++j){
                int r=(j+sum)%M;
                f[r]=min(f[r],dp[j]+cost);
            }
        }
        memcpy(dp,f,sizeof dp);
    }
    int ans=dp[d[k-1]];
    return ans==INF?-1:ans;
}
int main(){
    scanf("%d%d",&n,&k);
    for(int i=0;i<n;++i){
        scanf("%d",&d[i]);
    }
    for(int i=0;i<n;++i){
        int b;
        scanf("%d",&b);
        d[i]=(b-d[i]+M)%M;
    }
    printf("%d\n",sol());
}
