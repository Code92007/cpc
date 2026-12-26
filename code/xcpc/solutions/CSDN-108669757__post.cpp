#include<iostream>
#include<cstdio>
using namespace std;
typedef unsigned long long ull;
const int N=5e3+10,M=2e3+10;
int T,n,m,q,a[N],len[M];
ull f[N],g[M];
int now[N];
bool ans[M];
void add(int x){//把x拽到最前面去
    int i;
    for(i=1;i<=n;++i){
        if(now[i]==x)break;
    }
    for(;i<n;i++){
        now[i]=now[i+1];
    }
    for(int i=n;i>1;--i){
        now[i]=now[i-1];
    }
    now[1]=x;
}
void cal(int n){
    for(int i=1;i<=n;++i){
        f[i]=f[i-1]*23333+now[i]+233;
    }
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d%d",&n,&q);
        for(int i=1;i<=n;++i){
            scanf("%d",&a[i]);
        }
        for(int j=1;j<=q;++j){
            scanf("%d",&m);
            for(int i=1;i<=m;++i){//0默认跟在最后
                scanf("%d",&now[i]);
            }
            cal(m);
            len[j]=m;
            g[j]=f[m];
            ans[j]=0;
        }
        for(int i=1;i<=n;++i){
            now[i]=0;
        }
        //每时每刻算一个前缀为m的哈希值
        for(int i=0;i<=n;++i){//注意全0的情况
            if(i){
                add(a[i]);
            }
            cal(n);
            for(int j=1;j<=q;++j){
                if(f[len[j]]==g[j]){
                    ans[j]=1;
                }
            }
        }
        for(int j=1;j<=q;++j){
            puts(ans[j]?"Yes":"No");
        }
    }
    return 0;
}
