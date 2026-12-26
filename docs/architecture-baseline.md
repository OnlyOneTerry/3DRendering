# 工程架构基线

## 范围

本基线覆盖当前 Windows 插件和 Demo 的源码结构、CPU 测试以及构建结果。GPU 画面和交互需要窗口环境验证，见 [手工回归清单](manual-regression.md)。公开函数的完整名称和位置见 [接口清单](api-inventory.md)。

## 模块与依赖

| 模块 | 入口 | 当前职责 |
|---|---|---|
| 插件接口 | `include/rp_3d_plugin_interface.h`、`src/rp_3d_plugin_interface.cpp` | 导出函数、参数转换、全局场景和窗口启动 |
| 场景调度 | `painterEngine/PainterScene` | 渲染循环、对象容器、命令队列、输入、选择和测量调度 |
| 视图 | `painterEngine/PainterViewer` | 相机、投影、四视图帧缓冲与合成 |
| 对象创建 | `painterEngine/GraphicCreator` | 分配 ID，创建图元和组合对象，加入场景 |
| 图元 | `painterEngine/GraphicItem*`、`GraphicObject` | 几何数据、变换、显示属性、GPU 缓冲和绘制 |
| 机器人 | `urdfParse/UrdfParser`、`GraphicUrdfModel` | 解析 URDF，组织 Link 和 Joint，更新模型变换 |
| 交互 | `Operator3D`、`MeasureTool`、`CapturePointManager` | 操作器、测量、特征点捕捉 |
| 拾取 | `PickingTexture`、`PickingTriangle`、`GeometryMath` | GPU 拾取缓冲、射线和几何计算 |
| 资源 | `src/load_resource.cpp`、`resources/`、`shaders/` | 内置资源释放、字体和着色器文件 |

主要调用关系为 `rpEngine*` → `g_scene` → `PainterScene`。场景持有或引用视图、图元、模型、网格和交互对象。图元同时包含 CPU 数据和 OpenGL 操作。`PainterScene` 根据 `ItemType` 选择 Shader 并提交绘制。

## 生命周期与帧流程

1. `rpEngineInit3dPlugin()` 初始化 GLFW、日志并调用 `loadResource()`。
2. `rpEngineCreateWindow()` 创建场景并启动分离线程。附加窗口使用 `rpEngineAttachWindow()`，Windows 分支处理父窗口关系。
3. 窗口环境初始化调用 `initWindow()`、加载 GLAD，再调用 `initScene()` 配置 Shader、视图、网格、操作器和拾取缓冲。
4. `PainterScene::run()` 处理队列，按视图绘制，交换缓冲并轮询事件。四视图分别绘制后合成。
5. 循环结束后调用 `exitToClear()`。`rpEngineExit()` 和 `rpEngineReleaseResource()` 分别提供退出与释放入口，现有实现的线程结束和销毁顺序需要在后续阶段统一。

## 调用语义与对象生命周期

现有 API 是全局单实例接口。头文件声明不能直接判断操作何时完成。以下示例记录当前实现，供后续统一时对照。

| 调用 | 当前路径 | 需要关注的行为 |
|---|---|---|
| `rpEngineAddSinglePoint` | `addPointThread()` → `GraphicCreator::addPoint()` → 队列初始化 GPU 数据 | 对象加入场景发生在提交命令之前，返回 ID 不代表 GPU 初始化已经完成 |
| `rpEngineSetObjectColor` | 直接调用 `PainterScene::setObjectColor()` | 调用线程直接访问场景 |
| `rpEngineSetObjectColorRGBA` | 直接调用场景的带颜色分量版本 | 调用线程直接访问场景 |
| `rpEngineSetObjectsColor` | `setObjectsColorThread()` 提交队列 | 队列捕获数组指针，参数生命周期问题记录在已知问题中 |
| `rpEngineGetObjectColor` | 直接查询场景 | 当前实现成功后仍返回未找到 |
| `rpEngineExit` / `rpEngineReleaseResource` | 分别请求退出和删除全局场景 | 宿主调用顺序需结合线程结束状态核对 |

对象 ID 由 `GraphicCreator::createId()` 分配。场景使用多个容器保存图元、模型、坐标系和工具。部分组合对象拥有子图元，删除时需遵守其现有归属关系。当前线程约定尚未统一，表内行为不作为线程安全保证。

## 已知问题与阶段边界

- Shader 映射中存在共享指针，析构逐项删除，存在重复释放。
- 批量改色命令引用调用方释放后的临时颜色数组，ID 数组也未复制。
- 模型改色分支判断了错误变量，颜色查询返回值异常。
- 四视图和拾取缓冲重建时未完整释放旧 GPU 资源。
- 普通绘制、透明和操作器共用 OpenGL 状态，透明排序与状态恢复需要回归验证。
- 分离线程、全局场景和直接访问混用，关闭与并发调用行为需要统一。

阶段 0 仅记录问题并增加测试入口。上述业务问题留待阶段 1 及后续阶段处理。

## 测试边界

`geometry_baseline` 覆盖点距离、叉积、射线与平面及三角形相交、包围盒和四视图坐标映射。`urdf_baseline` 覆盖基础 Link、Mesh、旋转关节、限制值和无效 XML。两者均不创建 OpenGL 上下文。它们记录现有正常路径，尚未覆盖所有边界和机器人运动学。
