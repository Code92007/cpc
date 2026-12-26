#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
const int N=2e5+10,MAX_NUM=1e9;

int n,q;
int p,w,l,r,val[N];
ll k;

int Lowbit(int now) {
    return now & -now;
}

struct SegmentTree {
    ll sum;
    int cnt, lson, rson;
} sgt[N * 300];
int sgt_cnt,root[N];
int add_cnt, dec_cnt;
int add_root[N], dec_root[N];

void PushUp(int now) {
    sgt[now].sum = sgt[sgt[now].lson].sum + sgt[sgt[now].rson].sum;
    sgt[now].cnt = sgt[sgt[now].lson].cnt + sgt[sgt[now].rson].cnt;
}

void Updata(int num, int w, int &now, int left = 1, int right = MAX_NUM) {
    if (num < left || right < num) return;
    if (!now) now = ++sgt_cnt;
    if (left == right) {
        sgt[now].sum += w*left;
        sgt[now].cnt += w;
        return;
    }
    int mid = (left + right) >> 1;
    Updata(num, w, sgt[now].lson, left, mid);
    Updata(num, w, sgt[now].rson, mid + 1, right);
    PushUp(now);
}

void Change(int p, int w, bool del=1) {
    if(del){
        for (int i = p; i <= n; i += Lowbit(i)) {
            Updata(val[p], -1, root[i]);
        }
    }
    val[p] = w;
    for (int i = p; i <= n; i += Lowbit(i)) {
        Updata(val[p], 1, root[i]);
    }
}

ll GetSum() {
    ll result = 0;
    rep(i, 1, add_cnt) result += sgt[add_root[i]].sum;
    rep(i, 1, dec_cnt) result -= sgt[dec_root[i]].sum;
    return result;
}

ll GetSumRight() {
    ll result = 0;
    rep(i, 1, add_cnt) result += sgt[sgt[add_root[i]].rson].sum;
    rep(i, 1, dec_cnt) result -= sgt[sgt[dec_root[i]].rson].sum;
    return result;
}

int GetCountRight() {
    int result = 0;
    rep(i, 1, add_cnt) result += sgt[sgt[add_root[i]].rson].cnt;
    rep(i, 1, dec_cnt) result -= sgt[sgt[dec_root[i]].rson].cnt;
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

int QueryKth(ll need, int left = 1, int right = MAX_NUM) {
    if (left == right){
        return (need+left-1)/left;
    }
    int mid = (left + right) >> 1;
    ll sum = GetSumRight();
    int num = GetCountRight();
    if (sum >= need) {
        GetRootRight();
        return QueryKth(need, mid + 1, right);
    }
    GetRootLeft();
    return num + QueryKth(need - sum, left, mid);
}

void op(int pos,int w,int l,int r,ll k) {
    Change(pos,w);
    add_cnt = dec_cnt = 0;
    for (int i = r; i; i -= Lowbit(i)) add_root[++add_cnt] = root[i];
    for (int i = l-1; i; i -= Lowbit(i)) dec_root[++dec_cnt] = root[i];
    //printf("sum:%lld\n",GetSum());
    if (GetSum() < k) {
        puts("-1");
        return;
    }
    printf("%d\n", QueryKth(k));
}

int main(){
    sci(n),sci(q);
    rep(i,1,n){
        sci(val[i]);
        Change(i, val[i], 0);
    }
    rep(i,1,q){
        sci(p),sci(w),sci(l),sci(r);
        scanf("%lld",&k);
        op(p,w,l,r,k);
    }
    return 0;
}
