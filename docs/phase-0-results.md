# 阶段 0 执行记录

## 完成内容

- 梳理模块、帧流程、线程入口与对象生命周期，见 [架构基线](architecture-baseline.md)。
- 根据公开头文件生成 157 个接口声明的名称和行号清单，见 [接口清单](api-inventory.md)。分组按名称生成，执行语义仅对架构文档列出的代表接口逐项核对。
- 增加 CTest 入口和两个不创建窗口的 CPU 测试程序。
- 建立 [手工回归清单](manual-regression.md) 和 [构建说明](build-baseline.md)。

## 验证结果

| 项目 | 结果 |
|---|---|
| Windows x64 Debug 插件与 Demo | 编译通过 |
| Windows x64 Release 插件与 Demo | 编译通过 |
| Debug CPU 测试 | 2 / 2 通过 |
| Release CPU 测试 | 2 / 2 通过 |
| GPU 画面及交互 | 尚未执行 |
| Linux 构建 | 尚未执行 |

使用现有 `build` 目录、Visual Studio 2022 和 vcpkg 配置。Release 构建日志中出现类型转换、未引用变量等警告，其中主要为 C4244、C4305、C4267。日志保存在本地 `build/phase0-debug-build.log` 和 `build/phase0-release-build.log`。Debug 日志为测试目标加入后的增量构建，不能用于统计全量警告。

## 本阶段变更范围

只修改 CMake 的测试入口并新增测试、文档和接口清单生成脚本。渲染、线程、资源和插件业务代码保持原样。已知问题留到阶段 1 修复。

后续如批准阶段 1，建议先为批量改色、模型改色、颜色查询和资源销毁补充针对性回归，再逐项修复。涉及 GPU 生命周期的验证仍需桌面环境。
