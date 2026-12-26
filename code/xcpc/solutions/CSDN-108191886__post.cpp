#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10;
int T,n,ch[N][2],len,c;
deque<int>q;
char s[5],w[N],t[N];
ll sum[N],v;//直接根据第三问维护 对每个前缀都加
void add(char s[],int n,ll v){
    int rt=0;
    for(int i=0;i<n;++i){
        int x=s[i]-'0';
        if(!ch[rt][x]){
            c=q.front();q.pop_front();//循环利用节点 可删 可开
            ch[rt][x]=c;
            memset(ch[c],0,sizeof ch[c]);
            sum[c]=0;
        }
        rt=ch[rt][x];
        sum[rt]+=v;
    }
}
void del(char s[],int n){
    int rt=0;
    for(int i=0;i<n;++i){
        int x=s[i]-'0';
        if(!ch[rt][x]){
            puts("Not Exist");
            return;
        }
        rt=ch[rt][x];
    }
    ll v=sum[rt],vls=0,vrs=0;
    if(ch[rt][0])vls=sum[ch[rt][0]];
    if(ch[rt][1])vrs=sum[ch[rt][1]];
    v-=vls+vrs;//根据前缀和做差 答案等于s这个点减左右子树两个点之和
    if(v==0){
        puts("Not Exist");
        return;
    }
    rt=0;
    for(int i=0;i<n;++i){
        int x=s[i]-'0';
        rt=ch[rt][x];
        sum[rt]-=v;
    }
}
ll find(char s[],int n){
    int rt=0;
    for(int i=0;i<n;++i){
        int x=s[i]-'0';
        if(!ch[rt][x]){
            return 0;
        }
        rt=ch[rt][x];
    }
    return sum[rt];
}
int dfs(int x,int y){//合并x节点和y节点所在子树
    sum[y]+=sum[x];
    if(ch[x][0] && ch[y][0]){
        ch[y][0]=dfs(ch[x][0],ch[y][0]);
        q.push_back(ch[x][0]);ch[x][0]=0;//删掉ch[x][0]并切断连接
    }
    else if(ch[x][0]){
        ch[y][0]=ch[x][0];
        ch[x][0]=0;
    }
    if(ch[x][1] && ch[y][1]){
        ch[y][1]=dfs(ch[x][1],ch[y][1]);
        q.push_back(ch[x][1]);ch[x][1]=0;
    }
    else if(ch[x][1]){
        ch[y][1]=ch[x][1];
        ch[x][1]=0;
    }
    return y;
}
void chg(char s[],int n,char t[],int m){
    int rt=0;
    for(int i=0;i<n;++i){
        int x=s[i]-'0';
        if(!ch[rt][x]){
            puts("Not Exist");
            return;
        }
        rt=ch[rt][x];
    }

    ll v=sum[rt];
    if(v==0){
        puts("Not Exist");
        return;
    }
    //找到s的rt的位置
    int rts=rt;
    rt=0;
    for(int i=0;i<n-1;++i){
        int x=s[i]-'0';
        rt=ch[rt][x];
        sum[rt]-=v;//把s的非rt前缀减去v
    }
    ch[rt][s[n-1]-'0']=0;//把s子树从其父亲处删除

    rt=0;
    for(int i=0;i<m;++i){
        int x=t[i]-'0';
        if(!ch[rt][x]){
            c=q.front();q.pop_front();
            ch[rt][x]=c;
            memset(ch[c],0,sizeof ch[c]);
            sum[c]=0;
        }
        rt=ch[rt][x];
        if(i<m-1)sum[rt]+=v;//把t的非rt前缀加上v
    }
    dfs(rts,rt);//暴力合并s的rt和t的rt
}
int main(){
    scanf("%d",&T);
    for(int ca=1;ca<=T;++ca){
        while(!q.empty())q.pop_front();
        for(int i=1;i<N;++i)q.push_back(i);
        memset(ch[0],0,sizeof ch[0]);
        sum[0]=0;
        scanf("%d",&n);
        printf("Case %d\n",ca);
        for(int i=1;i<=n;++i){
            scanf("%s%s",s,w);
            char op=s[0];
            if(op=='I'){
                scanf("%lld",&v);
                add(w,strlen(w),v);
            }
            else if(op=='D'){
                del(w,strlen(w));
            }
            else if(op=='Q'){
                printf("%lld\n",find(w,strlen(w)));
            }
            else if(op=='U'){
                scanf("%s",t);
                chg(w,strlen(w),t,strlen(t));
            }
        }
    }
	return 0;
}
