#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,l,d;
double p[N],f[N];

int main(){
    scanf("%d%d%d",&n,&l,&d);
    p[0]=1;
    double sum=1;
    for(int i=1;i<=min(n,l+d-1);++i){
        p[i]=sum/d;
        if(i<l)sum+=p[i];
        if(i>=d)sum-=p[i-d];
    }

    double stop=1;//即g[i]
    sum=0;
    for(int i=n;i>=0;--i){
        if(i>=l)stop-=p[i];
        f[i]=max(stop,sum/d);
        sum+=f[i];
        if(i+d<=n)sum-=f[i+d];
    }
    printf("%.15lf\n",f[0]);
    return 0;
}
