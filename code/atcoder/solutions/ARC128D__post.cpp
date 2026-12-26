#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int n,a,b,pre,dp=1,sum,good;
int main(){
    scanf("%d%d",&n,&b);
    for(int i=2;i<=n;++i){
        int x;
        scanf("%d",&x);
        int cur=dp;
        if(x==b)sum=good=0;
        else{
            if(x!=a)good=sum;
            else cur=(cur+pre)%mod;
            cur=(cur+good)%mod;
            sum=(sum+dp)%mod;
        }
        pre=dp,dp=cur;
        a=b,b=x;
    }
    printf("%d\n",dp);
    return 0;
}
