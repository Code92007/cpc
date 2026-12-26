#include<bits/stdc++.h>
using namespace std;
const int N=20,M=2e3+10;
typedef long long ll;
int t,k,len;
ll l,r,a[N],sz[N][N][M];//dp[i][j][k]:表示i位 轴为j 当前左边比右边和大k时的方案数
//dp[pos][now][sum]
ll dfs(int pos,int now,int sum,bool lim){
	if(pos==0){
        return !sum;
	}
	if(sum<0){//由于先递增再递减 一旦小于0即无解
        return 0;
	}
	if(~sz[pos][now][sum] && !lim)return sz[pos][now][sum];
    ll ret=0;
    int up=lim?a[pos]:9;
    for(int i=0;i<=up;++i){
        ret+=dfs(pos-1,now,sum+(pos-now)*i,lim && i==up);
    }
    if(!lim)sz[pos][now][sum]=ret;
    return ret;
}

ll part(ll x){
	len=0;
	while(x)a[++len]=x%10,x/=10;
	ll ans=0;
	//枚举轴为[1,len]
	for(int i=len;i>=1;--i){
        ans+=dfs(len,i,0,1);
	}
	return ans-(len-1);//0被记入len次 实际只应被计一次
}

int main(){
    memset(sz,-1,sizeof sz);
    scanf("%d",&t);
    for(int c=1;c<=t;++c){
        scanf("%lld%lld",&l,&r);
        if(l)printf("%lld\n",part(r)-part(l-1));
        else printf("%lld\n",part(r));
    }
	return 0;
}
