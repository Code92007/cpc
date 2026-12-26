#include <bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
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
using namespace std;
const int N=32,K=N*N;
char s[N];
int n,k,swp;
__int128 fac[N];
ll dp[N][N][N][K];
//dp[i][e][y][l]表示前i个字母有e个E,y个Y(i-e-y个K)最少交换l次的字符串的方案数
map<char,int>cnt;
void add(ll &x,ll y){
    x+=y;
}
int main(){
    scanf("%s%d",s+1,&swp);
    n=strlen(s+1);
    fac[0]=1;
    rep(i,1,n){
        fac[i]=1ll*fac[i-1]*i;
        cnt[s[i]]++;
    }
    if(swp>=n*(n-1)){
        printf("%lld\n",fac[n]/fac[cnt['K']]/fac[cnt['E']]/fac[cnt['Y']]);
        return 0;
    }
    dp[0][0][0][0]=1;
    rep(i,0,n-1){
        int ue=min(cnt['E'],i);
        rep(e,0,ue){
            int uy=min(cnt['Y'],i-e);
            rep(y,0,uy){
                int k=i-e-y;
                rep(l,0,swp){
                    if(!dp[i][e][y][l])continue;
                    for(auto x:{'K','E','Y'}){
                        map<char,int>mp;
                        mp['K']=k;mp['E']=e;mp['Y']=y;
                        int cnt=0;
                        rep(j,1,n){
                            if(mp[s[j]]){//被换到前面已经用过的字符
                                mp[s[j]]--;
                            }
                            else{
                                if(s[j]==x)break;//想要的字符
                                cnt++;//在当前想要的字符前，换途中必经的字符
                            }
                        }
                        if(l+cnt<=swp){
                            if(x=='K')add(dp[i+1][e][y][l+cnt],dp[i][e][y][l]);
                            if(x=='E')add(dp[i+1][e+1][y][l+cnt],dp[i][e][y][l]);
                            if(x=='Y')add(dp[i+1][e][y+1][l+cnt],dp[i][e][y][l]);
                        }
                    }
                }
            }
        }
    }
    ll ans=0;
    rep(i,0,swp){
        ans+=dp[n][cnt['E']][cnt['Y']][i];
    }
    printf("%lld\n",ans);
    return 0;
}
