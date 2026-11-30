# llvm-ir-lab

一个以 LLVM IR 与 LLVM Pass 为主线的持续学习项目。仓库明确分为两部分：**教学知识**与**实际代码实践**。

- [teaching/](teaching/README.md)：老师组织的知识体系、课程、教材索引、学习画像和学习进度。
- [practice/](practice/README.md)：学习者实际编写、构建、运行和调试的代码练习与实验。

两部分通过链接关联，但不混放文件：教学区回答“学什么、为什么、理解到哪里”；实践区保存“实际写了什么、怎样运行、观察到什么”。

## 从这里开始

1. 阅读 [项目 Agent 入口](AGENTS.md)。
2. 初始化固定版本的通用学习工作流：`git submodule update --init --recursive`。
3. 阅读 [教学区说明](teaching/README.md)，从 [学习进度](teaching/progress/learning-log.md) 恢复当前状态。
4. 如果本次要进行代码实践，再阅读 [实践区说明](practice/README.md)。

## 当前学习续接点

第 14 课「数据流分析」Part 1 已讲解；UEVAR / VARKILL 的纸笔练习尚待学习者提交。下一步是检查练习、推导 Live Variable Analysis 方程，再手工求解含循环的 CFG。是否实现 LLVM 分析 Pass，由学习者之后决定。

## 仓库结构

```text
.
├── AGENTS.md
├── README.md
├── Makefile
├── workflows/
├── teaching/
│   ├── README.md
│   ├── adapter.md
│   ├── profile/
│   ├── curriculum/
│   ├── resources/llvm-official-docs/
│   ├── knowledge/
│   ├── lessons/
│   └── progress/
└── practice/
    ├── README.md
    └── exercises/
```

## 维护原则

- 教学知识与代码实践分区保存；课程页面可以链接实践目录，实践 README 可以反向链接知识页面。
- 主题知识记录相对稳定、可复用的概念；课次记录本次实际讲了什么、布置了什么；学习进度只维护在 `teaching/progress/learning-log.md`。
- 实践区保存原始代码、测试、命令和实验观察。没有实际日志时，不声称运行或验证成功。
- 代码存在、Agent 生成代码或一次练习通过，都不自动代表学习者已经掌握。
- 工作流通过 Git submodule 固定版本；升级前先审阅，不自动跟随上游 main。
- 不把教材整本内容复制进仓库，只保存章节索引和自主整理的笔记。
