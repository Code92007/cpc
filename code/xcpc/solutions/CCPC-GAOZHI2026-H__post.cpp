#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=15,M=245;

int a[2][N][2],c[N],pw[N],num[2];
P f[2][M];
set<int> st[2];

int dec(char c){
    if(c=='A')return 1;
    if(c=='0')return 10;
    if(c=='J')return 11;
    if(c=='Q')return 12;
    if(c=='K')return 13;
    return c-'0';
}

P check(int k){
    int l=0,r=0,m=0,t=0,d=0;
    for(int i=1;i<=13;++i){
        if(!c[i])continue;
        if(!l)l=i;
        r=i;
        ++m;
        if(c[i]==2)++d;
        if(c[i]==3)t=i;
    }
    if(m==1 && k<=4)return {k==4?8:k,r};
    if(k==5){
        if(m==5 && r-l==4)return {4,r};
        if(m==2 && t)return {6,t};
    }
    if(k==6){
        if(d==3 && r-l==2)return {5,r};
        if(m==2 && r-l==1 && c[l]==3 && c[r]==3)return {7,r};
    }
    return {0,0};
}

void dfs(int p,int x,int k,int S){
    if(x==14 || k==6){
        if(!k)return;
        P v=check(k);
        if(v.first && st[p].insert(S).second)f[p][num[p]++]=v;
        return;
    }
    dfs(p,x+1,k,S);
    for(int i=0;i<2;++i){
        int y=a[p][x][i];
        ++c[y];
        dfs(p,x+1,k+1,S+pw[y]);
        --c[y];
    }
}

int main(){
    pw[1]=1;
    for(int i=2;i<=13;++i){
        pw[i]=pw[i-1]*5;
    }
    for(int p=0;p<2;++p){
        for(int i=1;i<=13;++i){
            char x,y;
            scanf(" %c %c",&x,&y);
            a[p][i][0]=dec(x);
            a[p][i][1]=dec(y);
        }
        dfs(p,1,0,0);
    }
    int win=0;
    for(int i=0;i<num[0];++i){
        for(int j=0;j<num[1];++j){
            win+=(f[1][j]>f[0][i]);
        }
    }
    int all=num[0]*num[1],g=gcd(win,all);
    printf("%d %d\n",win/g,all/g);
    return 0;
}
