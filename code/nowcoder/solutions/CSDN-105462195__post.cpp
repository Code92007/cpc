#include <bits/stdc++.h>
using namespace std;
const int N=4;
int m,x,y;
int dp[N*N*N*N],a[13],tot,cnt,now[4],b[4],nex,pre;
bool vis[13];
vector<int>e[13];
void dfs(int u){
    cnt++;
    vis[u]=1;
    for(auto &v:e[u]){
        if(!vis[v])dfs(v);
    }
}
int g(int a[4]){
    int ans=0;
    for(int i=0;i<4;++i){
        ans=ans*(now[i]+1)+a[i];
    }
    return ans;
}
int main(){
    for(int i=0;i<4;++i){
        scanf("%d",&now[i]);
    }
    scanf("%d",&m);
    while(m--){
        scanf("%d%d",&x,&y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for(int i=1;i<=12;++i){
        if(!vis[i]){
            cnt=0;
            dfs(i);
            a[++tot]=cnt;
        }
    }
    dp[0]=1;
    int cal=0;
    for(int i=1;i<=tot;++i){
        for(int j=now[0];j>=0;j--){
            for(int k=now[1];k>=0;k--){
                for(int l=now[2];l>=0;l--){
                    for(int m=now[3];m>=0;m--){
                        b[0]=j;b[1]=k;b[2]=l;b[3]=m;
                        nex=g(b);
                        if(b[0]>=a[i])b[0]-=a[i],pre=g(b),dp[nex]+=dp[pre],b[0]+=a[i];
                        if(b[1]>=a[i])b[1]-=a[i],pre=g(b),dp[nex]+=dp[pre],b[1]+=a[i];
                        if(b[2]>=a[i])b[2]-=a[i],pre=g(b),dp[nex]+=dp[pre],b[2]+=a[i];
                        if(b[3]>=a[i])b[3]-=a[i],pre=g(b),dp[nex]+=dp[pre],b[3]+=a[i];
                    }
                }
            }
        }
    }
    printf("%d\n",dp[g(now)]);
    return 0;
}
