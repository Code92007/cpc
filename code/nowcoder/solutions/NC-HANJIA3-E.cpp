#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10;
int t,n,m,a[N];
ll x;

void sol(){
    scanf("%d%d%lld",&n,&m,&x);
    ll d=x-1ll*n*(n-1)/2;
    if(d<0 || m<n-1 || m>1ll*n*(n-1)/2){
        puts("NO");
        return;
    }
    for(int i=n-1;i>=1;--i){
        int r=min(1ll*i*(i-1)/2+1,1ll*m-n+1+i);
        int w=min(d,1ll*r-i);
        d-=w;
        a[i]=i+w;
    }
    if(d){
        puts("NO");
        return;
    }
    puts("YES");
    int k=1,u=1,v=3;
    for(int i=1;i<=m;++i){
        if(k<n && a[k]==i){
            printf("%d %d %d\n",k,k+1,i);
            k++;
        }
        else{
            printf("%d %d %d\n",u,v,i);
            u++;
            if(u==v-1)u=1,v++;
        }
    }
}

int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
