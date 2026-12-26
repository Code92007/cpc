#include<iostream>
#include<cstdio>
#include<map>
#include<vector>
#include<algorithm>
#include<cstring>
#include<assert.h>
using namespace std;
const int N=4e5+10;
typedef long long ll;
ll n,a[N],now[N],to[N],c,mn[N],sum;
ll cnt[N],ans,col,row,x,y,res[N],val[N],e,id[N];
bool cmp(int x,int y){
    return mn[x]>mn[y];
}
int f(int x,int y){
    return x*col+y;
}
int main(){
    scanf("%lld",&n);
    for(int i=1;i<=n;++i){
        scanf("%lld",&a[i]);
    }
    sort(a+1,a+n+1);
    for(int i=1;i<=n;++i){
        if(i==1 || a[i]!=a[i-1])now[++c]=1,to[c]=a[i];
        else now[c]++;
    }
    ll l=1,r=n;
    while(l<=r){
        ll mid=(l+r)/2;
        sum=0;
        for(int i=1;i<=c;++i){
            mn[i]=min(now[i],mid);
            sum+=mn[i];
        }
        if(sum<1ll*mid*mid){
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    sum=0;
    for(int i=1;i<=c;++i){
        mn[i]=min(now[i],r);
        cnt[mn[i]]++;
        sum+=mn[i];
        id[i]=i;
    }
    for(int i=r;i>=1;--i){
        cnt[i]+=cnt[i+1];
        sum-=cnt[i+1];
        if(ans<sum/i*i){
            ans=sum/i*i;
            row=i,col=sum/i;
        }
    }
    for(int i=1;i<=c;++i){
        mn[i]=min(now[i],row);
    }
    sort(id+1,id+c+1,cmp);
    for(int i=1;i<=c;++i){
        int v=id[i];
        for(int j=0;j<mn[v];++j){
            val[e++]=to[v];
        }
    }
    assert(e>=col*row);
    for(int i=0;i<col*row;++i){
        res[f(x,y)]=val[i];
        if(x==row-1)x=0,y=(i+1)/row;
        else x=(x+1)%row,y=(y+1)%col;
    }
    printf("%lld\n",ans);
    printf("%lld %lld\n",row,col);
    for(int i=0;i<row;++i){
        for(int j=0;j<col;++j){
            printf("%lld%c",res[f(i,j)]," \n"[j==col-1]);
        }
    }
	return 0;
}
