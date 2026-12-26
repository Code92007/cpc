struct Digit{
    ll n,dp[63][2];
    ll dfs(int i,int p,bool lim){
        if(i<0)return 1;
        ll &w=dp[i][p];
        if(!lim && w!=-1)return w;
        int up=lim?(n>>i&1):1;
        ll ans=0;
        for(int j=0;j<=up;++j){
            if(p && j)continue;
            ans+=dfs(i-1,j,lim && j==up);
        }
        if(!lim)w=ans;
        return ans;
    }
    ll count(ll x){
        if(x<0)return 0;
        n=x;
        memset(dp,-1,sizeof dp);
        return dfs(62,0,1);
    }
};
