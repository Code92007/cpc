#include<bits/stdc++.h>
#define N 205
#define M 2000005
using namespace std;
bool dp[M];
namespace AC{
    int nex[N][26],num[N],fail[N],q[N],h,t,c,id[N],st[N];
    void init(){
        c=0;
        memset(nex[c],0,sizeof nex[c]);
        fail[c]=num[c]=0;
        id[c]=st[c]=0;
    }
    void ins(char *s,int n){
        int rt=0;
        for(int i=0;i<n;i++){
            int v=s[i]-'a';
            if(!nex[rt][v]){
                nex[rt][v]=++c;
                memset(nex[c],0,sizeof nex[c]);
                fail[c]=num[c]=0;
                id[c]=st[c]=0;
            }
            rt=nex[rt][v];
        }
        id[rt]=n;
    }
    void build(){
        h=1;t=0;
        for(int i=0;i<26;i++){
            if(nex[0][i]){
                fail[nex[0][i]]=0,q[++t]=nex[0][i];
            }
        }
        while(h<=t){
            int u=q[h++];
            st[u]=st[fail[u]];
            if(id[u])st[u]+=(1<<id[u]);
            for(int i=0;i<26;i++){
                if(nex[u][i])fail[nex[u][i]]=nex[fail[u]][i],q[++t]=nex[u][i];
                else nex[u][i]=nex[fail[u]][i];
            }
        }
    }
    int query(char *s,int n){
        int rt=0,ans=0,pre;
        dp[0]=1;pre=1;//pre记当前距离为2的0次方 即长度为0
        for(int i=1;i<=n;i++){
            rt=nex[rt][s[i-1]-'a'];
            dp[i]=0;
            if(st[rt]&(pre<<1)){
                dp[i]=1,ans=i;
            }
            pre=(pre<<1)|dp[i];
        }
        return ans;
    }
};
using namespace AC;
int n,m;
char p[M];
int main(){
    scanf("%d%d",&n,&m);
    init();
    for(int i=1;i<=n;i++){
        scanf("%s",p);
        ins(p,strlen(p));
    }
    build();
    for(int j=1;j<=m;++j){
        scanf("%s",p);
        printf("%d\n",query(p,strlen(p)));
    }
    return 0;
}
