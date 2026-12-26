#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=2e5+10;
int n,p,a[N],num[M],mx,lb,ub;
int main(){
    scanf("%d%d",&n,&p);
    for(int i=0;i<n;++i){
        scanf("%d",&a[i]);
        mx=max(mx,a[i]);
    }
    //mx-n<=x<=mx 偏移量挪动到[0,n]
    for(int i=0;i<n;++i){
        num[max(0,a[i]-(mx-n))]++;
    }
    for(int i=1;i<M;++i){
        num[i]+=num[i-1];
    }
    lb=1;
    //num[n+n] 所以用二倍下标
    for(int i=0;i<n;++i){
        while(num[lb+i]-i<1){
            lb++;
        }
    }
    ub=n;
    for(int i=0;i<n;++i){
        while(ub>0 && num[ub+i]-i>=p){
            ub--;
        }
    }
    if(lb>ub)puts("0");
    else{
        printf("%d\n",ub-lb+1);
        for(int i=lb;i<=ub;++i){
            printf("%d ",i+(mx-n));
        }
    }
    return 0;
}
