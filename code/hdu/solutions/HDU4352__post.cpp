#include<bits/stdc++.h>
using namespace std;
const int N=20,M=(1<<10)+5,K=11;
typedef long long ll;
int t,k,len;
ll l,r,a[N],sz[N][M][K],bit[M];
int g(int st,int x){//把第x位续在LIS的数组里
    for(int i=x;i<=9;++i){
        if(st>>i&1){
            return (st^(1<<i))|(1<<x);//LIS替换一位
        }
    }
    return st|(1<<x);
}
ll dfs(int pos,int st,bool zero,bool lim){
	if(pos==0)return bit[st]==k;
	if(~sz[pos][st][k] && !lim)return sz[pos][st][k];
    ll ret=0;
    int up=lim?a[pos]:9;
    for(int i=0;i<=up;++i){
        int nzero=(zero && i==0);
        ret+=dfs(pos-1,nzero?0:g(st,i),nzero,lim && i==up);
    }
    if(!lim)sz[pos][st][k]=ret;
    return ret;
}

ll part(ll x){
	len=0;
	while(x)a[++len]=x%10,x/=10;
	return dfs(len,0,1,1);
}

int main(){
    for(int i=1;i<M;++i){
        bit[i]=bit[i>>1]+(i&1);
        //printf("i:%d bit:%d\n",i,bit[i]);
    }
    memset(sz,-1,sizeof sz);
    scanf("%d",&t);
    for(int c=1;c<=t;++c){
        scanf("%lld%lld%d",&l,&r,&k);
        printf("Case #%d: %lld\n",c,part(r)-part(l-1));
    }
	return 0;
}
