# LLVM 学习路线

> 本路线是依赖关系地图，不是刚性日程。教学 Agent 应结合学习日志、学习者反馈和真实代码调整顺序、深度与课次。

## 总体目标

从能够阅读 LLVM IR 和编写简单 Pass，逐步发展到理解分析结果如何支撑优化，并能独立完成一个范围明确、可验证的小型编译器实践。

## 模块路线

### A. LLVM IR 与程序结构
- Module、Function、BasicBlock、Instruction。
- Value、User、Use 与操作数关系。
- 类型系统、常量、指令与 terminator。
- CFG、前驱/后继、支配关系的基本概念。

实践材料：`practice/exercises/03_function.cpp`、`04_blocks.cpp`、`05_forblocks.cpp`。

### B. 内存模型、SSA 与 Pass 基础
- alloca、load、store 与内存访问。
- mem2reg 的作用及其与 SSA 的关系。
- Phi 节点、支配与 SSA 构造的联系。
- New Pass Manager、Function Pass、Pass 注册、运行与结果保留。

实践材料：`practice/exercises/09_memory.cpp`、`10_mem2reg.cpp`、`11_pass/`。

### C. LLVM IR 使用关系与局部优化
- Use-Def 关系和 RAUW。
- 指令遍历、替换、删除及迭代器安全。
- 简单化简、死代码与副作用边界。
- 优化正确性：何时可以删除、替换或重写指令。

实践材料：`practice/exercises/11_5_uses/`、`practice/exercises/12_simplify/`；此前教学涉及 DCE。

### D. 数据流分析
1. 数据流分析要回答的问题；CFG 上的数据流事实。
2. 前向分析与后向分析。
3. Live Variable Analysis：UEVAR、VARKILL、LIVEIN、LIVEOUT。
4. 数据流方程、集合运算与边界条件。
5. 固定点、不动点迭代与 Worklist。
6. 在小型 CFG（包含分支和循环）上手工计算。
7. 用户选择实践后，实现一个简单的数据流分析 Pass，并用测试验证。

当前模块：第 14 课「数据流分析」Part 1。基础概念已讲解，UEVAR / VARKILL 练习待提交；尚未进入方程推导和 LLVM 实现。

### E. 后续可选专题
- Reaching Definitions、Available Expressions。
- Dominance、Dominance Frontier 与 Phi 插入。
- 常量传播与其他经典优化。
- LLVM Analysis Pass、Analysis Manager 与结果缓存/失效机制。
- 从 LLVM 文档、源码和测试用例中定位真实实现。

专题顺序由学习者兴趣、前置知识和当前目标决定，不要求全部完成。
