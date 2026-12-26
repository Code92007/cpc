#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10,M=3e4+10,INF=0x3f3f3f3f,mod=1e9+7;
typedef long long ll;
char s[N];
int a[N],now[N],n,x,dp[N][M];//dp[i][j]表示匹配串第i 当前在自动机第j个节点的最少删的代价
namespace ac{
    int nex[M][10],fail[M],c;
    bool ban[M];
    void init(){
        c=0;
        memset(nex[c],0,sizeof nex[c]);
        ban[c]=fail[c]=0;
    }
    void add(int a[],int n){
        int rt=0;
        for(int i=0;i<n;++i){
            int x=a[i];
            if(!nex[rt][x]){
                nex[rt][x]=++c;
                memset(nex[c],0,sizeof nex[c]);
                ban[c]=fail[c]=0;
            }
            rt=nex[rt][x];
        }
        ban[rt]=1;
    }
    void bfs(){
        int rt=0;
        queue<int>q;
        for(int i=0;i<10;++i){
            int x=nex[rt][i];
            if(x){
                q.push(x);
                fail[x]=rt;
            }
        }
        while(!q.empty()){
            int x=q.front();q.pop();
            ban[x]|=ban[fail[x]];
            for(int j=0;j<10;++j){
                int ch=nex[x][j];
                if(ch){
                    q.push(ch);
                    fail[ch]=nex[fail[x]][j];
                }
                else{
                    nex[x][j]=nex[fail[x]][j];
                }
            }
        }
    }
};
using namespace ac;
void dfs(int i,int sum){
    if(sum==x){
        for(int j=1;j<i;++j){
            for(int k=j;k<i;++k){
                int tmp=now[k]-now[j-1];
                if(tmp!=x && x%tmp==0){
                    return;
                }
            }
        }
        add(a+1,i-1);
        return;
    }
    for(int j=1;j<10;++j){
        if(sum+j>x)break;
        a[i]=j;now[i]=sum+j;
        dfs(i+1,sum+j);
    }
}
void ckmin(int &x,int y){
    x=min(x,y);
}
int main(){
    scanf("%s%d",s,&x);
    init();
    dfs(1,0);
    bfs();
    memset(dp,INF,sizeof dp);
    dp[0][0]=0;
    n=strlen(s);
    for(int i=0;i<n;++i){
        int v=s[i]-'0';
        for(int j=0;j<=c;++j){
            int to=nex[j][v];
            if(ban[j] || ban[to])continue;
            ckmin(dp[i+1][to],dp[i][j]);
        }
        for(int j=0;j<=c;++j){
            if(ban[j])continue;
            ckmin(dp[i+1][j],dp[i][j]+1);
        }
    }
    int ans=INF;
    for(int j=0;j<=c;++j){
        if(ban[j])continue;
        ckmin(ans,dp[n][j]);
    }
    printf("%d\n",ans);
    return 0;
}
