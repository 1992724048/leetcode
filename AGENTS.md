# leetcode

## Overview

leetcode.cn 全站题目的 C++ 批量作答工程：保存全站题目清单数据、每题 C++ 解法，并通过 leetcode.cn 判题系统确认每道题通过（Accepted）。

## Architecture

- 数据流：`data/problemset.json`（全站题目清单）→ 选题 → 写解法 → 本地编译检查 → 提交 leetcode.cn 判题 → 记录结果
- 判题环境为 leetcode.cn 的 C++ 判题（clang 19 / C++23 / -O2 / AddressSanitizer，标准库头文件自动导入）
- 本地作答记录保存在 `.slim/ledger.json`（本地工作数据，不进版本库）

## Source Tree

- `data/problemset.json` — 全站题目清单（顶层对象含 `count`、`exported_at`、`total` 与 `questions` 数组；数组 4545 条，每条字段：`frontendQuestionId`、`title`、`titleCn`、`titleSlug`、`difficulty`、`status`、`paidOnly`、`topicTags`）
- `solutions/` — 每题一个目录的 C++ 解法：数字题号用 `{四位题号}-{titleSlug}/solution.cpp`（如 `0001-two-sum/solution.cpp`）；非数字题号（面试题/LCR/LCP 等）用 `{titleSlug}/solution.cpp`
- `.slim/` — 本地工作数据（计划、答题记录等；不进版本库）
- `.temp/` — 本地编译临时文件（不进版本库）

## Build

本地编译检查用 MSVC（VS 18 Enterprise，先执行 vcvars64.bat 加载环境）：

```bat
cl /nologo /std:c++20 /EHsc /W4 /WX /utf-8 /c solutions/<dir>/solution.cpp /Fo:.temp\out.obj
```

- 链表类题本地编译需用 `/FI <绝对路径>\.temp\list_node_prelude.hpp` 预置 `ListNode` 定义（`/FI` 传相对路径会按源文件目录解析报 `C1083`，须用绝对路径；该 prelude 是 `.temp\` 本地文件，不入库）
- Clean：删除 `.temp\` 内编译产物

## Test

- 无本地测试框架；以 leetcode.cn 判题结果为准（提交后轮询判题接口，Accepted 才算完成）
- 本地最低门槛：MSVC `/W4 /WX` 编译零警告；需要验证逻辑时在 `.temp/` 下写 harness 跑题目样例

## Conventions

- C++ 写法遵守全局编码规范（`standards-coding.md` 通用 + C++ 专项）：K&R 大括号强制换行、空行分组、一行一语句、命名 snake_case（类型 UpperCamelCase）、const 正确性、优先现代 C++；LeetCode 模板规定的方法签名与参数类型不可改（外部契约）
- 解法文件自行 `#include` 所需标准库头文件，保证可独立编译
- 每题写完后：本地编译零警告 → 提交判题 → Accepted 后提交 git；git 提交用 Conventional Commits（type(scope) 英文，描述中文），只含本任务文件，不 push
- 判题结果必须来自判题接口的真实返回，不得编造
- 批量推进时先查 `.slim/ledger.json` 避免重复作答；付费锁定题（paidOnly=true）跳过

## Dependencies

- 运行环境：Windows 11 + Visual Studio 18 Enterprise（MSVC cl 19.52）+ Node.js（脚本）
- 数据来源：leetcode.cn（登录态由浏览器自动化维护）
