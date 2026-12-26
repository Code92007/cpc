#include <bits/stdc++.h>
using namespace std;
const int maxn=512345;
int n,c[maxn],Q,l[maxn],p[33],q[33],res[maxn];
vector<int> g[maxn];
int main()
{
    scanf("%d",&n);
    for (int i=1;i<=n;++i) scanf("%d",&c[i]);
    scanf("%d",&Q);
    for (int i=0;i<Q;++i) {
        int r;scanf("%d%d",&l[i],&r);
        g[r].push_back(i);//强制基数排序
    }
    for (int t=1;t<=n;++t) {//按右端点增序插入
        int x=c[t],r=t;
        for (int i=30;~i;--i) if (x>>i&1) {
            if (!p[i]) {
                p[i]=x;
                q[i]=r;//异或线性基的下标 尽量靠右
                break;
            }
            if (q[i]<r) {//把一个r更大的线性基留在这里 原来的向低位找
                swap(p[i],x);
                swap(q[i],r);
            }
            x^=p[i];
        }
        for (int o=0;o<(int)g[t].size();++o) {
            int k=g[t][o];//t对应的第k个询问
            for (int i=30;~i;--i) if (q[i]>=l[k])//异或线性基的右界一定小于等于当前r 大于询问左界即合法
                res[k]=max(res[k],res[k]^p[i]);
        }
    }
    for (int i=0;i<Q;++i) printf("%d\n",res[i]);
    return 0;
}
