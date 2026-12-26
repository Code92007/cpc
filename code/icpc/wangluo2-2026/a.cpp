#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using std::cin, std::cout;

#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define F2(i, a, b) for (int i = (a); i < (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)

void Solve();

int main() {
    cin.sync_with_stdio(false);
    cin.tie(nullptr);
    Solve();
    return 0;
}

const int MN = 200005;
const int M = 20;

int n;

// bas0：当前空间 W 的线性基；siz0：dim(W)。
int bas0[M], siz0;

// bas1：临时空间 W + L_i 的线性基；siz1：它的维数。
int bas1[M], siz1;

// sss[i] 保存原集合 S_i，basi[i] 保存 span(S_i) 的一组基。
std::vector<int> sss[MN];
std::vector<int> basi[MN];

void Solve() {
    int input_m;
    cin >> n >> input_m;

    // 预处理每个 L_i = span(S_i) 的线性基。
    // 此时暂时借用 bas0 作为工作数组，每处理完一个集合就清空。
    F(i, 1, n) {
        int c;
        cin >> c;

        std::vector<int> seq(c);
        for (int &x : seq)
            cin >> x;
        sss[i] = seq;

        for (int x : seq) {
            dF(j, M - 1, 0) {
                if ((x >> j & 1) == 0)
                    continue;

                if (bas0[j]) {
                    x ^= bas0[j];
                } else {
                    bas0[j] = x;
                    ++siz0;
                    break;
                }
            }
        }

        F2(j, 0, M) {
            if (bas0[j])
                basi[i].push_back(bas0[j]);
        }

        F2(j, 0, M)
            bas0[j] = 0;
        siz0 = 0;
    }

    // 从零空间开始，不断扩张 W，直到达到固定点。
    while (true) {
        int original_size = siz0;

        F(i, 1, n) {
            const auto &seq = sss[i];

            // bas1 = span(bas0, basi[i]) = W + L_i。
            F2(j, 0, M)
                bas1[j] = bas0[j];
            siz1 = siz0;

            for (int x : basi[i]) {
                dF(j, M - 1, 0) {
                    if ((x >> j & 1) == 0)
                        continue;

                    if (bas1[j]) {
                        x ^= bas1[j];
                    } else {
                        bas1[j] = x;
                        ++siz1;
                        break;
                    }
                }
            }

            // L_i 已包含在 W 中，此时 W + L_i = W，不会产生新向量。
            if (siz1 == siz0)
                continue;

            static bool vis[1 << M];
            static int val[1 << M];

            // 标记 W + L_i 中的所有非零向量。
            {
                int t = 0, tx = 0;
                F2(j, 0, M) {
                    if (bas1[j]) {
                        t |= 1 << j;
                        tx ^= bas1[j];
                        val[1 << j] = tx;
                    }
                }

                for (int s = t, x = tx; s;
                     x ^= val[s & -s], s = (s - 1) & t) {
                    vis[x] = true;
                }
            }

            // 去掉 W 中的向量。
            {
                int t = 0, tx = 0;
                F2(j, 0, M) {
                    if (bas0[j]) {
                        t |= 1 << j;
                        tx ^= bas0[j];
                        val[1 << j] = tx;
                    }
                }

                for (int s = t, x = tx; s;
                     x ^= val[s & -s], s = (s - 1) & t) {
                    vis[x] = false;
                }
            }

            // 再去掉原集合 S_i 中的向量。
            // 此时 vis[x] 为真当且仅当 x 属于
            // (W + L_i) \ (W 并 S_i)。
            for (int x : seq)
                vis[x] = false;

            // 把所有新发现的必选向量加入 W 的线性基。
            {
                int t = 0, tx = 0;
                F2(j, 0, M) {
                    if (bas1[j]) {
                        t |= 1 << j;
                        tx ^= bas1[j];
                        val[1 << j] = tx;
                    }
                }

                for (int s = t, x = tx; s;
                     x ^= val[s & -s], s = (s - 1) & t) {
                    int original_x = x;

                    if (vis[x]) {
                        dF(j, M - 1, 0) {
                            if ((x >> j & 1) == 0)
                                continue;

                            if (bas0[j]) {
                                x ^= bas0[j];
                            } else {
                                bas0[j] = x;
                                ++siz0;
                                break;
                            }
                        }

                        vis[x] = false;
                    }

                    // 消元修改了 x，恢复枚举器维护的原始状态。
                    x = original_x;
                }
            }
        }

        if (siz0 == original_size)
            break;
    }

    static int num[1 << M];

    // 对每个 x in W，先令 num[x] = n。
    {
        int t = 0;
        F2(j, 0, M) {
            if (bas0[j])
                t |= 1 << j;
        }

        for (int s = t; s; s = (s - 1) & t) {
            int x = 0;
            F2(j, 0, M) {
                if (s >> j & 1)
                    x ^= bas0[j];
            }
            num[x] = n;
        }

        // 上面的非空子集枚举不会得到零向量。
        num[0] = n;
    }

    // 对每个原本包含 x 的集合减一。
    // 因而 x in W 时，num[x] 表示有多少个集合缺少 x。
    F(i, 1, n) {
        for (int x : sss[i])
            --num[x];
    }

    std::vector<int> ans;
    F2(x, 0, 1 << M) {
        if (num[x] > 0)
            ans.push_back(x);
    }

    cout << static_cast<int>(ans.size()) << '\n';
    F2(i, 0, static_cast<int>(ans.size())) {
        cout << ans[i] << " \n"[i + 1 == static_cast<int>(ans.size())];
    }
}
