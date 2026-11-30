# 教学资料索引

本目录登记教学所依据的教材、学习者提供的资料和官方参考文档。实际实验代码统一放在仓库根目录的 `practice/`。

## 核心教材

### Engineering a Compiler
- 来源：学习者在 ChatGPT 对话中提供的 PDF。
- 用途：编译器基础、分析与优化的系统性参考。
- 当前关联位置：第 9 章 Data-Flow Analysis，尤其是 9.2 节及 Live-Variable Analysis。
- 使用方式：教学时优先结合原书的概念和符号，再用小型 LLVM IR / C++ 例子补充。
- 限制：本仓库只保存章节索引和自主整理的笔记，不复制整本 PDF 或教材正文。

## 补充材料

### 理解 LLVM 与 AST
- 来源：学习者提供的 `理解 LLVM 与 AST.txt`。
- 用途：作为 LLVM、AST 和相关概念的个人补充材料。
- 具体引用章节：使用时再按实际内容补充。

### LLVM 官方文档离线副本
- 位置：[`llvm-official-docs/`](llvm-official-docs/)。
- 当前包含 New Pass Manager 和 Writing an LLVM Pass 相关文档的离线副本。
- 用途：查阅 Pass 开发接口、注册方式和官方示例。
- 注意：官方文档内容可能随 LLVM 版本变化；涉及具体 API 时应核对实践环境中的版本。
