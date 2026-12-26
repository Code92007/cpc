#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string op;
    int n, L;
    cin >> op >> n >> L;

    if (op == "first") {
        string s;
        cin >> s;
        vector<string> grid(n, string(n, '0'));
        int pos = 0;

        for (int r = 0; r + 1 < n; r += 2) {
            int previous = 0;
            for (int c = 0; c < n; ++c) {
                // 每组的最后一列放 0，其余位置依次填消息，填完后补 0。
                int current = 0;
                if (c + 1 < n && pos < L) {
                    current = s[pos++] - '0';
                }
                grid[r][c] = char('0' + current);
                grid[r + 1][c] = char('0' + (current ^ previous));
                previous = current;
            }
        }

        for (const string& row : grid) {
            cout << row << '\n';
        }
    } else {
        vector<string> grid(n);
        for (string& row : grid) {
            cin >> row;
        }

        string answer;
        answer.reserve(L);

        for (int r = 0; r + 1 < n && int(answer.size()) < L; r += 2) {
            int previous = 0;
            for (int c = 0; c + 1 < n && int(answer.size()) < L; ++c) {
                int upper = grid[r][c] - '0';
                int lower = (grid[r + 1][c] - '0') ^ previous;
                int current;

                if (upper == lower) {
                    current = upper;
                } else {
                    // 本列有一个格子被翻转，所以下一列两个格子均未翻转。
                    current = (grid[r][c + 1] - '0')
                            ^ (grid[r + 1][c + 1] - '0');
                }

                answer.push_back(char('0' + current));
                previous = current;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
