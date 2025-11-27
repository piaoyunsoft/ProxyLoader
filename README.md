# ProxyLoader

一个通用的 Windows DLL 代理加载器，用于劫持和转发 DLL 函数调用。

## 功能特性

- **灵活的导出配置**：支持按函数名或序号导出函数
- **自动函数转发**：自动将函数调用转发到原始 DLL
- **32/64位支持**：同时支持 x86 和 x64 架构
- **可配置加载路径**：支持从系统目录或自定义目录加载原始 DLL
- **简单易用**：只需修改配置文件即可适配不同的目标 DLL
- **不使用ASM**：无需汇编代码，减少复杂性

## 使用方法

### 1. 配置目标 DLL

在 `ExportConfig.h` 中配置要代理的 DLL：

```cpp
// 设置目标 DLL 名称
#define TARGET_DLL_NAME L"dinput8.dll"

// 设置加载路径（true=系统目录，false=当前目录）
#define LOAD_FROM_SYSTEM_DIR true
```

### 2. 配置导出函数

使用 `EXPORTS` 宏定义需要导出的函数：

```cpp
#define EXPORTS \
    X(DirectInput8Create,    1, BY_NAME) \
    X(DllCanUnloadNow,       2, BY_NAME) \
    X(DllGetClassObject,     3, BY_NAME)
```

支持两种导出模式：
- `BY_NAME` - 按函数名导出
- `BY_ORDINAL` - 按序号导出（NONAME）

### 3. 编译和部署

1. 编译项目生成 DLL 文件
2. 将生成的 DLL 重命名为目标 DLL 名称（如 `dinput8.dll`）
3. 将其放置在目标程序的目录中

## 工作原理

1. 当目标程序加载代理 DLL 时，`DllMain` 被调用
2. ProxyLoader 从指定位置加载原始 DLL
3. 通过 JMP 指令将导出函数重定向到原始 DLL 中的对应函数
4. 所有函数调用被透明地转发到原始 DLL

## 应用场景

- DLL 劫持和注入
- 游戏或应用程序修改/扩展
- API 监控和调试
- 插件系统开发

## 注意事项

⚠️ 此工具仅供学习和研究用途。请确保遵守相关法律法规，不要用于非法目的。
