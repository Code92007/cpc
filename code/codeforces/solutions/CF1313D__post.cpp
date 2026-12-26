#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=1e5+10,M=2e5+10,S=1<<8;
int n,m,k,l,r,x[M],c;
int dp[M][S],tmp[S],bit[S],ans;
vector<int>seg[M];
struct line{
    int l,r;
}e[N];
int main(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<S;++i){
        bit[i]=(bit[i>>1]+(i&1))%2;
    }
    for(int i=1;i<=n;++i){
        scanf("%d%d",&l,&r);
        r++;
        e[i]={l,r};
        x[++c]=l;x[++c]=r;
    }
    sort(x+1,x+c+1);
    c=unique(x+1,x+c+1)-(x+1);
    for(int i=1;i<=n;++i){
        e[i].l=lower_bound(x+1,x+c+1,e[i].l)-x;
        e[i].r=lower_bound(x+1,x+c+1,e[i].r)-x;
        for(int k=e[i].l;k<e[i].r;++k){
            seg[k].pb(i);
        }
    }
    for(int i=1;i<c;++i){
        int len=x[i+1]-x[i];
        vector<int>pre,now;
        for(int j=0;j<seg[i-1].size();++j){
            for(int k=0;k<seg[i].size();++k){
                if(seg[i-1][j]==seg[i][k]){
                    pre.pb(j);
                    now.pb(k);
                }
            }
        }
        //上一个线段的第j条 对应这一个线段的第k条 为了tmp数组一致 都对应到pre[l] now[l]的第l位
        memset(tmp,0,sizeof tmp);
        int up1=1<<seg[i-1].size(),up2=1<<seg[i].size();
        for(int j=0;j<up1;++j){
            int st=0;
            for(int k=0;k<pre.size();++k){
                if(j>>pre[k]&1){
                    st|=(1<<k);
                }
            }
            tmp[st]=max(tmp[st],dp[i-1][j]);
        }
        for(int j=0;j<up2;++j){
            int st=0;
            for(int k=0;k<now.size();++k){
                if(j>>now[k]&1){
                    st|=(1<<k);
                }
            }
            dp[i][j]=max(dp[i][j],tmp[st]+bit[j]*len);//注意到up2最小为1 故dp[i][st]为考虑<=i的状态时的最优
        }
    }
    int up2=1<<seg[c-1].size();
    for(int i=0;i<up2;++i){
        ans=max(ans,dp[c-1][i]);
    }
    printf("%d\n",ans);
    return 0;
}
