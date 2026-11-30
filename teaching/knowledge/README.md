# 主题知识索引

主题知识页保存可跨课次复用的概念解释、定义、推导、边界条件和易错点。它们不是每次课的流水账。

## 当前主题

- [数据流分析](data-flow-analysis.md)：Data-Flow Facts、前向/后向分析、Live Variable Analysis、UEVAR 与 VARKILL。

## 维护规则

- 一项核心知识尽量维护一份主页面；后续课程补充这份页面。
- 明确区分教材中的理论模型与 LLVM IR / C++ API 的具体实现。
- 记录来源和适用范围；未核实的内容不要标成原文结论。
- 课次经过和学习者掌握状态分别放在 `../lessons/` 与 `../progress/learning-log.md`。
- 需要代码实验时链接到 `../../practice/`，不把可执行实践工程复制进知识页。
