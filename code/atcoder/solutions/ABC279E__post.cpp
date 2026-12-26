#include<bit/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,m,a[N],b[N],pos[N],to[N],ans[N];
int main(){
    scanf("%d%d",&m,&n);
    for(int i=0;i<n;++i){
        scanf("%d",&a[i]);
        a[i]--;
    }
    for(int i=0;i<m;++i){
        b[i]=pos[i]=i;
    }
    for(int i=0;i<n;++i){
        swap(pos[b[a[i]]],pos[b[a[i]+1]]);
        swap(b[a[i]],b[a[i]+1]);
        to[i]=pos[0];
    }
    for(int i=0;i<n;++i){
        b[i]=i;
    }
    for(int i=n-1;i>=0;--i){
        int now=(i-1>=0?to[i-1]:0);
        ans[i]=b[now];
        swap(b[a[i]],b[a[i]+1]);
    }
    for(int i=0;i<n;++i){
        printf("%d\n",1+ans[i]);
    }
    return 0;
}
