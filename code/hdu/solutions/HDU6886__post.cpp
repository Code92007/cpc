#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
#define fi first
#define se second
typedef unsigned long long ull;
int t,a[4][4],c,non;
P now[15];
int main(){
    scanf("%d",&t);
    while(t--){
        non=0;
        c=0;
        for(int i=1;i<=3;++i){
            for(int j=1;j<=3;++j){
                scanf("%d",&a[i][j]);
                now[++c]=P(i,j);
            }
        }
        for(int i=1;i<=c;++i){
            for(int j=1;j<=c;++j){
                if(i==j)continue;
                if(now[i].fi==now[j].fi || now[i].se==now[j].se)continue;
                int nim=0;
                for(int k=1;k<=3;++k){
                    for(int l=1;l<=3;++l){
                        if(P(k,l)==now[i] || P(k,l)==now[j])continue;
                        if(k==now[i].fi || k==now[j].fi || l==now[i].se || l==now[j].se){
                            nim^=(a[k][l]-1);
                        }
                        else{
                            nim^=a[k][l];
                        }
                    }
                }
                //printf("(%d,%d) (%d,%d) nim:%d\n",now[i].fi,now[i].se,now[j].fi,now[j].se,nim);
                if(nim==0){
                    non++;
                    break;
                }
            }
        }
        printf("%d\n",9-non);
    }
    return 0;
}
