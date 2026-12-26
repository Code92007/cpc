#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int T,n,a[N];
void sol(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    int cnt=0,sum=0;
    bool ok=true;
    for(int i=1;i<=n;++i){
        int b;
        scanf("%d",&b);
        if(b==0)sum^=a[i];
        else if(b==1){
            if(a[i]>1){
                ++cnt;
                sum^=(a[i]%2==0);
            }
            else sum^=1;
        }
        else{
            if(a[i]&1)ok=false;
            else ++cnt;
        }
    }
    if(!ok || cnt>1)puts("Bob");
    else if(!cnt)puts(sum?"Alice":"Bob");
    else puts(sum?"Bob":"Alice");
}
int main(){
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
