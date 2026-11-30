# LLVM 学习记录与续接点

> 本文件是学习进度的唯一权威记录。课程笔记保存知识内容；这里仅记录学习状态、证据和下一步。

## 当前状态

- 当前主题：Data-Flow Analysis
- 当前课次：第 14 课 Part 1
- 当前深度：L1 概念理解（用户尚未另行选择更深层实践）
- 当前阶段：讲解已完成，课后练习待提交
- 下一步：检查 UEVAR / VARKILL 练习；再推导 LIVEIN / LIVEOUT 方程、手工求解含循环 CFG 的固定点，最后再决定是否开展 LLVM Pass 实践。

## 学习记录

### 2026-11-30 · 第 14 课：Data-Flow Analysis（Part 1）

- **主题**：数据流分析的动机、Data-Flow Facts、前向/后向分析、Live Variable Analysis、UEVAR / VARKILL。
- **来源**：`Engineering a Compiler` 第 9 章 9.2 节；本次教学对话。
- **已完成**：完成基础概念讲解，并提供一个基本块的 UEVAR / VARKILL 练习。
- **证据**：本次对话中的教学内容（O1）；练习答案尚未收到（无 O2 证据）。
- **理解状态**：已讲解；学习者独立计算能力待验证。不得标记为已掌握。
- **待回答问题**：练习中哪些变量属于 upward-exposed use，哪些变量在本块中被定义？
- **下一步**：先根据学习者答案反馈，再继续公式推导，不跳过本课练习直接进入 LLVM 实现。
- **课程笔记**：[14-data-flow-analysis-01.md](../lessons/14-data-flow-analysis-01.md)。

## 既有代码材料（仅表示仓库中存在材料）

- Function / BasicBlock：`03_function.cpp`、`04_blocks.cpp`、`05_forblocks.cpp`。
- Memory / mem2reg：`09_memory.cpp`、`10_mem2reg.cpp`。
- Use / Pass：`11_5_uses/`、`11_pass/`。
- 指令化简：`12_simplify/`。

这些材料的存在不自动代表相应主题已经稳定掌握。需要时回到代码、测试和学习者解释进行复核。

## 记录规则

- 每次课只追加实际发生的教学、练习、反馈和证据。
- 用户没有提交的练习标记为待完成，不猜测答案。
- 用户自述理解、一次练习通过、真实实践验证和稳定迁移分别记录。
- 课程顺序和目标变化时同步调整 `curriculum/roadmap.md`，但学习状态仍以本文件为准。
