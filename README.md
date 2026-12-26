# Yzm007 的 XCPC 博客

[首页](https://code92007.github.io/cpc/) · [题解](https://code92007.github.io/cpc/#/articles) · [代码搜索](https://code92007.github.io/cpc/#/search) · [模板库](https://code92007.github.io/cpc/#/templates) · [题径](https://code92007.github.io/cpc/#/lists) · [做题动态](https://code92007.github.io/cpc/#/activity)

在博客按 `/`、`⌘ K` 或 `Ctrl K` 搜索题号、题名、路径和代码片段。试试 [CF757F](https://code92007.github.io/cpc/#/problem/CF757F) 或 [lower_bound](https://code92007.github.io/cpc/#/search?q=lower_bound&scope=code)。可以按平台筛选、区分大小写、全字匹配，点搜索结果跳到匹配行。仅有提交记录的题会跳转到 OJ。

## 加一道题

1. 在 `code/<平台>/solutions/` 保存源码。用完整题号命名，例如 `code/codeforces/solutions/CF1234A.cpp`，其他解法可取名 `CF1234A__v2.cpp`。在 VS Code 中用 `code/**` 限定搜索范围。
2. 如果有题解，在 `blog/content/CF1234A.md` 写 Markdown，首行写一级标题。公式支持 `$...$` 和 `$$...$$`。未附源码时构建会在页面末尾补入同题源码。附完整程序时请与独立文件保持一致。
3. 可在 [articles.json](blog/data/articles.json) 填写题名、日期、摘要、标签和原文链接。`file` 指定 `code/` 内首选文件，`ids` 可以让一篇题解关联多题，例如 CF1732C1 与 CF1732C2。

常用题号如 `CF757F`、`ABC488E`、`ARC098D`、`P3514`、`QOJ24251`。其他比赛用平台、场次和题序构成稳定编号。旧目录沿用原来的比赛分类，[legacy.json](blog/data/legacy.json) 记录轮次和题号的对应关系。部分旧文件只有路径可考，按路径编号。归档含练习稿和多次尝试，是否通过请以 OJ 记录为准。

## 迁移题解

[小衣同学](https://blog.csdn.net/Code92007?type=blog) 和 [孤注一智](https://www.zhihu.com/people/gu-zhu-yi-zhi-44/posts) 的公开原创题解可以从本地 UTF-8 Markdown 导入。先核对作者、公开状态、题号与代码。将以下示例中的参数替换为文章信息。

```sh
python3 blog/tools/import_post.py "$ID" "$FILE" --oj codeforces \
  --source "$URL" --title "$TITLE" --date "$DATE" --tags 图论 最短路
```

- `DATE` 使用 `YYYY-MM-DD`。原始 Markdown 按字节保存。若只能取得富文本，整理为 Markdown 后加 `--format richtext`，页面会标注整理版。
- 多段程序时用 `--block 2` 选第 2 段 C++ 或 Python 程序。导入器将程序放在 `code/<平台>/solutions/<题号>__post.cpp` 或对应的 Python 文件中。没有独立程序时需要已有同题源码。
- `--replace` 仅可更新同一来源且文件哈希未变化的导入稿。人工维护的稿件请手工合并。暂未迁移的文章可以记入 [links.json](blog/data/links.json)。
- 工具只处理本地文件。原站文章检查由作者电脑上的 Codex 定时执行，依赖页面可访问和必要的登录状态。GitHub Actions 不保存作者的登录凭据。

## 本地运行与发布

使用 Python 3.10+ 和 Node.js，在仓库根目录执行以下命令。

```sh
node --check blog/web/app.js
python3 blog/tools/build.py
python3 blog/tools/check.py
python3 -m http.server 8000 --bind 127.0.0.1 --directory _site
```

打开 [本地预览](http://127.0.0.1:8000/)。构建会重建 `_site/`，仅此目录作为静态站点发布。检查变更后推送至 `master` 即会触发 Pages 发布。

- `blog/web/` 存放前端和题径题单快照 `paths.json`。点击“打开题径原站”即可在新标签页访问[题径](https://tijing.wannafly.cn/)。
- `blog/templates/` 和 `blog/csp-cpp-style/` 存放竞赛模板和码风 Skill。构建时生成 [可下载的压缩包](https://code92007.github.io/cpc/csp-cpp-style.zip)。
- `blog/tools/activity.py` 同步 [Codeforces Yzm007](https://codeforces.com/profile/Yzm007) 和 [AtCoder SSDUT_Yzm007](https://atcoder.jp/users/SSDUT_Yzm007) 的公开记录。数据取自 Codeforces API、AtCoder Problems 和 AtCoder 参赛历史。按北京时间首次 AC 去重统计解题和活跃天数。比赛统计含 Codeforces 虚拟参赛。
- GitHub Actions 每 4 小时尝试刷新，接口异常时保留上次可用数据。默认本地构建使用仓库快照，加入 `--refresh` 会联网更新本地 `blog/data/activity.json`。

## 比赛模板

[搜索模板](https://code92007.github.io/cpc/#/templates) · [双栏手册](https://code92007.github.io/cpc/xcpc-templates.pdf) · [全部 C++17 源码](https://code92007.github.io/cpc/xcpc-templates.hpp)

代码片段共用三行公共头，首次复制时可勾选「附公共头文件」。模板元数据放在 `blog/templates/index.json`。用 `python3 blog/tools/test_templates.py` 检查合并编译和算法。更新模板时用安装了 reportlab 4.2.5 的 Python 运行 `blog/tools/handbook.py`，同时提交手册和校验文件。默认字体在 macOS 上，其他系统可用 HANDBOOK_CN、HANDBOOK_BOLD、HANDBOOK_MONO 指定 TrueType 字体。发布前运行 `python3 blog/tools/handbook.py --check` 验证手册与源码一致。

## 历史文章

用 `python3 blog/tools/import_history.py records.json --dry-run` 检查经作者核实的公开文章列表。去掉 `--dry-run` 可批量合并，不覆盖已有全文。记录保留题号、题名、作者和原文地址。只拿到目录的文章提供外站原链，已还原的正文单独存为 Markdown。未能确认唯一题号的多题合集按原平台文章号保留。
