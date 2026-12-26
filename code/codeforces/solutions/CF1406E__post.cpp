#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,pr[N],c,sum;
bool vis[N],del[N];
int ask(char x,ll y){
    printf("%c %lld\n",x,y);
    fflush(stdout);
    if(x=='C')return 0;
    int v;
    scanf("%d",&v);
    return v;
}
void Del(int x){
    for(int i=x;i<=n;i+=x){
        if(!del[i]){
            sum--;
            del[i]=1;
        }
    }
}
int cal(int x){
    int tot=0;
    for(int i=x;i<=n;i+=x){
        tot+=(!del[i]);
    }
    return tot;
}
int main(){
    scanf("%d",&n);
    sum=n;
    for(int i=2;i<=n;++i){
        if(!vis[i]){
            pr[++c]=i;
        }
        for(ll j=1ll*i*i;j<=n;j+=i){
            vis[j]=1;
        }
    }
    int ans=1,pos;
    for(int i=1;i<=c && 1ll*pr[i]*pr[i]<=n;++i){
        int num=ask('B',pr[i]);
        Del(pr[i]);
        for(ll v=pr[i];v<=n;v*=pr[i]){
            int now=ask('A',v);
            if(now){
                ans*=pr[i];
            }
            else{
                break;
            }
        }
        pos=i;
    }
    int sq=sqrt(n);
    if(ans>sq){
        ask('C',ans);
    }
    else{
        if(ans!=1){
            for(int i=pos+1;i<=c;++i){
                int now=ask('A',pr[i]),tot=cal(pr[i]);
                if(now!=tot){
                    ans*=pr[i];
                    break;
                }
            }
            ask('C',ans);
        }
        else{//ans=一个大素数
            int blk=sqrt(c-pos);
            for(int l=pos+1;l<=c;l+=blk){
                int r=min(l+blk-1,c);
                for(int i=l;i<=r;++i){
                    int now=ask('B',pr[i]);
                    Del(pr[i]);
                }
                int num=ask('A',1);
                if(num!=sum){
                    for(int i=l;i<=r;++i){
                        int now=ask('A',pr[i]),tot=cal(pr[i]);
                        if(now!=tot){
                            ans*=pr[i];
                            break;
                        }
                    }
                    break;
                }
            }
            ask('C',ans);
        }
    }
    return 0;
}
