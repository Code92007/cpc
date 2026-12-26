#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N=2e5+10,mod=998244353;
int n,m,k,tot,p[N],cnt[N],pw[N],pr[N];
ll c[25],f[N],ans;

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int main(){
    scanf("%d%d",&n,&m);
    if(n==1){
        printf("%d\n",m);
        return 0;
    }
    k=n-2;
    for(int i=2;i<=m;++i){
        if(!p[i]){
            p[i]=i;
            cnt[i]=1;
            pw[i]=i;
            pr[++tot]=i;
        }
        for(int j=1;j<=tot;++j){
            int v=pr[j];
            if(1ll*i*v>m)break;
            int w=i*v;
            p[w]=v;
            if(i%v==0){
                cnt[w]=cnt[i]+1;
                pw[w]=pw[i]*v;
                break;
            }
            else{
                cnt[w]=1;
                pw[w]=v;
            }
        }
    }
    c[0]=1;
    for(int i=1;i<=20;++i){
        c[i]=c[i-1]*(k+i)%mod;
        c[i]=c[i]*modpow(i,mod-2,mod)%mod;
    }
    f[1]=1;
    for(int i=2;i<=m;++i){
        f[i]=f[i/pw[i]]*c[cnt[i]]%mod;
    }
    for(int i=1;i<=m;++i){
        ans=(ans+f[i]*(m/i))%mod;
    }
    printf("%lld\n",ans);
    return 0;
}
