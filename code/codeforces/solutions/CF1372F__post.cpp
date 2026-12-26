#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
map<int,int>mp;
int n,a[N];
void ask(int l,int r,int &x,int &f){
    printf("? %d %d\n",l,r);
    fflush(stdout);
    scanf("%d%d",&x,&f);
}
void dfs(int l,int r){
    if(l>r){
        return;
    }
    int x,f;
    ask(l,r,x,f);
    if(r-l+1==f){
        mp[x]=l;
        for(int i=l;i<=r;++i){
            a[i]=x;
        }
        return;
    }
    auto p=mp.lower_bound(x);
    //找到x的mp的位置
    int xl,xr,nx,nf,mid;
    if(p!=mp.end() && p->first==x){
        mid=p->second;
    }
    else{
        p--;
        int a,b;
        for(int i=max(l,p->second+f);i<=r;i+=f){
            ask(i,i,a,b);
            mp[a]=i;
            if(a==x){
                mid=i;
                break;
            }
        }
    }
    ask(max(l,mid-f+1),mid,nx,nf);
    if(nx==x){
        xl=mid-nf+1;
        xr=xl+f-1;
    }
    else{
        ask(mid,min(r,mid+f-1),nx,nf);
        xr=mid+nf-1;
        xl=xr-f+1;
    }
    for(int i=xl;i<=xr;++i){
        a[i]=x;
    }
    dfs(l,xl-1);
    dfs(xr+1,r);
}
int main(){
    mp[0]=0;//二分前驱的最小
    scanf("%d",&n);
    dfs(1,n);
    printf("!");
    for(int i=1;i<=n;++i){
        printf(" %d",a[i]);
    }
    fflush(stdout);
    return 0;
}
