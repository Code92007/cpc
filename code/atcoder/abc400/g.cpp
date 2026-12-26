//#include<bits/stdc++.h>
#include<iostream>
using namespace std;
typedef long long ll;
const int N=1e5+10,K=4;
int t,n,k,a[N][3],mx[N],op[N],id[N];
void upd(ll &x,ll y){
    x=max(x,y);
}
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;++i){
            mx[i]=0;
            id[i]=i;
            for(int j=0;j<3;++j){
                scanf("%d",&a[i][j]);
                mx[i]=max(mx[i],a[i][j]);
                if(mx[i]==a[i][j])op[i]=1<<j;
            }
        }
        sort(id+1,id+n+1,[&](int x,int y){
            return mx[x]>mx[y];
        });
        vector<vector<ll>>f(K,vector<ll>(8,-1e18));
        int b=0,m=2*k;
        ll sum=0;
        for(int i=1;i<=m;++i){
            int p=id[i];
            b^=op[p];
            sum+=mx[p];
        }
        f[K-1][b]=sum;
        for(int i=1;i<=m;++i){
            int p=id[i];
            auto g=f;
            for(int j=0;j<K;++j){
                for(int k=0;k<8;++k){
                    if(f[j][k]<0)continue;
                    if(j-1>=0)upd(g[j-1][k^op[p]],f[j][k]-mx[p]);
                    for(int l:{0,1,2}){
                        upd(g[j][k^op[p]^(1<<l)],f[j][k]-mx[p]+a[p][l]);
                    }
                }
            }
            f=g;
        }
        for(int i=m+1;i<=n;++i){
            int p=id[i];
            for(int j=K-2;j>=0;--j){
                for(int k=0;k<8;++k){
                    if(f[j][k]<0)continue;
                    for(int l:{0,1,2}){
                        upd(f[j+1][k^(1<<l)],f[j][k]+a[p][l]);
                    }
                }
            }
        }
        printf("%lld\n",f[K-1][0]);
    }
    return 0;
}