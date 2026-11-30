# llvm-ir-lab

一个以 LLVM IR 和 LLVM Pass 为主线的持续学习项目。

本仓库不只是代码练习集合，也保存课程组织、知识笔记、练习证据和学习进度。目标是逐步形成对 LLVM IR、编译器分析与优化机制的理解，并能在合适的范围内独立阅读、实现和验证简单 Pass。

## 从这里开始

1. 阅读 [项目 Agent 入口](AGENTS.md)。
2. 初始化固定版本的通用学习工作流：`git submodule update --init --recursive`。
3. 阅读 [学习者画像](profile/learner.md) 和 [课程路线](curriculum/roadmap.md)。
4. 从 [学习进度与续接点](progress/learning-log.md) 确认当前状态。
5. 按需打开 [课程笔记](lessons/) 和 [资料索引](resources/README.md)。

## 当前学习状态

权威状态只记录在 [progress/learning-log.md](progress/learning-log.md)。课程路线是可调整的地图，不是必须按顺序完成的打卡清单。

当前续接点：第 14 课「数据流分析」Part 1 已讲解；UEVAR / VARKILL 练习尚待学习者提交。下一步是推导 Live Variable Analysis 方程，再手工求解含循环的 CFG，之后再决定是否实现 LLVM 分析 Pass。

## 仓库结构

```text
.
├── AGENTS.md
├── README.md
├── workflows/                 # agent-workflows 固定版本 submodule
├── profile/
│   └── learner.md
├── curriculum/
│   └── roadmap.md
├── resources/
│   └── README.md
├── teaching/
│   └── adapter.md
├── lessons/                   # 可复用课程内容
├── progress/
│   └── learning-log.md        # 唯一权威进度记录
├── 03_function.cpp
├── 04_blocks.cpp
├── 05_forblocks.cpp
├── 09_memory.cpp
├── 10_mem2reg.cpp
├── 11_5_uses/
├── 11_pass/
├── 12_simplify/
└── html/                       # LLVM 官方文档离线副本
```

目录按实际需要增加，不预建空的 practice、prototype 或 research 目录。代码实验继续沿用现有代码目录；当某个概念确实需要独立原型时，再按通用实践规范创建。

## 维护约定

- 每次教学结束后，按真实反馈更新学习日志；没有提交的练习保持“待完成”，不推断掌握。
- 课程笔记保留知识、推导、示例和易错点；学习日志只保留状态、证据和下一步。
- 代码、测试、日志是原始证据，文档引用它们，不复制或伪造结果。
- 工作流版本通过 submodule commit 固定；升级前先审阅，不直接追随上游 main。
- 不把教材整本内容复制进仓库，只记录章节、页码、链接和自己的学习笔记。
