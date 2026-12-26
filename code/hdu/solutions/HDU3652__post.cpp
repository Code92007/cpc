#include<bits/stdc++.h>
using namespace std;
const int N=20,mod=13;
typedef long long ll;
int t,k,len;
//不含13且末尾不是1 不含13且末尾是1 已含13(分别对应状态0 1 2)
ll l,r,a[N],sz[N][3][mod];//dp[i][j][k]:表示i位 当前状态为j 当前余数为k的方案数
ll dfs(int pos,int st,int sum,bool lim){
    //printf("st:%d sum:%d\n",st,sum);
	if(pos==0){
        return st==2 && sum==0;
	}
	if(~sz[pos][st][sum] && !lim)return sz[pos][st][sum];
    ll ret=0;
    int up=lim?a[pos]:9;
    if(st==2){
        for(int i=0;i<=up;++i){
            ret+=dfs(pos-1,st,(sum*10+i)%mod,lim && i==up);
        }
    }
    else if(st==1){
        for(int i=0;i<=up;++i){
            ret+=dfs(pos-1,(i==3?2:(i==1?1:0)),(sum*10+i)%mod,lim && i==up);
        }
    }
    else if(st==0){
        for(int i=0;i<=up;++i){
            ret+=dfs(pos-1,i==1?1:0,(sum*10+i)%mod,lim && i==up);
        }
    }

    if(!lim)sz[pos][st][sum]=ret;
    return ret;
}

ll part(ll x){
	len=0;
	while(x)a[++len]=x%10,x/=10;
	return dfs(len,0,0,1);
}

int main(){
    memset(sz,-1,sizeof sz);
    while(~scanf("%lld",&r)){
        printf("%lld\n",part(r));
    }
	return 0;
}
