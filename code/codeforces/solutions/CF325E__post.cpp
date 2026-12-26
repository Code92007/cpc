#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
int n, nxt[N], fa[N];
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
void unite(int x, int y) {
    x = find(x), y = find(y);
    if (x != y) fa[x] = y;
}
int main() {
    cin >> n;
    if (n & 1) {
        cout << -1 << endl;
        return 0;
    }
    for (int i = 0; i < n; i++) fa[i] = i;
    for (int i = 0; i < n / 2; i++) {
        nxt[i] = 2 * i;
        nxt[i + n / 2] = 2 * i + 1;
        unite(i, nxt[i]);
        unite(i + n / 2, nxt[i + n / 2]);
    }
    for (int i = 0; i < n / 2; i++) {
        if (find(i) != find(i + n / 2)) {
            swap(nxt[i], nxt[i + n / 2]);
            unite(i, i + n / 2);
        }
    }
    int cur = 0;
    for (int i = 0; i < n; i++) {
        cout << cur << " ";
        cur = nxt[cur];
    }
    cout << 0 << endl;
    return 0;
}
