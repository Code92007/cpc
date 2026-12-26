#include<bits/stdc++.h>
using namespace std;
const int N=20005;
int T,n,a[N],b[N];
int ask(int x,int y){
    printf("? %d %d\n",x,y);
    fflush(stdout);
    int res;
    scanf("%d",&res);
    return res;
}
int sol(){
    int s=0,t=0;
    for(int i=2;i<=n;++i){
        if(ask(1,i))a[++s]=i;
        else b[++t]=i;
    }
    if(!t)return 1;
    while(s>1){
        int x=a[s];
        while(t && ask(x,b[t])){
            --t;
        }
        if(!t)return x;
        --s;
    }
    return a[1];
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        int ans=sol();
        printf("! %d\n",ans);
        fflush(stdout);
    }
}
