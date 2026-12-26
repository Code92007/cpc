#include<iostream>
#include<cstring>
#include<algorithm>
#include<map>
using namespace std;
typedef long long ll;
const int N=103680;// https://oeis.org/A066150
#define fi first
#define se second
map<int,int>fac;
int t,n,m1,m2,cnt;
int p[N],num[N],d[N],c;
ll dp[N],v[N],xo;
void f(int x){
    for(int i=2;1ll*i*i<=x;++i){
        while(x%i==0)x/=i,fac[i]++;
    }
    if(x>1)fac[x]++;
}
int main(){
    cin>>t;
    while(t--){
        cin>>n>>m1>>m2;
        f(m1);f(m2);
        for(auto &x:fac){
            p[c]=x.fi;
            num[c++]=x.se;
        }
        v[0]=d[0]=1;
        for(int i=0;i<c;++i){
            d[i+1]=d[i]*(num[i]+1);
            for(int j=d[i];j<d[i+1];++j){
                v[j]=v[j-d[i]]*p[i];
            }
        }
        memset(dp,-1,d[c]*sizeof *dp); // 指定个数memset
        for(int i=0;i<d[c];++i){
            if(v[i]<=n)dp[i]=max(dp[i],v[i]);
        }
        for(int i=0;i<c;++i){
            for(int j=0;j<d[c];++j){
                if(j%d[i+1]>=d[i]){
                    dp[j]=max(dp[j],dp[j-d[i]]);
                }
            }
        }
        for(int i=0;i<d[c];++i){
            if(dp[i]==-1)continue;
            if(v[i]/dp[i]<=n){
                cnt++;
                xo^=v[i]/dp[i];
            }
        }
        cout<<cnt<<" "<<xo<<endl;
        cnt=xo=c=0;
        fac.clear();
    }
    return 0;
}
