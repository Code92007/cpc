#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
const int N=65,H=25,mod=998244353;
ll n;
int x,y,q,inv,sum,p[H];
int dp[N][H][H],ans[H],nans[H];
char s[H];
int modpow(int x,int n,int mod){
    int res=1;
    for(;n;n>>=1,x=1ll*x*x%mod){
        if(n&1)res=1ll*res*x%mod;
    }
    return res;
}
int cal(){
    ans[23]=1;
    for(int i=0;n;n>>=1,i++){
        if(n&1){
            memset(nans,0,sizeof nans);
            for(int j=0;j<24;++j){
                for(int k=0;k<24;++k){
                    nans[k]=(nans[k]+1ll*ans[j]*dp[i][j][k]%mod)%mod;
                }
            }
            memcpy(ans,nans,sizeof ans);
        }
        for(int j=0;j<24;++j){
            for(int k=0;k<24;++k){
                for(int l=0;l<24;++l){
                    dp[i+1][j][l]=(dp[i+1][j][l]+1ll*dp[i][j][k]*dp[i][k][l]%mod)%mod;
                }
            }
        }
    }
    int res=0;
    for(int i=0;i<24;++i){
        if(s[i]=='A'){
            res=(res+ans[i])%mod;
        }
    }
    return res;
}
int main(){
    cin>>n>>x>>y;
    cin>>s;
    q=1;
    inv=modpow(100,mod-2,mod);
    for(int j=0;j<24;++j){
        int v=(s[j]=='A')?y:x;
        p[j]=1ll*v*inv%mod;
        q=1ll*q*(1-p[j]+mod)%mod;
    }
    sum=modpow(1-q+mod,mod-2,mod);//q<1 1*(1-q^n)/(1-q)
    for(int las=0;las<24;++las){
        int pre=1;
        for(int add=0;add<24;++add){
            int now=(las+add+1)%24;
            int can=1ll*pre*p[now]%mod;
            dp[0][las][now]=1ll*sum*can%mod;
            pre=1ll*pre*(1-p[now]+mod)%mod;
        }
    }
    cout<<cal()<<endl;
    return 0;
}
