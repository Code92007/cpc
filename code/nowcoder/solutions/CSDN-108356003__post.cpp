#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e3+10,K=2e3+10,mod=1e9+7;
struct P{
    ll w,h;
    bool operator<(const P &x)const{
        return h>x.h;
    }
}p[N];
int n,k,h,t;
ll s[N],sw[N];//S的前缀和 W的前缀和 用于求浪费的面积
ll dp[N][K],q[N];
double slope(int i,int j,int t){
    ll x1=sw[i],x2=sw[j];
    ll y1=dp[i][t]-sw[i]*p[i].h-s[i];
    ll y2=dp[j][t]-sw[j]*p[j].h-s[j];
    return double(y2-y1)/(x2-x1);
}
int main(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;++i){
        scanf("%lld%lld",&p[i].w,&p[i].h);
    }
    sort(p+1,p+n+1);
    for(int i=1;i<=n;++i){
        s[i]=s[i-1]+sw[i-1]*(p[i-1].h-p[i].h);
        sw[i]=sw[i-1]+p[i].w;
        dp[i][1]=s[i];
    }
    for(int j=2;j<=k;++j){
        h=0;t=-1;//q[0]=0
        for(int i=1;i<=n;++i){
            while(h<t && slope(q[h],q[h+1],j-1)<=-p[i].h){
                h++;
            }
            int pos=q[h];
            dp[i][j]=dp[pos][j-1]+(s[i]-s[pos])-sw[pos]*(p[pos].h-p[i].h);
            while(h<t && slope(q[t-1],q[t],j-1)>=slope(q[t-1],i,j-1)){
                t--;
            }
            q[++t]=i;
        }
    }
    printf("%lld\n",dp[n][k]);
    return 0;
}
