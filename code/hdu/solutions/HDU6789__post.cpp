#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t,a[3],ans,cnt;
int main(){
    scanf("%d",&t);
    while(t--){
        ans=3000;
        for(int i=0;i<3;++i){
            scanf("%d",&a[i]);
        }
        sort(a,a+3);
        for(int i=0;i<=1000;++i){
            for(int j=0;j<=1000;++j){//02打
                int na=1000-i*a[1]-j*a[2];
                int nb=1000-i*a[0];
                int nc=1000-j*a[0];
                int tmp=i+j;
                //0如果可以把1、2打败 肯定不如其中一个败之后12互殴轮数少 故不用讨论
                if(nc>0 && nb>0){//12打
                    int cnt=min((nc+a[1]-1)/a[1],(nb+a[2]-1)/a[2]);
                    tmp+=cnt;
                    nc-=cnt*a[1];
                    nb-=cnt*a[2];
                }
                //printf("i:%d J:%d tmp:%d\n",i,j,tmp);
                if((nb<=0 && nc<=0) || (nb<=0 && na<=0) || (na<=0 && nc<=0)){
                    ans=min(ans,tmp);
                }
            }
        }
        printf("%d\n",ans);
    }
    return 0;
}
