#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
typedef long long ll;
int c[4],d[4],s,n;
ll dp[N];
int main(){
    dp[0]=1;
    for(int i=0;i<4;++i){
        scanf("%d",&c[i]);
        for(int j=c[i];j<N;j++){
            dp[j]+=dp[j-c[i]];
        }
    }
    scanf("%d",&n);
    while(n--){
        for(int i=0;i<4;++i){
            scanf("%d",&d[i]);
        }
        scanf("%d",&s);
        int up=1<<4;
        ll ans=0;
        for(int i=0;i<up;++i){
            int cnt=0,now=s;
            for(int j=0;j<4;++j){
                if(i>>j&1){
                    cnt++;
                    now-=c[j]*(d[j]+1);
                }
            }
            if(now<0)continue;
            if(cnt&1)ans-=dp[now];
            else ans+=dp[now];
        }
        printf("%lld\n",ans);
    }
    return 0;
}
