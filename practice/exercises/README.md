# LLVM 代码练习索引

本目录保存实际代码、构建配置和测试输入。概念解释请阅读 `../../teaching/knowledge/`，课程安排和学习进度请阅读 `../../teaching/`。

| 文件 / 目录 | 主要内容 |
|---|---|
| `03_function.cpp` | Function 相关 API 与遍历 |
| `04_blocks.cpp` | BasicBlock 相关 API |
| `05_forblocks.cpp` | 基本块遍历 |
| `09_memory.cpp` | 内存相关指令 |
| `10_mem2reg.cpp` | mem2reg / SSA 相关材料 |
| `11_5_uses/` | Use 关系与 InstructionStats Pass |
| `11_pass/` | New Pass Manager 插件练习 |
| `12_simplify/` | SimpleSimplify Pass |

这些目录的存在仅说明仓库保存了对应材料，不代表当前环境下已经构建通过或学习者已经掌握。

## 运行入口

仓库根目录保留原有快捷入口：`make run`。它会委托给 `11_5_uses/` 的 Makefile。其他练习按各自目录中的 Makefile / CMakeLists.txt 运行。运行前确认 `llvm-config`、`opt`、CMake 和 LLVM 开发包版本一致。

保留每个练习原有源码、测试输入和构建配置。新增独立主题练习时附 README 记录教学知识链接和复现命令。
