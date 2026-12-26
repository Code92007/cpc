### 题目

![原文配图](https://picx.zhimg.com/v2-44f16efe2329ec40b5e03cd40ea3fac9_r.jpg?source=d16d100b)

### 思路来源

群友

### 题解

想到sam的parent树上dp，但是sam的parent树满足祖先关系时，祖先节点对应串是后代对应串的后缀

所以先将两个串reverse，变成前缀限制，

然后如果没有不能包含p的限制的话，这个就等价于在parent树上取点，

使得取的任意两个点都不满足其中一个点是另一个点的祖先

每个点u确定一个长度区间[len[fa[u]]+1,len[u]]，有这么多种选法，记为yes

dp[u]表示考虑子树u的方案，

那么考虑u这个点选不选，选了的话，子树都不能选，方案数为yes，没选的话，子树之间独立，方案为各个子树乘积，方案为no

$dp[u]= yes+ no，no=\Pi_{v\epsilon son[u]} dp[v]$

再考虑加入p限制之后怎么做，两种做法，

一种是用kmp找到所有出现p的endpos，需要把这些位置ban掉，

那么每个位置对于一个节点实际是一个限制

比如区间[3,5]出现了p串，sam上某个节点原来对应的区间是[1,6]，

那么为了不包含[3,5]，需要调整成[4,6]，每个节点都需要做这么一个限制

出现多次时为了不包含显然调成不包含最后一次出现的那个，代码中pre[i]表示≤i时最大的那个能匹配上p串的结尾位置下标（1-based）

怎么找到这个[1,6]，那么就是在sam插入的时候维护一个终止位置pos，

再配合这个节点自带的[len[fa[u]]+1,len[u]]就可以定位

pos代表这个节点对应的最长的串的某一截止位置，记其中一个就可以，因为其他位置也是等价的

另一种做法，考虑trie的扩展，与ac自动机的bfs也类似，

endpos不同，可能在sam上代表不同点，

比如，aba出现ab的串的endpos，可能是{1}，也可能{2}（0-based）

先在sam上找到p这个串对应的节点，

找不到说明没限制，否则，然后类似ac自动机从这个节点往后补字符bfs

在sam上做扩展，每个新得的节点的长度限制是原有节点长度限制+1，

这样被bfs到的点会有额外的长度限制，其他点没有，

再结合每个点u的长度区间[len[fa[u]]+1,len[u]]对上限取min即可

太久不写sam了，其实没必要显式建树dfs后dp，只是这样看起来用到了树形好理解

实际可以按长度基数排序后，从深的遍历到浅的，也就是逆topo序，就是可行的dp方式

### 代码1（sam+kmp+dp）

```cpp
#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
#include<queue>
#include <cstring>
#include <algorithm>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
const int N=1e6+10,mod=998244353;
typedef long long ll;
struct SAM{
    struct NODE{
        int ch[26];
        int len,fa,sz,pos;
        NODE(){memset(ch,0,sizeof(ch));len=fa=sz=pos=0;}
    }dian[N<<1];
    int las=1,tot=1,len,m;
    char s[N],t[N];
    int p,l[N],r[N],dp[N],pre[N];
    vector<int>e[N];
    int nex[N];
    void kmppre(){
        int i=0,j=nex[0]=-1;
        while(i<m){
            while(j!=-1&&t[i]!=t[j])j=nex[j];
            nex[++i]=++j;
        }
    }
    void kmp(){
        int i,j;
        kmppre();
        i=j=0;
        pre[0]=-1;
        while(i<len){
            while(j!=-1&&s[i]!=t[j])j=nex[j];
            i++;j++;
            pre[i]=pre[i-1];
            if(j==m){
                pre[i]=i;
                j=nex[j];
            }
            //printf("i:%d j:%d pre:%d\n",i,j,pre[i]);
        }
    }
    void add(int c,int pos){
        int p=las;
        int np=las=++tot;
        dian[np].pos=pos;
        dian[np].sz=1;
        dian[np].len=dian[p].len+1;
        for(;p&&!dian[p].ch[c];p=dian[p].fa)dian[p].ch[c]=np;
        if(!p)dian[np].fa=1;
        else{
            int q=dian[p].ch[c];
            if(dian[q].len==dian[p].len+1)dian[np].fa=q;
            else{
                int nq=++tot;dian[nq]=dian[q];
                dian[nq].sz=0;
                dian[nq].len=dian[p].len+1;
                dian[q].fa=dian[np].fa=nq;
                for(;p&&dian[p].ch[c]==q;p=dian[p].fa)dian[p].ch[c]=nq;
            }
        }
    }
    void dfs(int u){
        int no=1;
        for(auto &v:e[u]){
            dfs(v);
            no=1ll*no*dp[v]%mod;
        }
        int yes=max(0,r[u]-l[u]+1);
        dp[u]=(no+yes)%mod;
        //printf("u:%d p:%d l:%d r:%d yes:%d no:%d dp:%d\n",u,p,l[u],r[u],yes,no,dp[u]);
    }
    void init(){
        scanf("%s%s",s,t);
        len=strlen(s);
        m=strlen(t);
        reverse(s,s+len);
        reverse(t,t+m);
        for(int i=0;i<len;i++){
            add(s[i]-'a',i);
        }
        kmp();
        for(int i=1;i<=tot;++i){
            e[dian[i].fa].push_back(i);
            l[i]=dian[dian[i].fa].len+1;
            r[i]=dian[i].len;
            int p=dian[i].pos;
            if(~pre[p+1]){
                int L=pre[p+1]-1-m+1;
                r[i]=min(r[i],p-(L+1)+1);//p-pre[p]+m-1
            }
            //printf("i:%d l:%d r:%d\n",i,l[i],r[i]);
        }
        dfs(1);
        int ans=(dp[1]-1+mod)%mod;
        printf("%d\n",ans);
    }
}sam;
int main(){
    sam.init();
    return 0;
}
```

### 代码2（sam+bfs+dp）

```cpp
#include <bits/stdc++.h>

const int N = 5e5 + 5, V = 1e6 + 5, C = 26, mod = 998244353;

int n, ans, lenb[V], f[V];
char s[N], sb[N];

struct SuffixAutomaton {
    int tot, lst, son[V][C], fail[V], len[V], ord[V], buc[N];
    SuffixAutomaton() { tot = lst = 1; memset(son[0], -1, C * 4); }
    void insert(int x) {
        int u = lst; lst = ++tot;
        len[lst] = len[u] + 1;
        for (; son[u][x] == 0; u = fail[u]) son[u][x] = lst;
        if (u == 0) { fail[lst] = 1; return; }
        int v = son[u][x];
        if (len[u] + 1 == len[v]) { fail[lst] = v; return; }
        int w = ++tot;
        len[w] = len[u] + 1; fail[w] = fail[v];
        memcpy(son[w], son[v], C * 4);
        fail[v] = fail[lst] = w;
        for (; son[u][x] == v; u = fail[u]) son[u][x] = w;
    }
    void sort() {
        for (int u = 1; u <= tot; u++) { buc[len[u]]++; }
        for (int i = 1; i <= n; i++) { buc[i] += buc[i - 1]; }
        for (int u = 1; u <= tot; u++) { ord[buc[len[u]]--] = u; }
    }
} sam;

void ban() {
    int u = 1;
    for (int i = 1; sb[i]; i++) {
        u = sam.son[u][sb[i] - 'a'];
        if (u == 0) return;
    }
    lenb[u] = strlen(sb + 1);
    std::queue<int> que;
    que.push(u);
    while (!que.empty()) {
        u = que.front();
        que.pop();
        for (int x = 0; x < 26; x++) {
            int v = sam.son[u][x];
            if (v && lenb[v] > lenb[u] + 1) {
                lenb[v] = lenb[u] + 1;
                que.push(v);
            }
        }
    }
}

int main() {
    scanf("%s%s", s + 1, sb + 1);
    n = strlen(s + 1);
    std::reverse(s + 1, s + n + 1);
    std::reverse(sb + 1, sb + strlen(sb + 1) + 1);
    for (int i = 1; i <= n; i++) sam.insert(s[i] - 'a');
    sam.sort();
    for (int u = 1; u <= sam.tot; u++)
        lenb[u] = 1e9, f[u] = 1;
    ban();
    for (int i = 2; i <= sam.tot; i++) {
        int u = sam.ord[i], fa = sam.fail[u];
        lenb[u] = std::min(lenb[u], lenb[fa]);
    }
    for (int i = sam.tot; i >= 2; i--) {
        int u = sam.ord[i], fa = sam.fail[u];
        f[u] = (f[u] + std::max(0, std::min(lenb[u] - 1, sam.len[u]) - sam.len[fa])) % mod;
        f[fa] = 1ll * f[fa] * f[u] % mod;
    }
    ans = (f[1] + mod - 1) % mod;
    printf("%d\n", ans);
    return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/2071016595405660913)
