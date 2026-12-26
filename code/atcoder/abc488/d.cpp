#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+10;
int n,nex[N][20],ans[N];
ll res;
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&nex[i][0]);
    }
    for(int i=1;i<=19;++i){
        for(int j=1;j<=n;++j){
            nex[j][i]=nex[nex[j][i-1]][i-1];
        }
    }
    for(int i=1;i<=n;++i){
        ans[nex[i][19]]++;
    }
    for(int i=1;i<=n;++i){
        res+=1ll*ans[i]*(ans[i]-1)/2;
    }
    printf("%lld\n",res);
    return 0;
}