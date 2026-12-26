#include<bits/stdc++.h>
using namespace std;
/*
 *  Steiner Tree：求，使得指定K个点连通的生成树的最小总权值
 *  st[i] 表示顶点i的标记值，如果i是指定集合内第m(0<=m<K)个点，则st[i]=1<<m
 *  endSt=1<<K,这里K用tot表示
 *  dp[i][state] 表示以i为根，连通状态为state的生成树值
 */
const int N=35;
const int M=1e3+10;
const int K=9;
int p[N],s[N];
int dp[N][1<<K],st[N],endSt;
int ans[1<<K];
int n,m;
int u,v,num,cost;
int head[N],nex[M<<1],V[M<<1],W[M<<1],cnt;
bool vis[N][1<<K];
queue<int> que;
map<string,int>mp;
string rd1,rd2;
void add(int u,int v,int w)
{
	V[++cnt]=v;
	W[cnt]=w;
	nex[cnt]=head[u];
	head[u]=cnt;
}
void initSteinerTree()
{
	mp.clear();
	num=cost=0;
	cnt=0;
	memset(head,0,sizeof head);
	memset(dp,-1,sizeof dp);
	memset(ans,-1,sizeof ans);
	memset(st,0,sizeof st);
    for(int i=1;i<=n;i++)
    memset(vis[i],0,sizeof vis[i]);
    //对每个st[i]赋值 对endSt赋值
}
void input()
{
	for(int i=1;i<=n;++i)
	{
		cin>>rd1;
		mp[rd1]=i;
	}
	for(int i=1;i<=m;++i)
	{
		cin>>rd1>>rd2>>cost;
		u=mp[rd1],v=mp[rd2];
		add(u,v,cost);
		add(v,u,cost);
	}
	for(int i=0;i<4;++i)
	{
		cin>>rd1>>rd2;
		u=mp[rd1];v=mp[rd2];
		st[u]|=1<<i;//一个被询问了两次 所以或
		st[v]|=1<<(i+4);//一个被询问了两次 所以或
	}
    //tot是总的处于集合中的点的数量
    endSt=1<<8;
    for(int i=1;i<=n;i++)
    if(st[i])dp[i][st[i]]=0;
}
void update(int &a,int x)
{
    a=(a>x || a==-1)? x : a;
}
void SPFA(int state)
{
    while(!que.empty())
	{
        int u=que.front();
        que.pop();
        vis[u][state]=false;
        for(int i=head[u];i;i=nex[i])
		{
            int v=V[i];//以v为根 不管v不是所选集合节点还是是
            if(dp[v][st[v]|state]==-1 || dp[v][st[v]|state]>dp[u][state]+W[i])
			{
        	    dp[v][st[v]|state]=dp[u][state]+W[i];
    	        if(st[v]|state!=state || vis[v][state])continue; //只用当前state更新所有根节点i的dp[i][state]的最小值
        	    vis[v][state]=true;
       	 	    que.push(v);
            }
        }
    }
}
void steinerTree()
{
    for(int j=1;j<endSt;j++)
	{
        for(int i=1;i<=n;i++)
		{
            if(st[i] && (st[i]&j)==0) continue;//i要么不是选中集合的点 也就是新加的点 要么是枚举的j集合的子集
            for(int sub=(j-1)&j;sub;sub=(sub-1)&j)
			{
                int x=st[i]|sub,y=st[i]|(j-sub);//sub是j的子集p+以i为根 j-sub是p的补集+以j为根
                if(dp[i][x]!=-1 && dp[i][y]!=-1)
                update(dp[i][j],dp[i][x]+dp[i][y]);//拆成两半枚举
            }
            if(dp[i][j]!=-1)//对于j状态 可以以i为根
            {
            	que.push(i);
				vis[i][j]=true;
			}
        }
        SPFA(j);
    }
}
bool ok(int state)
{
	//判state对应位置是否同时存在或同时不存在
	//return state%17==0;
	int res=0;
	for(int i=0;i<4;++i)
	if(state>>i&1)res^=(1<<i);
	for(int i=4;i<8;++i)
	if(state>>i&1)res^=(1<<(i-4));
	return res==0;
}
void solve()
{
	for(int j=1;j<endSt;++j)
	{
		for(int i=1;i<=n;i++)//枚举根为i 状态j最小值为ans[j]
		if(ok(j)&&dp[i][j]!=-1)
		update(ans[j],dp[i][j]);
	}
	for(int j=1;j<endSt;++j)
	{
		if(!ok(j))continue;
       	for(int sub=(j-1)&j;sub;sub=(sub-1)&j)
		{
         	int x=sub,y=j-sub;//sub是j的子集p+以i为根 j-sub是p的补集+以j为根
			if(!ok(x)||!ok(y))continue;
			if(ans[x]!=-1 && ans[y]!=-1)
           	update(ans[j],ans[x]+ans[y]);//拆成两半枚举
        }
	}
	cout<<ans[endSt-1]<<endl;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	while(cin>>n>>m)
	{
		initSteinerTree();
		input();
		steinerTree();
		solve();
	}
	return 0;
}
