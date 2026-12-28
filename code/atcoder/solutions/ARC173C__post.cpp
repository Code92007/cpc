#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10;
int n,a[N],ans[N];
bool same(int i,int x,int y){//x和y是否同时大于i、或者同时小于i
    return (a[x]>a[i])==(a[y]>a[i]);
}
int edge(int i,int d){//暴力枚举起点位于i时，正向d=1/反向d=-1的最短合法区间长度
    int sum=0;
    for(int len=2;len<=n;++len){
        int j=i+(len-1)*d;
        sum+=(a[j]>a[i]?1:-1);
        if(sum && (len&1))return len;
    }
    return -1;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    ans[1]=edge(1,1);
    ans[n]=edge(n,-1);
    for(int i=2;i<n;++i){
        if(same(i,i-1,i+1)){//左右两端同号，答案为3
            ans[i]=3;
            continue;
        }
        ans[i]=n+1;
        for(int j=i-1;j>=2;--j){//寻找左侧两个同号相邻
            if(same(i,j,j-1)){
                int w=i-j+2;
                ans[i]=w+(w%2==0);
                break;
            }
        }
        for(int j=i+1;j<n;++j){//寻找右侧两个同号相邻
            if(same(i,j,j+1)){
                int w=j-i+2;
                ans[i]=min(ans[i],w+(w%2==0));
                break;
            }
        }
        if(ans[i]>n)ans[i]=-1;
    }
    for(int i=1;i<=n;++i){
        printf("%d%c",ans[i],i==n?'\n':' ');
    }
}
