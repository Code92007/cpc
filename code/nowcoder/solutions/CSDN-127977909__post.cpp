#include<bits/stdc++.h>
using namespace std;
int T,n;
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=2;i<=n/2;i++){
            for(int j=1;j<i;j++){
                printf("%d %d\n",j,i);
            }
        }
        for(int i=n/2+1;i<n;i++){
            for(int j=1;j<=n-i;j++){
                printf("%d %d\n",j,i);
            }
        }
        for(int i=1;i<=n/2;i++){
            for(int j=n-i+1;j<=n;j++){
                printf("%d %d\n",i,j);
            }
        }
        for(int i=n/2+1;i<n;i++){
            for(int j=i+1;j<=n;j++){
                printf("%d %d\n",i,j);
            }
        }
    }
    return 0;
}
