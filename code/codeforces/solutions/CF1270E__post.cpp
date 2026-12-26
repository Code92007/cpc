#include<bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
const int N=1e3+10,off=1e6;
int n,x[N],y[N],cnt[2][2];
vector<int>ans;
void out(vector<int> &x){
    printf("%d\n",(int)x.size());
    for(int y:x){
        printf("%d ",y);
    }
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d%d",&x[i],&y[i]);
        x[i]+=off;y[i]+=off;
    }
    while(1){
        memset(cnt,0,sizeof cnt);
        for(int i=1;i<=n;++i){
            cnt[x[i]%2][y[i]%2]++;
        }
        //存在和为偶 和为奇
        if(cnt[0][0]+cnt[1][1]>0 && cnt[0][1]+cnt[1][0]>0){
            for(int i=1;i<=n;++i){
                if((x[i]+y[i])%2){
                    ans.pb(i);
                }
            }
            out(ans);
            break;
        }
        //存在两奇 或两偶
        if(cnt[0][0]+cnt[0][1]>0 && cnt[1][1]+cnt[1][0]>0){
            for(int i=1;i<=n;++i){
                if(x[i]%2){
                    ans.pb(i);
                }
            }
            out(ans);
            break;
        }
        //说明只有一种 若cnt[a][b]>0 则(x[i]-a)/2 (y[i]-b)/2恰能整除
        //这样递归下去 因为两两不同 且坐标只有2e6 必能在1e3 log2e6步内结束
        for(int i=1;i<=n;++i){
            x[i]/=2;y[i]/=2;
        }
    }
    return 0;
}
