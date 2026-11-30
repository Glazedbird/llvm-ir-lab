# 数据流分析（Data-Flow Analysis）

> 本页是跨课次复用的主题知识。第 14 课的实际教学范围和待完成练习见 [课次记录](../lessons/14-data-flow-analysis-01.md)。

## 1. 要解决什么问题

编译器不仅需要知道程序有哪些基本块以及它们如何跳转，还需要推理定义、使用和表达式等信息如何沿着可能的执行路径传播。数据流分析将这些问题表示为 CFG 节点或边上的抽象事实，并通过方程求解。

典型问题包括 Live Variable Analysis、Reaching Definitions、Available Expressions 和 Constant Propagation。

## 2. Data-Flow Facts

Data-Flow Fact 是某种分析关心的抽象事实。集合元素的含义由具体分析决定：活跃变量分析中表示活跃变量/值；到达定义分析中表示定义点；可用表达式分析中表示表达式。它不是程序运行时真实数据值的集合，而是编译期用于推理的抽象信息。

## 3. 前向分析与后向分析

- **Forward Analysis**：节点结果通常依赖 CFG 前驱节点的信息，传播方向与程序执行方向一致。典型例子：Reaching Definitions、Available Expressions。
- **Backward Analysis**：节点结果通常依赖 CFG 后继节点的信息，传播方向与程序执行方向相反。典型例子：Live Variable Analysis。

两者使用同一张 CFG，区别在于分析方程依赖前驱还是后继。

## 4. Live Variable Analysis

一个变量在程序位置 p 处是活跃的，如果从 p 出发存在一条可能的执行路径，在该变量被重新定义之前会发生对它的使用。只要求存在一条这样的路径；在该次使用之前若旧值先被重新定义，则旧值不再因该次使用而活跃。分支汇合时，只要某个后继路径需要该旧值，活跃信息就必须保留；标准活跃变量分析在后继信息汇合时使用集合并集。

## 5. UEVAR 与 VARKILL

对一个基本块从上往下扫描：

- **UEVAR**（Upward-Exposed Variables）：在本基本块中先被使用、而在本块更早位置尚未定义的变量。
- **VARKILL**：在本基本块中被定义过的变量。

扫描时维护本块已定义变量集合。遇到指令先检查使用：尚未在已定义集合中的变量加入 UEVAR；再将该指令定义的变量加入已定义集合。扫描结束后，该集合就是 VARKILL。

例子：

```text
B0:
    x = y + z
    y = 10
    w = x + y
```

第一条先使用 y、z，因此 UEVAR = {y, z}，并定义 x；第二条定义 y；第三条使用的 x、y 已在本块定义，不加入 UEVAR，并定义 w。

最终 UEVAR(B0) = {y, z}，VARKILL(B0) = {x, y, w}。

## 6. 与 LLVM IR 的关系

本页先用经典教材中的源语言变量模型建立直觉。LLVM IR 使用 SSA 时，一个普通 SSA Value 通常只定义一次，因此 LLVM 中的活跃性分析通常针对 SSA Value，而不是直接照搬源语言中可重复赋值的变量名。

若变量仍通过 `alloca/load/store` 表示，还需要区分指针值、内存位置及读写依赖。后续应结合 mem2reg 和具体 LLVM IR 再讨论。不要把本页的简化变量例子直接当作完整 LLVM 实现。

## 7. 后续知识（尚未在当前课次展开）

- LIVEIN / LIVEOUT 数据流方程。
- 边界条件、初始化与集合汇合。
- 固定点与 Worklist 迭代。
- 含分支和循环 CFG 的手工求解。
- LLVM Analysis Pass 的实现与验证。

这些内容在实际教学完成后再补充，不能仅因列在此处就视为已学。
