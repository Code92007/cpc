#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=4e5+10;
typedef long long ll;
int t,win,lose,sec;//想赢 想输 后手
ll s,e;
bool dfs(ll x,ll y){
    if(y&1){
        if(x&1)return 0;
        else return 1;
    }
    if(x>y/2){
        if(x&1)return 1;
        else return 0;
//        return (x-y)%2;
    }
    if(x>y/4){
        return 1;
    }
    return dfs(x,y/4);//x<=y/4
}
bool dfs2(ll x,ll y){
    if(x>y/2){
        return 1;
    }
    return dfs(x,y/2);
}
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%lld%lld",&s,&e);
        win=dfs(s,e);
        lose=dfs2(s,e);
        win^=sec;lose^=sec;//若后手 取反
        sec=win;
        if(win==lose)break;
    }
    printf("%d %d\n",win,lose);
    return 0;
}
