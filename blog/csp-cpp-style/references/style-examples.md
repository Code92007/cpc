# CSP 源码参照

从多个已确认的源码中按题型选参照，并继续遵循 SKILL.md 的码风细则。CSP 样例覆盖多种实现结构。长春 L 是用户亲手写的补充范例，对照多组二进制串的读入与扫描时使用。CSP 样例文件核对自 `Code92007/csp` 的 `f9789d0`，本机可在 `~/Documents/csp-20261207` 查看，后续提交 `e094c11` 中这些参照文件的内容相同。

| 场景 | 对照时关注 |
| --- | --- |
| [长春 L](changchun-l.cpp) | `main` 每轮直接读入，`sol()` 处理该组。全局字符缓冲和变长的 `w` 同时存在，`w.clear()` 每轮重置。 |
| [CSP 202609A](https://github.com/Code92007/csp/blob/f9789d0/202609/A.cpp)、[202609B](https://github.com/Code92007/csp/blob/f9789d0/202609/B.cpp) | 已知小数位的读入、定长数组、需要时的短中间量和 `INF`。 |
| [CSP 202609C](https://github.com/Code92007/csp/blob/f9789d0/202609/C.cpp)、[202509B](https://github.com/Code92007/csp/blob/f9789d0/202509/B.cpp) | 循环展开，短跳转或单句分支可以写在条件后，`else` 独立成行。 |
| [CSP 202509C](https://github.com/Code92007/csp/blob/f9789d0/202509/C.cpp)、[202512A](https://github.com/Code92007/csp/blob/f9789d0/202512/A.cpp) | 字符串解析保留 `string`，长期容器与本轮局部容器按各自生命周期组织。 |

## 长春 L 的实际修正

原批量版用 `bool read(string&s)` 把字符缓冲拷贝到每组新建的 `string`，调用方没有用返回值。用户版的输入是约束内的二进制串，直接用 `scanf("%s",s+1)`，扫描也直接访问 `s`。变量名 `p`、`mx`、`one` 对应最大块位置、块大小和剩余的 `1` 数。两端是否扣减各写一条，再返回答案。完整示例保留用户当时给出的代码。 [长春 L 源码](changchun-l.cpp)

这个案例的核对点是读入是否直接、共享状态何时清理、分支能否一眼核对，以及源码与题解是否一致。另用 CSP 单测样例校准 `sol()` 的适用范围，用带解析的样例校准 `string` 的适用范围。

CSP 项目本身的同步和验证入口见仓库约定。早期 `.clang-format` 的短分支展开选项和后续源码有差异，批量使用格式化器时以对应样例复查输出。 [项目 AGENTS.md](https://github.com/Code92007/csp/blob/f9789d0/AGENTS.md)
