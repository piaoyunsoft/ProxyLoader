#pragma once

//==================================================
// DLL 配置
//==================================================
#define TARGET_DLL_NAME L"dinput8.dll"

// DLL 加载位置配置
// true  = 从系统目录加载 (默认: C:\Windows\System32\)
// false = 从当前 DLL 同级目录加载
#define LOAD_FROM_SYSTEM_DIR true

//==================================================
// COM导出函数特殊处理
//==================================================
#define WIN32_LEAN_AND_MEAN

//==================================================
// 导出模式标记（使用枚举值）
//==================================================
enum ExportMode
{
	BY_NAME = 0,     // 按函数名导出
	BY_ORDINAL = 1   // 仅按序号导出（NONAME）
};

//==================================================
// 导出函数定义（支持混合模式）
//==================================================
// 格式说明：
// - 按函数名导出: X(FunctionName, ordinal, BY_NAME)
// - 按序号导出:   X(FunctionName, ordinal, BY_ORDINAL)
//==================================================
#define EXPORTS \
    X(DirectInput8Create,    1, BY_NAME) \
    X(DllCanUnloadNow,       2, BY_NAME) \
    X(DllGetClassObject,     3, BY_NAME) \
    X(DllRegisterServer,     4, BY_NAME) \
    X(DllUnregisterServer,   5, BY_NAME) \
    X(GetdfDIJoystick,       6, BY_NAME)

//==================================================
// 示例：混合导出模式
//==================================================
// #define EXPORTS \
//     X(PublicFunction,  1, BY_NAME)     // 有函数名
//     X(Ordinal_2,       2, BY_ORDINAL)  // 仅序号（NONAME）
//     X(AnotherFunc,     3, BY_NAME)     // 有函数名
//     X(Ordinal_10,     10, BY_ORDINAL)  // 仅序号（NONAME）
