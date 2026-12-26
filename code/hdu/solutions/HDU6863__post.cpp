#include<bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
namespace RA{
    int rnd(int p){return 1ll*rand()*rand()%p;}
    int rnd(int L,int R){return rnd(R-L+1)+L;}
}
const int N=5e6+5,K=3,M=1e7+5;
const ll bs=29;
int t,n,c;
int hs[K][N],pw[K][N],tong[M];
char s[N];
int mod[K] = {
    //1000003,
    //1000037,
    2000039,
    5000011,
    7000061
};
void init(){
    for(int k=0;k<K;++k){
        pw[k][0]=1;
        for(int i=1;i<N;++i){
            pw[k][i]=pw[k][i-1]*bs%mod[k];
        }
    }
}
int Hs(int k,int l,int r){//第k个模数[l,r]的值
    return (hs[k][r]-1ll*hs[k][l-1]*pw[k][r-l+1]%mod[k]+mod[k])%mod[k];
}
bool check(int k,int d){
    ++c;//第c次检验
    int now=Hs(k,1,d);
    tong[now]=c;
    for(int i=1;i<d;++i){//把循环节都插入桶里标记
        int v=(s[i]-'a'+1);
        now=((now-1ll*v*pw[k][d-1]%mod[k]+mod[k])%mod[k]*bs%mod[k]+v)%mod[k];//将第i个字母从开头去掉 并在末尾添加
        tong[now]=c;
    }
    for(int i=1;i+d-1<=n;i+=d){//O(1)检验每个位置
        now=Hs(k,i,i+d-1);
        if(tong[now]!=c){
            return 0;
        }
    }
    return 1;
}
bool solve(){
    scanf("%d%s",&n,s+1);
    for(int k=0;k<K;++k){
        for(int i=1;i<=n;++i){
            int v=s[i]-'a'+1;
            hs[k][i]=(hs[k][i-1]*bs+v)%mod[k];
        }
    }
    for(int d=1;d<n;++d){
        if(n%d)continue;
        bool ok=1;
        for(int k=0;k<K;++k){
            if(!check(k,d)){
                ok=0;
                break;
            }
        }
        //printf("d:%d\n",d);
        if(ok){
            return 1;
        }
    }
    return 0;
}
int main(){
    init();
    scanf("%d",&t);
    while(t--){
        puts(solve()?"Yes":"No");
    }
    return 0;
}
