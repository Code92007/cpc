#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+10;
int n,sum[N];
char s[N];
int main(){
    scanf("%d%s",&n,s+1);
    for(int i=1;i<=n;++i){
        int w=s[i]-'0';
        sum[i]=sum[i-1]+w;
    }
    int one=sum[n],ans=0;
    for(int i=one;i<=n;++i){
        int x=sum[i]-sum[i-one];
        ans=max(ans,x);
    }
    printf("%d\n",one-ans);
    return 0;
}