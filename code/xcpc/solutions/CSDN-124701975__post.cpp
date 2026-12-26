#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e3+10;
int t,n,k;
ll a[N];
int main(){
    scanf("%d",&t);
    for(int ca=1;ca<=t;++ca){
        scanf("%d%d",&n,&k);
        ll sum=0,sum2=0,ans;
        printf("Case #%d: ",ca);
        for(int i=1;i<=n;++i){
            scanf("%lld",&a[i]);
            sum+=a[i];sum2+=a[i]*a[i];
        }
        if(k>=2){
            sum2+=1ll*(1-sum)*(1-sum);
            printf("%lld ",1-sum);
            sum=1;
        }
        if(!sum){
            if(sum*sum==sum2){
                puts("0");
            }
            else{
                puts("IMPOSSIBLE");
            }
            continue;
        }
        if((sum2-sum*sum)%(2ll*sum)){
            puts("IMPOSSIBLE");
        }
        else{
            ans=(sum2-sum*sum)/(2ll*sum);
            printf("%lld\n",ans);
        }
    }
    return 0;
}
