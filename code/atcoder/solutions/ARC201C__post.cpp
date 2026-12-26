#include<bits/stdc++.h>
using namespace std;
const int N=5e5+10,mod=998244353;
int n,tot=1,ch[N][2],fa[N],sz[N],dp[N],pw[N];
bool ed[N];
char s[N];

void insert(){
    int u=1;
    for(int i=0;s[i];++i){
        int c=s[i]-'A';
        if(!ch[u][c]){
            ch[u][c]=++tot;
            fa[tot]=u;
        }
        u=ch[u][c];
    }
    ed[u]=true;
    for(;u;u=fa[u]){
        ++sz[u];
        int l=ch[u][0],r=ch[u][1];
        dp[u]=1ll*dp[l]*dp[r]%mod;
        if(ed[u])dp[u]=(dp[u]+pw[sz[u]-1])%mod;
    }
}

int main(){
    scanf("%d",&n);
    pw[0]=1;
    for(int i=1;i<=n;++i){
        pw[i]=pw[i-1]*2%mod;
    }
    for(int i=1;i<=n;++i){
        scanf("%s",s);
        insert();
        printf("%d\n",dp[1]);
    }
    return 0;
}
