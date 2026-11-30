# 第 14 课：Data-Flow Analysis（Part 1）

- 日期：2026-11-30
- 参考教材：`Engineering a Compiler`，第 9 章，重点为 9.2 节
- 状态：已完成本次讲解；课后练习尚未提交，不能据此判断掌握程度
- 后续：推导 Live Variable Analysis 方程与固定点迭代

## 本课目标

1. 理解数据流分析为什么建立在 CFG 之上。
2. 理解 Data-Flow Facts 是附着在 CFG 节点/边上的抽象分析信息。
3. 区分 Forward Analysis 与 Backward Analysis。
4. 理解 Live Variable Analysis 的路径语义。
5. 能够为一个基本块计算 UEVAR 和 VARKILL。

## 1. 为什么需要数据流分析

编译器不仅要知道程序有哪些基本块以及它们如何跳转，还需要推理定义、使用和表达式等信息如何沿着可能的执行路径传播。典型问题包括：

- Live Variable Analysis：某个值未来是否仍可能被使用？
- Reaching Definitions：某个定义能否到达某个程序位置？
- Available Expressions：某个表达式的结果是否已经计算且仍然有效？
- Constant Propagation：某个值是否能被确定为常量？

数据流分析通常将这些问题表示为 CFG 节点或边上的事实集合，并通过方程求解。

## 2. Data-Flow Facts

Data-Flow Fact 是某种分析关心的抽象事实。集合元素的含义由具体分析决定：

- 活跃变量分析中，元素是活跃的变量/值；
- 到达定义分析中，元素是定义点；
- 可用表达式分析中，元素是表达式。

它不是程序运行时真实数据值的集合，而是编译期用于推理的抽象信息。

## 3. 前向与后向分析

- **Forward Analysis**：节点结果通常依赖 CFG 前驱节点的信息，传播方向与程序执行方向一致。典型例子：Reaching Definitions、Available Expressions。
- **Backward Analysis**：节点结果通常依赖 CFG 后继节点的信息，传播方向与程序执行方向相反。典型例子：Live Variable Analysis。

两者使用的 CFG 仍然是同一张图，区别在于方程依赖前驱还是后继。

## 4. Live Variable Analysis

一个变量在程序位置 p 处是活跃的，如果从 p 出发存在一条可能的执行路径，在该变量被重新定义之前会发生对它的使用。

关键条件：

1. 至少存在一条这样的路径（不是要求所有路径）；
2. 路径上先到达使用；
3. 在该次使用之前没有重新定义旧值。

因此，分支汇合时，只要某个后继路径需要该旧值，活跃信息就必须保留。标准活跃变量分析在后继信息汇合时使用集合并集。

## 5. UEVAR 与 VARKILL

对一个基本块从上往下扫描：

- **UEVAR**（Upward-Exposed Variables）：在本基本块中先被使用、而在本块更早位置尚未定义的变量。
- **VARKILL**：在本基本块中被定义过的变量。

扫描方法：

1. 维护已在本块中定义过的变量集合。
2. 遇到指令时，先检查其使用的变量；凡是尚未在已定义集合中的变量，加入 UEVAR。
3. 再将该指令定义的变量加入已定义集合。
4. 扫描结束后，已定义集合就是 VARKILL。

例子：

```text
B0:
    x = y + z
    y = 10
    w = x + y
```

逐条扫描：

- 第一条先使用 y、z，因此 UEVAR = {y, z}；定义 x。
- 第二条定义 y。
- 第三条使用 x、y，但二者在本块此前已经定义，不加入 UEVAR；定义 w。

最终：

- UEVAR(B0) = {y, z}
- VARKILL(B0) = {x, y, w}

注意：UEVAR 不是“本块所有被使用过的变量”；VARKILL 也不表示这些变量在块出口都一定是活跃的。

## 6. 与 Worklist 的联系

DCE 的 Worklist 处理 Instruction，并在删除指令后重新检查受影响的指令。数据流分析的 Worklist 通常处理 BasicBlock：一个块的分析集合变化后，将可能受影响的相邻块加入队列。

共同思想是：只在信息变化时传播更新，直到没有待处理的变化。数据流分析还需要明确集合方程、初始化和固定点条件。

## 7. 与 LLVM IR 的重要区别（后续展开）

本课先用教材中的源语言变量建立直觉。LLVM IR 使用 SSA 时，一个普通 SSA Value 通常只定义一次，因此 LLVM 中的活跃性分析通常针对 SSA Value，而不是直接照搬源语言中可重复赋值的变量名。

若变量仍通过 `alloca/load/store` 表示，还需要区分指针值、内存位置及读写依赖。后续结合 mem2reg 和 LLVM IR 再具体讨论，不能把本课的简化例子直接当作完整 LLVM 实现。

## 8. 课后练习（待提交）

给定基本块：

```text
B0:
    a = b + c
    b = d
    c = a + 1
    d = 10
    e = b + d
```

请从上到下扫描，分别写出：

1. UEVAR(B0)
2. VARKILL(B0)

提交答案后再检查，并解释每个变量为什么加入或不加入相应集合。

## 本课状态

- 已讲解：数据流分析动机、Data-Flow Facts、Forward / Backward、Live Variable 语义、UEVAR / VARKILL。
- 待验证：学习者能否独立计算 UEVAR / VARKILL。
- 尚未开始：LIVEIN / LIVEOUT 方程推导、循环 CFG 固定点求解、LLVM 分析 Pass 实现。
