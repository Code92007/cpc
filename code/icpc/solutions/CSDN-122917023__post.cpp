#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10,mod=1e9+7;
#define dbg(x) cerr<<#x<<":"<<(x)<<endl;
int t,n,m,two[N];
int C(int n,int m){
    return two[n]-two[m]-two[n-m];
}
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n/=2,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int main(){
    for(int i=1;i<N;++i){
        for(int j=i;j%2==0;j/=2){
            two[i]++;
        }
        two[i]+=two[i-1];
    }
    scanf("%d",&t);
    while(t--){
        scanf("%d%d",&n,&m);
        int ans=0;
        for(int i=max(0,n-20);i<n;++i){
            for(int j=max(0,m-20);j<m;++j){
                ans=max(ans,1+i+j-C(i+j,i));
            }
        }
		//dbg(ans);
        printf("%d\n",modpow(2,ans-m,mod));
    }
    return 0;
}
