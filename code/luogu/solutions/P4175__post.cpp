#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
typedef array<ll,3> A;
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

const int MAXN = 4e5 + 7;
const int MAX_NUM = 1e8;

int N, M;
int val[MAXN];
int edge_head[MAXN], edge_cnt;
struct Edge {
    int to, next;
} edge[MAXN];

int kth_father[MAXN][25];
bool visit[MAXN];
int deep[MAXN], father[MAXN];
int tree_size[MAXN];
int dfs[MAXN], dfs_cnt;
int id[MAXN];

struct SegmentTree {
    int sum, lson, rson;
} sgt[MAXN * 32];
int sgt_cnt;
int root[MAXN];

int add_cnt, dec_cnt;
int add_root[MAXN], dec_root[MAXN];

void AddEdge(int form, int to) {
    edge[++edge_cnt].to = to;
    edge[edge_cnt].next = edge_head[form];
    edge_head[form] = edge_cnt;
}

int Lowbit(int now) {
    return now & -now;
}

void DFS(int now) {
    deep[now] = deep[father[now]] + 1;
    kth_father[now][0] = father[now];
    tree_size[now] = 1;
    dfs[++dfs_cnt] = now;
    id[now] = dfs_cnt;
    rep(i, 0, 22) {
        kth_father[now][i + 1] = kth_father[kth_father[now][i]][i];
    }
    for (int i_edge = edge_head[now]; i_edge; i_edge = edge[i_edge].next) {
        int to = edge[i_edge].to;
        if (father[now] != to) {
            father[to] = now;
            DFS(to);
            tree_size[now] += tree_size[to];
        }
    }
}

int LCA(int x, int y) {
    if (deep[x] < deep[y]) swap(x, y);
    per(i, 22, 0) {
        if (deep[kth_father[x][i]] >= deep[y]) {
            x = kth_father[x][i];
        }
        if (x == y) return x;
    }
    per(i, 22, 0) {
        if (kth_father[x][i] != kth_father[y][i]) {
            x = kth_father[x][i];
            y = kth_father[y][i];
        }
    }
    return father[x];
}

void PushUp(int now) {
    sgt[now].sum = sgt[sgt[now].lson].sum + sgt[sgt[now].rson].sum;
}

void Updata(int num, int val, int &now, int left = 1, int right = MAX_NUM) {
    if (num < left || right < num) return;
    if (!now) now = ++sgt_cnt;
    if (left == right) {
        sgt[now].sum += val;
        return;
    }
    int mid = (left + right) >> 1;
    Updata(num, val, sgt[now].lson, left, mid);
    Updata(num, val, sgt[now].rson, mid + 1, right);
    PushUp(now);
}

void Change(int p, int w, int check = 1) {
    int left = id[p], right = id[p] + tree_size[p] - 1;
    if (check) {
        for (int i = left; i <= N; i += Lowbit(i)) {
            Updata(val[p], -1, root[i]);
        }
        for (int i = right + 1; i <= N; i += Lowbit(i)) {
            Updata(val[p], 1, root[i]);
        }
        val[p] = w;
    }
    for (int i = left; i <= N; i += Lowbit(i)) {
        Updata(val[p], 1, root[i]);
    }
    for (int i = right + 1; i <= N; i += Lowbit(i)) {
        Updata(val[p], -1, root[i]);
    }
}

int GetSum() {
    int result = 0;
    rep(i, 1, add_cnt) result += sgt[add_root[i]].sum;
    rep(i, 1, dec_cnt) result -= sgt[dec_root[i]].sum;
    return result;
}

int GetSumRight() {
    int result = 0;
    rep(i, 1, add_cnt) result += sgt[sgt[add_root[i]].rson].sum;
    rep(i, 1, dec_cnt) result -= sgt[sgt[dec_root[i]].rson].sum;
    return result;
}

void GetRootLeft() {
    rep(i, 1, add_cnt) add_root[i] = sgt[add_root[i]].lson;
    rep(i, 1, dec_cnt) dec_root[i] = sgt[dec_root[i]].lson;
}

void GetRootRight() {
    rep(i, 1, add_cnt) add_root[i] = sgt[add_root[i]].rson;
    rep(i, 1, dec_cnt) dec_root[i] = sgt[dec_root[i]].rson;
}

int QueryKth(int k, int left = 1, int right = MAX_NUM) {
    if (left == right) return left;
    int mid = (left + right) >> 1;
    int sum = GetSumRight();
    if (sum >= k) {
        GetRootRight();
        return QueryKth(k, mid + 1, right);
    }
    GetRootLeft();
    return QueryKth(k - sum, left, mid);
}

void Kth(int u, int v, int k) {
    int lca = LCA(u, v);
    int add_1 = id[u], add_2 = id[v];
    int dec_1 = id[lca], dec_2 = id[father[lca]];
    add_cnt = dec_cnt = 0;
    for (int i = add_1; i; i -= Lowbit(i)) add_root[++add_cnt] = root[i];
    for (int i = add_2; i; i -= Lowbit(i)) add_root[++add_cnt] = root[i];
    for (int i = dec_1; i; i -= Lowbit(i)) dec_root[++dec_cnt] = root[i];
    for (int i = dec_2; i; i -= Lowbit(i)) dec_root[++dec_cnt] = root[i];
    if (GetSum() < k) {
        printf("invalid request!\n");
        return;
    }
    printf("%d\n", QueryKth(k));
}

int main() {
    sci(N); sci(M);
    rep(i, 1, N) sci(val[i]);
    int fa, son;
    rep(i, 1, N - 1) {
        sci(fa); sci(son);
        AddEdge(fa, son);
        AddEdge(son, fa);
    }
    DFS(1);
    rep(i, 1, N) Change(i, val[i], 0);
    int k, x, y;
    rep(i, 1, M) {
        sci(k); sci(x); sci(y);
        if (k == 0) Change(x, y);
        else Kth(x, y, k);
    }
    return 0;
}
