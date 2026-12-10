# AGENTS.md

《MagicEvolution_TestingGround》（魔法进化试验场）——**类幸存者（Survivor-like）+ 法术编程**玩法游戏。

本文件面向所有在本仓库中工作的 AI 编码代理与人类贡献者，定义**不可协商的环境约束、构建流程与工程约定**。

优先级：本文件 > 其他局部说明 > 通用最佳实践。若本文件与代码现状冲突，以代码现状为准，但需在改动说明中标注差异，不要默默绕过。

## 1. 技术栈与硬性约束

| 项目 | 规定 |
| --- | --- |
| 语言 | C++23（`CMAKE_CXX_STANDARD 23`，`CMAKE_CXX_EXTENSIONS OFF`，禁用 GNU 扩展） |
| 构建系统 | CMake ≥ 3.20 + Ninja |
| 依赖管理 | vcpkg **清单模式**（`vcpkg.json`），三元组 `x64-mingw-static` |
| 开发环境 | WSL2 / Ubuntu 终端 |
| 目标平台 | Windows x86_64（PE32+），交付物为 `.exe` |
| 编译方式 | WSL 中用 `x86_64-w64-mingw32-g++` **交叉编译**；**不使用 MSVC，也不在 Windows 侧编译** |

硬性要求：

- 依赖一律写进 `vcpkg.json`。禁止把第三方源码拷进仓库，禁止用 `FetchContent` / `git submodule` / 手工下载绕过 vcpkg。
- `vcpkg.json` 固定 `builtin-baseline`。
- vcpkg 使用 WSL 中的 Linux vcpkg 而不是 Windows 宿主机中的程序。
- 交付的 `.exe` 必须能在**干净的 Windows 机器**上直接运行：不得依赖 `libstdc++-6.dll`、`libgcc_s_seh-1.dll`、`libwinpthread-1.dll`。

## 2. 构建、运行与产物自检

所有命令都在 **WSL 终端**中执行。

### 2.1 环境准备

确保已安装 CMake 和 vckpg，并确保已设置环境变量 `$VCPKG_ROOT`。

### 2.2 配置与编译

```bash
rm -rf build

cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DVCPKG_CHAINLOAD_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/toolchains/mingw.cmake" \
  -DVCPKG_TARGET_ARCHITECTURE=x64 \
  -DVCPKG_TARGET_TRIPLET=x64-mingw-static \
  -DCMAKE_BUILD_TYPE=Release

cmake --build build
```

- `CMAKE_TOOLCHAIN_FILE` 指向 **vcpkg**，真正的编译器选择由 `VCPKG_CHAINLOAD_TOOLCHAIN_FILE` 里的 `mingw.cmake` 完成（它负责找 `x86_64-w64-mingw32-gcc/g++/windres` 并套用三元组参数）。不要改成直接指向 mingw 工具链，否则 vcpkg 装的库不会被自动发现。
- 编译产物始终使用 `Release` 版本，开发使用面向控制台的调试输出。
- 改动 `vcpkg.json` 后，重跑上面这条 `cmake` 配置命令即可，vcpkg 会增量安装。

### 2.3 运行

```bash
./build/MagicEvolution_TestingGround.exe
```

WSL 的 WSLInterop 会把这个 PE 转发给 Windows 执行（已实测可正常输出并返回 0）。但要注意：**进程的工作目录是 Windows 侧路径**，从 WSL 启动与在资源管理器中双击启动的 CWD 可能不同。因此运行时资源定位必须基于可执行文件自身路径（`std::filesystem`），不要依赖相对 CWD 的裸路径。

### 2.4 产物自检（每次改动构建配置后必做）

```bash
x86_64-w64-mingw32-objdump -p build/MagicEvolution_TestingGround.exe | grep "DLL Name" | sort -u
```

输出应**只含 Windows 自带 DLL**（当前基线：`KERNEL32.dll`、`msvcrt.dll`）。若出现 `libstdc++-6.dll` 之类，说明静态链接失效，需要在目标上加 `target_link_options(... PRIVATE -static)`（或 `-static-libgcc -static-libstdc++`）并重新自检。

## 3. 目录与代码约定

### 3.1 目录结构

```text
|-CMakeLists.txt
|-vcpkg.json
|-src/
  |-main.cpp
```

### 3.2 编码风格

**命名**

| 种类 | 规则 | 示例 |
| --- | --- | --- |
| 类型、枚举类型 | 大驼峰 | `MenuPage`、`MenuAction` |
| 枚举值 | 大驼峰 | `MenuAction::StartGame` |
| 函数、方法 | **小写 + 下划线** | `load_ui_font()`、`handle_event()` |
| 普通变量（局部、全局） | **小写 + 下划线** | `exe_dir`、`total_height` |
| 私有成员变量 | **`m_` + 小写 + 下划线** | `m_window_size`、`m_buttons` |
| 编译期常量 | **全大写 + 下划线** | `WINDOW_WIDTH`、`BUTTON_GAP` |
| 命名空间 | **与 `src/` 下一级目录同名** | `core`、`menu` |
| 文件名 | 小写 + 下划线 | `menu_page.cpp` |

**命名空间**

- 有名命名空间取 `src/` 下的一级目录名：`src/core/` → `core`，`src/menu/` → `menu`。`src/` 根目录下的文件（如 `main.cpp`）不额外套命名空间。
- 匿名命名空间写在文件作用域、**有名命名空间之前**（即有名命名空间之外），用于放置仅本文件可见的辅助函数与常量。
- 禁止 `using namespace xxx;`，统一写 `xxx::`。

**格式**

- 所有语句块的左大括号**必须独立成行**（Allman 风格）：函数、分支（`if` / `else` / `switch`）、循环（`for` / `while` / `do`）、命名空间、类型定义（`class` / `struct` / `enum`）。
- 单条语句的 `if-else` 分支体可省略大括号，省略时正文另起一行并缩进；循环体始终不可省略大括号。
- 聚合初始化（`std::array{...}`、`sf::Color{...}`）的大括号属于初始化列表，不受上一条限制。

**注释**

- 文档注释（描述类型、函数、成员的注释）统一用 `/** ... */` 块注释风格，内容用中文。
- 函数体内的行内说明用 `//`。
- 注释说明「为什么」，不复述代码。

**其他**

- RAII 管理资源，禁止裸 `new` / `delete`；优先 `std::unique_ptr`、`std::span`、`std::string_view`。
- 优先 `const` / `constexpr`；避免宏（平台条件编译除外）。
- 跨模块错误用 `std::expected` 返回，不让异常穿过模块边界。
- 所有文件 UTF-8 无 BOM、LF 换行。
