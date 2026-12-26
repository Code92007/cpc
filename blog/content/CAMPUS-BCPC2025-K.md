## 题目

![原文配图](https://pic1.zhimg.com/v2-e801e5e952bcd45797d743c51839add3_r.jpg?source=d16d100b)

## 思路来源

官方题解

## 题解

![原文配图](https://picx.zhimg.com/v2-76f778ecbc1deaaaa075d53d4007ac71_r.jpg?source=d16d100b)

一句话题意，就是1e5个点的树上每个点有个权值，

你需要对于每条边，独立地求，单独割断这条边时，会把树分裂成两半，

从每一半里取一个点权，能得到的最大的异或和的值是多少

首先最大异或和，肯定是一半插到01trie上，另一半去询问

对于点分治后的某个子树v里所在的边，

把它的远根端对应的点的点权，在trie树上询问，

就能得到这一次点分治所在的连通块中，这条边对应的最优解

那还需要自底往上回溯时更新一下，就能得到这条边实际这一轮的所有可能的最优解

对于某一条路径(u,v)来说，（u,v)对于路径上覆盖的这些边都有贡献，

点分治能保证任意的(u,v)在某一轮都被遍历到

复杂度O(nlogn\*logV)

写的时候要注意若干细节，

比如由于01trie是共用的，所以遍历了两次子树，

第一次先往下搜，

第二次把01trie清空后，再：

①u所在连通块全部插入01trie

②v所在子树对应点权在01trie上全部删掉

③统计v答案

④再把v在01trie上加回来

另外注意一个问题，就是这个边的更新方向，

可能不是一开始树边本身从远根端到近根端的方向，

你需要严格按每轮点分治的方向，

比如1-2-3-4-5一条链，

第一次选3做根，查1-2这条树边的答案，是用1号点的点权，在3号点号点所在的连通块（抠掉2号点所在子树内的点的点权后）对应的01trie上查最优异或值的

第二次是1、5做根，这样查1-2这条树边的答案时，实际是用2号点的点权，在1所在的连通块内（抠掉2号点所在子树内的点的点权后）对应的01trie上查最优异或值的

因为更新方向可能有两个方向，所以不能一直沿用一个数组更新后的结果，

需要分开维护，代码中对应ans、res两个数组

另外，代码中的vis[u]对应了u成为分治中心时的时间戳，

之前分治的时候，因为大多数时候都是先把子树搜完，再往下递归

而这次是先往下递归，再搜子树，再往上回溯，

所以需要比较时间戳大小，不能简单的只判用没用过

## 代码

```cpp
#include<iostream>
#include<cstring>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=1e5+10,M=22*N;
int tr[M][2],tot,num[M];

int head[N],cnt;
int vis[N];
int n,a[N],u,v;
int siz,f[N],sz[N],rt;

int res[N],ans[N],dfn;

struct edge{int v,nex,id;}e[2*N];
void add(int u,int v,int id){
    e[++cnt]=edge{v,head[u],id};
    head[u]=cnt;
}
void init1(int n){
	cnt=0;
	for(int i=1;i<=n;++i){
		vis[i]=head[i]=0;
	}
    dfn=0;
}

void init2(){
    tot=0;
    memset(tr[0],0,sizeof tr[0]);
    num[0]=0;
}
void add(int x){
    int rt=0;
	for(int i=20;i>=0;--i){
        int v=x>>i&1;
		if(!tr[rt][v]){
            tr[rt][v]=++tot;
            num[tot]=0;
            memset(tr[tot],0,sizeof tr[tot]);
        }
		rt=tr[rt][v];
        num[rt]++;
	}
}
void del(int x){
    int rt=0;
	for(int i=20;i>=0;--i){
        int v=x>>i&1;
		rt=tr[rt][v];
        num[rt]--;
	}
}
int query(int x){
	int rt=0,ans=0;
	for(int i=20;i>=0;--i){
		int j=(x>>i&1)^1;
		if(num[tr[rt][j]]){
			ans|=(1<<i);
			rt=tr[rt][j];
		}
		else rt=tr[rt][1-j];
	}
	return ans;
}

//找下一次的重心rt
void getrt(int u,int fa,bool op){
	f[u]=0;sz[u]=1;
	for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v;
		if(v==fa||vis[v])continue;
		getrt(v,u,op);
		f[u]=max(f[u],sz[v]);
		sz[u]+=sz[v];
	}
	if(op){
		f[u]=max(f[u],siz-sz[u]);
		if(f[u]<f[rt])rt=u;
	}
}

void cal(int u,int fa,int fid,int op,int now){
    if(op==1){
        add(a[u]);
        //printf("add u:%d au:%d\n",u,a[u]);
    }
    else if(op==-1){
        del(a[u]);
        //printf("del u:%d au:%d\n",u,a[u]);
    }
    else if(op==0){
        //printf("fid:%d au:%d u:%d fa:%d query:%d\n",fid,a[u],u,fa,query(a[u]));
        ans[fid]=query(a[u]);
    }
	for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v,id=e[i].id;
		if(v==fa||(vis[v] && vis[v]<=now))continue;
		cal(v,u,id,op,now);
        if(op==0){
            //printf("fid:%d au:%d query:%d\n",fid,a[u],query(a[u]));
            ans[fid]=max(ans[fid],ans[id]);
        }
    }
    if(op==0){
        res[fid]=max(res[fid],ans[fid]);
    }
}

//计算以u为根的子树的答案
void dfs(int u){
    //printf("rt:%d\n",u);
	vis[u]=++dfn;
	for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v,id=e[i].id;
		if(vis[v] && vis[v]<=vis[u])continue;
        getrt(v,u,0);//获得正确的sz[v]
		siz=sz[v];rt=0;
		getrt(v,u,1);
		dfs(rt);
    }
    init2();
    //1. 把u下所有点全插进去
    cal(u,0,0,1,vis[u]);
    for(int i=head[u];i;i=e[i].nex){
		int v=e[i].v,id=e[i].id;
		if(vis[v] && vis[v]<=vis[u])continue;
        //2. 把v下所有点全删了
        cal(v,u,id,-1,vis[u]);
        //3. 用v下每个点，在01trie上询问答案
        cal(v,u,id,0,vis[u]);
        //4. 把v下所有点再加回来
        cal(v,u,id,1,vis[u]);
	}
}

int main(){
    scanf("%d",&n);
    init1(n);
    init2();
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    for(int i=1;i<n;++i){
        scanf("%d%d",&u,&v);
        add(u,v,i);
        add(v,u,i);
    }
    f[0]=siz=n;
    rt=0;
    getrt(1,0,1);
    //printf("rt:%d\n",rt);
    dfs(rt);
    for(int i=1;i<n;++i){
        printf("%d\n",res[i]);
    }
	return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/1990603884952049250)
