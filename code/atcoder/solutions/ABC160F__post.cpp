#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb push_back
const int N=2e5+10,mod=1e9+7;
vector<int>e[N];
int sz[N],n,u,v;
ll dp[N],fac[N],Finv[N],inv[N],ans[N];
ll modpow(ll x,ll n,ll mod)
{
	ll res=1;
	for(;n;x=x*x%mod,n/=2)
	if(n&1)res=res*x%mod;
	return res;
}
ll get_inv(ll x)
{
    return modpow(x,mod-2,mod);
}
void init(int n)//n<N
{
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=((mod-mod/i)*inv[mod%i])%mod;
	fac[0]=Finv[0]=1;
	for(int i=1;i<=n;++i)fac[i]=fac[i-1]*i%mod,Finv[i]=Finv[i-1]*inv[i]%mod;
	//Finv[n]=modpow(jc[n],mod-2,mod);
	//for(int i=n-1;i>=1;--i)Finv[i]=Finv[i+1]*(i+1)%mod;
}
//视具体情况更改link/cut/leaf函数
void dp_link(int rt1,int rt2)
{
	//因sz发生变化 除掉原来的(sz-1)! 乘上新的(sz-1)!
    dp[rt1]=dp[rt1]*Finv[sz[rt1]-1]%mod;
    sz[rt1]+=sz[rt2];
    dp[rt1]=dp[rt1]*fac[sz[rt1]-1]%mod;
    //乘上dp[rt2]/(sz[rt2]!)
    dp[rt1]=dp[rt1]*Finv[sz[rt2]]%mod;
    dp[rt1]=dp[rt1]*dp[rt2]%mod;
}
void dp_cut(int rt1,int rt2)
{
	//因sz发生变化 除掉原来的(sz-1)! 乘上新的(sz-1)!
    dp[rt1]=dp[rt1]*Finv[sz[rt1]-1]%mod;
    sz[rt1]-=sz[rt2];
    dp[rt1]=dp[rt1]*fac[sz[rt1]-1]%mod;
    //除掉dp[rt2]/(sz[rt2!]
    dp[rt1]=dp[rt1]*fac[sz[rt2]]%mod;
    dp[rt1]=dp[rt1]*get_inv(dp[rt2])%mod;
}
void get_leaf(int rt)
{
    sz[rt]=1;
    dp[rt]=1;
}
///-----------------------------
void change_rt(int rt1,int rt2)//把根从rt1切换到rt2
{
    dp_cut(rt1,rt2);// 使rt1失去儿子rt2
    dp_link(rt2,rt1);//使rt2加上儿子rt1
}
void dp_dfs(int x,int fa)
{
    get_leaf(x);
    for(auto &i:e[x])
    {
        if(i!=fa)
        {
            dp_dfs(i,x);
            dp_link(x,i);//回溯时 把x挂到i上
        }
    }
    return;
}
void dfs(int x,int fa)
{
    ans[x]=dp[x];
    for(auto &i:e[x])
    {
        if(i!=fa)
        {
            change_rt(x,i);//根从x换到i
            dfs(i,x);
            change_rt(i,x);//回溯 把根换回来
        }
    }
    return;
}
int main()
{
    scanf("%d",&n);
    init(200000);
    for(int i=1;i<n;++i)
    {
        scanf("%d %d",&u,&v);
        e[u].pb(v),e[v].pb(u);
    }
    dp_dfs(1,-1);
    dfs(1,-1);
    for(int i=1;i<=n;++i)
    {
        printf("%lld\n",ans[i]);
    }
    return 0;
}
