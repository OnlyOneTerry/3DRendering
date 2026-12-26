# 构建与测试基线

## Windows 构建

当前工程使用 CMake、Visual Studio 2022、C++17 和 vcpkg。现有配置依赖 `VCPKG_BASE_DIR` 指向 vcpkg 根目录，依赖包括 GLFW、GLM、TinyXML、log4cplus 和 FreeType。现有 `build` 目录使用 x64 Windows 工具链。

在安装依赖且设置好环境变量后，可执行以下命令。

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
Push-Location build
ctest -C Debug --output-on-failure
ctest -C Release --output-on-failure
Pop-Location
```

CPU 测试目标不创建窗口。当前顶层 CMake 仍会查找插件的完整依赖。可用 `-DBUILD_TESTING=OFF` 关闭测试目标。

## 已验证范围

- Windows x64、Visual Studio 2022、已有 vcpkg 配置的 Debug 插件、Demo 和 CPU 测试构建通过。
- Debug 的 `geometry_baseline` 和 `urdf_baseline` 通过。
- 构建存在类型转换等警告，阶段 0 未修改业务代码消除警告。
- Release 结果见 [阶段记录](phase-0-results.md)。
- Linux 构建和 GPU 画面尚未验证。

构建日志可在本地 `build/phase0-debug-build.log` 和 `build/phase0-release-build.log` 查看。生成目录不属于源码交付。
