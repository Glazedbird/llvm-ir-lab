# 第 14 课：Data-Flow Analysis（Part 1）

- 日期：2026-11-30
- 参考教材：`Engineering a Compiler`，第 9 章，重点为 9.2 节
- 主题知识：[数据流分析](../knowledge/data-flow-analysis.md)
- 状态：本次基础概念已讲解；课后练习尚未提交，不能据此判断掌握程度

## 本课目标

1. 理解数据流分析为什么建立在 CFG 之上。
2. 理解 Data-Flow Facts 是附着在 CFG 节点/边上的抽象分析信息。
3. 区分 Forward Analysis 与 Backward Analysis。
4. 理解 Live Variable Analysis 的路径语义。
5. 能够为一个基本块计算 UEVAR 和 VARKILL。

## 实际讲解范围

本次讲解覆盖数据流分析的动机、Data-Flow Facts、Forward / Backward、Live Variable Analysis 的路径语义、UEVAR / VARKILL 的定义和逐条扫描方法。概念定义、推导例子和 LLVM SSA 注意事项统一维护在[主题知识页](../knowledge/data-flow-analysis.md)。

## 课后练习（待提交）

```text
B0:
    a = b + c
    b = d
    c = a + 1
    d = 10
    e = b + d
```

请从上到下扫描，分别写出 UEVAR(B0) 和 VARKILL(B0)，并解释每个变量为什么加入或不加入相应集合。

## 本课状态与续接

- 已讲解：数据流分析动机、Data-Flow Facts、Forward / Backward、Live Variable 语义、UEVAR / VARKILL。
- 待验证：学习者能否独立计算 UEVAR / VARKILL。
- 尚未开始：LIVEIN / LIVEOUT 方程推导、循环 CFG 固定点求解、LLVM 分析 Pass 实现。
- 下一步：先检查练习答案，再决定是否进入方程推导。
