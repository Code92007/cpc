#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10,M=18;
int n,q,a[N],b[N][M],dp[N],lg[N],l,r;
map<int,vector<int>>mp;
int rmq(int l,int r){
    int k=lg[r-l+1];
    return min(b[l][k],b[r-(1<<k)+1][k]);
}
int cnt(int v,int l,int r){
    auto &x=mp[v];
    int c1=upper_bound(x.begin(),x.end(),r)-x.begin();
    int c2=upper_bound(x.begin(),x.end(),l-1)-x.begin();
    return c1-c2;
}
int main(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        if(i>=2)lg[i]=lg[i>>1]+1;
        mp[a[i]].push_back(i);
        b[i][0]=a[i];
        if(i==1 || a[i]<=a[i-1])dp[i]=dp[i-1]+1;
        else dp[i]=1;
    }
    for(int j=1;j<=17;++j){
        for(int i=1;i+(1<<j)-1<=n;++i){
            b[i][j]=min(b[i][j-1],b[i+(1<<(j-1))][j-1]);
        }
    }
    while(q--){
        scanf("%d%d",&l,&r);
        int sz=r-l+1;
        if(dp[r]>=sz){
            puts("0");
        }
        else{
            int st=r-dp[r]+1;
            int v2=rmq(l,st-1),v=rmq(l,r);
            if(v2==v){
                printf("%d\n",sz-cnt(v,l,r));
            }
            else{
                int np=lower_bound(a+st,a+r+1,v2,greater<int>())-a;//<=v2
                printf("%d\n",sz-cnt(v2,l,st-1)-(r-np+1));
            }
        }
    }
    return 0;
}
