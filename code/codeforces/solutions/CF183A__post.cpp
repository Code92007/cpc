#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long a = 0, b = 0;
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;

        if (s == "UL" || s == "DR") {
            ++a;  // u = x + y 的符号可以自由选择
        } else if (s == "UR" || s == "DL") {
            ++b;  // v = x - y 的符号可以自由选择
        } else {  // ULDR
            ++a;
            ++b;
        }
    }

    cout << (a + 1) * (b + 1) << '\n';
    return 0;
}
