#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using pii = pair<int, int>;

int dig(int x, int y) {
    cout << "DIG " << x + 1 << " " << y + 1 << endl;
    int c;
    cin >> c;
    return c;
}

int scan(int x, int y) {
    cout << "SCAN " << x + 1 << " " << y + 1 << endl;
    int c;
    cin >> c;
    return c;
}

void run() {
    int n, m;
    cin >> n >> m;
    int s1 = scan(0, 0), s2 = scan(n - 1, 0);
    int yy = (s1 + s2 - 2 * (n - 1)) / 2, xx = s1 - yy;
    int s3 = scan(xx / 2, 0), s4 = scan(0, yy / 2);
    int dx = s3 - yy, dy = s4 - xx;
    int x = (xx - dx) / 2, y = (yy - dy) / 2;
    if (dig(x, y)) {
        dig(x + dx, y + dy);
    } else {
        dig(x + dx, y);
        dig(x, y + dy);
    }
}

int main() {
    // ios::sync_with_stdio(0);
    // cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) {
        run();
    }
    return 0;
}
