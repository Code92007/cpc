#include<bits/stdc++.h>
using namespace std;
const int N=3e5+10;
int n,q,v,mod,a[N],b[N],fib[N],l,r,zero;
char s[5];
void cal(int pos,int v){
    zero-=(b[pos]!=0);
    b[pos]=(b[pos]+v)%mod;
    zero+=(b[pos]!=0);
}
int main(){
    scanf("%d%d%d",&n,&q,&mod);
    fib[1]=1;
    for(int i=2;i<=n+1;++i){
        fib[i]=(fib[i-1]+fib[i-2])%mod;
        scanf("%d",&a[i]);
    }
    for(int i=2;i<=n+1;++i){
        scanf("%d",&v);
        a[i]=(a[i]-v)%mod;
        b[i]=((a[i]-a[i-1])%mod-a[i-2])%mod;
        zero+=(b[i]!=0);
    }
    for(int i=n+2;i<=n+3;++i){
        b[i]=((a[i]-a[i-1])%mod-a[i-2])%mod;
        zero+=(b[i]!=0);
    }
    while(q--){
        scanf("%s%d%d",s,&l,&r);
        l++;r++;
        int sg=(s[0]=='A'?1:-1);
        cal(l,sg);
        cal(r+1,-sg*(fib[r-l]+fib[r-l+1])%mod);
        cal(r+2,-sg*fib[r-l+1]);
        puts(!zero?"YES":"NO");
    }
    return 0;
}
