# llvm-ir-lab 项目入口

本仓库分为两个明确区域：

- `teaching/`：教学知识、课程组织、学习者画像、资料索引和学习进度。
- `practice/`：真实代码练习、Pass 实现、构建、测试、调试和实验记录。

二者通过链接互相关联，但不要把教学笔记放进实践代码目录，也不要把实际工程代码放进教学知识目录。

## 通用工作流

通用工作流通过 `workflows/` Git submodule 接入，固定在已审阅版本：

- 仓库：[Glazedbird/agent-workflows](https://github.com/Glazedbird/agent-workflows)
- 固定 commit：`174492ff65365dfb0672d318b9f08c6ccd876334`

首次克隆或初始化后执行：

```bash
git submodule update --init --recursive
```

开始学习前阅读 `workflows/AGENTS.md`、`workflows/学习/README.md`、`workflows/学习/学科适配.md`、`teaching/README.md` 与 `teaching/adapter.md`。只有本次明确要做代码实践时，再阅读 `workflows/学习/实践.md` 和 `practice/README.md`。

## 角色与流程

- **学习者**：决定目标、学习深度、是否实践，以及是否进入研究。
- **教学 Agent（ChatGPT）**：恢复学习状态，组织资料与课程，讲解、提问、设计练习，根据反馈调整教学，并维护教学区记录。
- **工程 Agent**：在用户授权的工程任务中修改实践区代码、构建和测试；将值得学习的问题交接给教学 Agent，不代替学习者完成理解。

教学时读取画像、路线、进度和相关主题知识；每次聚焦一个主要目标；根据学习者解释和练习反馈调整。不是每节理论课都需要写代码。

只有用户选择或明确要求实践时，才进入 `practice/`。实践区保存代码、构建配置、测试输入、复现命令和原始运行结果。实际运行结果必须来自真实命令输出；没有证据时标记为未验证。

## 权威文件与职责

| 内容 | 权威位置 |
|---|---|
| 项目导航 | `README.md` |
| 教学区导航 | `teaching/README.md` |
| 学习者画像 | `teaching/profile/learner.md` |
| 课程路线 | `teaching/curriculum/roadmap.md` |
| 教材与官方文档索引 | `teaching/resources/README.md` |
| 可复用主题知识 | `teaching/knowledge/` |
| 单次教学记录 | `teaching/lessons/` |
| 唯一权威学习进度 | `teaching/progress/learning-log.md` |
| 学科教学适配 | `teaching/adapter.md` |
| 实际代码与测试 | `practice/` |

课程知识记录可复用内容；课次记录实际教学；学习日志记录状态、证据和下一步；实践目录保存原始代码与运行证据。不要在多个文件重复维护同一份学习状态。

## LLVM 教学边界

教学时区分编译器理论模型、LLVM IR 语义、LLVM C++ API 和具体工具链行为。涉及 API 时核对实践环境中的 LLVM 版本。经典教材中的源语言变量分析不能不加说明地等同于 LLVM SSA Value 分析；遇到 `alloca/load/store` 时区分内存位置、指针值和内存读写依赖。

发现研究价值时先记录或推荐；未经用户选择，不自动启动研究、额外实验或论文任务。涉及通用工作流核心原则时遵循 `workflows/Human.md` 的用户最终决定权。
