# Minecraft DLL 注入器

一个用于将DLL文件注入到正在运行的Minecraft进程中的工具。

## 功能特性

- 自动搜索正在运行的Minecraft进程（支持Java版）
- 从`options.txt`文件读取DLL路径列表
- 将多个DLL文件注入到所有找到的Minecraft进程中
- 详细的执行日志输出

## 编译要求

- CMake 3.10 或更高版本
- C++17 兼容的编译器（MSVC、GCC、Clang）
- Windows 操作系统

## 编译步骤

### 使用CMake（推荐）

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

编译完成后，可执行文件位于 `build/Release/` 或 `build/` 目录下。

### 使用Visual Studio

1. 打开CMakeLists.txt文件
2. Visual Studio会自动配置CMake项目
3. 选择生成配置（Debug/Release）
4. 生成解决方案

## 使用方法

1. 将编译好的可执行文件放在一个目录中
2. 在同一目录下创建或编辑`options.txt`文件
3. 在`options.txt`中每行写入一个DLL文件的完整路径，例如：
   ```
   C:\path\to\mod1.dll
   D:\mods\mod2.dll
   C:\another\path\mod3.dll
   ```
4. 确保Minecraft正在运行
5. 运行可执行文件（需要管理员权限）

## options.txt 文件格式

- 每行一个DLL文件的完整路径
- 以`#`开头的行被视为注释，会被忽略
- 空行会被忽略
- 只处理以`.dll`结尾的文件路径

示例：
```
# 这是注释
C:\mods\example.dll
D:\another\mod.dll

# 另一个注释
E:\path\to\third.dll
```

## 注意事项

⚠️ **重要提示**：

1. **管理员权限**：此程序需要管理员权限才能注入DLL到其他进程
2. **杀毒软件**：某些杀毒软件可能会将此程序标记为恶意软件，因为DLL注入技术常被恶意软件使用。请确保从可信来源获取此程序
3. **Minecraft版本**：主要支持Minecraft Java版（通过javaw.exe/java.exe进程识别）
4. **DLL兼容性**：确保要注入的DLL文件与目标Minecraft版本兼容
5. **文件路径**：确保`options.txt`中的所有DLL路径都是有效的绝对路径

## 工作原理

1. 使用Windows API枚举所有进程，查找Minecraft相关进程（javaw.exe、java.exe或包含"minecraft"的进程名）
2. 读取同目录下的`options.txt`文件，解析DLL路径列表
3. 验证每个DLL文件是否存在
4. 对每个找到的Minecraft进程，使用`CreateRemoteThread`和`LoadLibraryA`进行DLL注入

## 技术细节

- 使用`CreateToolhelp32Snapshot`进行进程枚举
- 使用`CreateRemoteThread` + `LoadLibraryA`进行DLL注入
- 使用标准C++文件I/O读取配置文件

## 许可证

本项目仅供学习和研究使用。请遵守相关法律法规，不要用于非法用途。
