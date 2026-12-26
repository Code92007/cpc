#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=55,M=10,mod=1e9+7;
int t,n,Finv[N],fac[N],inv[N],now[M],a[M],up[M],ans;
char s[N];
void add(int &x,int y){
    x=(x+y)%mod;
}
void init(int n){ //n<N
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=1ll*fac[i-1]*i%mod,Finv[i]=1ll*Finv[i-1]*inv[i]%mod;
	//Finv[n]=modpow(fac[n],mod-2,mod);
	//for(int i=n-1;i>=1;--i)Finv[i]=1ll*Finv[i+1]*(i+1)%mod;
}
int C(int n,int m){
	if(m<0||m>n)return 0;
	return 1ll*fac[n]*Finv[n-m]%mod*Finv[m]%mod;
}
int sol(int x){
    if(!x)return 1;
    vector<int>dp(x+1,0);
    dp[0]=1;
    rep(i,0,9){
        auto ndp=dp;
        fill(ndp.begin(),ndp.end(),0);
        rep(j,0,x){
            rep(k,0,up[i]){
                if(j+k>x)break;
                add(ndp[j+k],1ll*dp[j]*Finv[k]%mod);
            }
        }
        dp=ndp;
    }
    return 1ll*dp[x]*fac[x]%mod;
}
int main(){
    init(N-2);
    sci(t);
    while(t--){
        ans=0;
        scanf("%s",s+1);
        memset(now,0,sizeof now);
        n=strlen(s+1);
        rep(i,1,n){//前缀均卡上界
            int ub=s[i]-'0';
            rep(j,0,ub){
                if(i==1 && j==0)continue;
                if(i<n && j==ub)continue;
                now[j]++;
                rep(k,1,9){
                    rep(l,1,n){
                        memcpy(a,now,sizeof now);
                        int v=l-a[k],left=n-i;
                        if(a[k]>l)continue;
                        if(a[k]+left<l)break;
                        a[k]+=v;
                        left-=v;
                        bool ok=1;
                        rep(x,0,9){
                            if(a[x]>a[k] || (x>k && a[x]==a[k]))ok=0;
                            else up[x]=l-a[x]-(x>k);
                        }
                        if(!ok)continue;
                        add(ans,1ll*C(n-i,v)*sol(left)%mod*k%mod);
                    }
                }
                now[j]--;
            }
            now[ub]++;
        }
        rep(i,2,n){//前缀均为0
            memset(now,0,sizeof now);
            rep(j,1,9){
                now[j]++;
                rep(k,1,9){
                    rep(l,1,n){
                        memcpy(a,now,sizeof now);
                        int v=l-a[k],left=n-i;
                        if(a[k]>l)continue;
                        if(a[k]+left<l)break;
                        a[k]+=v;
                        left-=v;
                        bool ok=1;
                        rep(x,0,9){
                            if(a[x]>a[k] || (x>k && a[x]==a[k]))ok=0;
                            else up[x]=l-a[x]-(x>k);
                        }
                        if(!ok)continue;
                        add(ans,1ll*C(n-i,v)*sol(left)%mod*k%mod);
                    }
                }
                now[j]--;
            }
        }
        pte(ans);
    }
    return 0;
}
