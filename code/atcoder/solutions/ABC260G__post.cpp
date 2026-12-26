#include<iostream>
#include<cstdio>
using namespace std;
const int N=2e3+10,M=2*N,K=1e4+10;
int n,m,q,x,y,ver[N][K],diag[N][K],ans[N][K];
char s[N];
int main(){
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;++i){
        scanf("%s",s);
        for(int j=0;j<n;++j){
            if(s[j]=='O'){
                ver[i][j]++;
                if(i+m<N)ver[i+m][j]--;
                diag[i][j+2*m]--;
                if(i+m<N)diag[i+m][j]++;
            }
        }
    }
    for(int i=1;i<N;++i){// 竖向前缀和 斜向前缀和
        for(int j=0;j<K;++j){
            ver[i][j]+=ver[i-1][j];
            if(j+2<K)diag[i][j]+=diag[i-1][j+2];
        }
    }
    for(int i=0;i<N;++i){
        for(int j=0;j<K;++j){
            ans[i][j]=ver[i][j]+diag[i][j];
        }
    }
    for(int i=0;i<N;++i){// 横向前缀和
        for(int j=1;j<K;++j){
            ans[i][j]+=ans[i][j-1];
        }
    }
    scanf("%d",&q);
    while(q--){
        scanf("%d%d",&x,&y);x--;y--;
        printf("%d\n",ans[x][y]);
    }
    return 0;
}
