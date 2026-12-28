#include<bits/stdc++.h>
using namespace std;

const int N=3005,K=30,M=5e8;
int n,a[N],b[N],c[K],s[N],S;
char str[N];

int main(){
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        scanf("%d",&a[i]);
    }
    for(int i=0;i<n;++i){
        scanf("%d",&b[i]);
    }
    c[0]=M;
    for(int j=0;j<28;++j){
        c[j+1]=c[j]+(1<<j);
    }
    c[29]=c[28]-(1<<28);
    for(int i=0;i<n;++i){
        if((a[i]^b[i])&1){
            puts("No");
            return 0;
        }
        int x=a[i];
        if(1ll*(x-M)*(b[i]-M)<0){
            x=2*M-x;
            s[i]=1;
        }
        int t=(b[i]-x)/2;
        if(t<0)t+=1<<29;
        s[i]^=t^(t<<1);
        S|=s[i];
    }
    puts("Yes");
    printf("%d\n",__builtin_popcount(S));
    for(int j=0;j<K;++j){
        if(!(S>>j&1))continue;
        for(int i=0;i<n;++i){
            str[i]=(s[i]>>j&1)?'o':'x';
        }
        printf("%d %s\n",c[j],str);
    }
    return 0;
}
