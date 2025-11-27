/**
 * @file ProxyLoader.hpp
 * @author PiaoYun
 * @brief DLL代理加载器
 * @version 1.0
 * @date 2025-11-27
 * 
 * @copyright Copyright (c) 2025 PiaoYun
 */

#pragma once

#include "ExportConfig.h"
#include <Windows.h>

#pragma optimize("gt", on)

//==================================================
// 导出宏（名称修饰 + 序号 + NONAME）
//==================================================
#ifdef _WIN64
	#define EXPORT_WITH_NAME(name, ordinal) \
	        __pragma(comment(linker, "/export:" #name ",@" #ordinal))
	#define EXPORT_WITH_ORDINAL(name, ordinal) \
	        __pragma(comment(linker, "/export:" #name ",@" #ordinal ",NONAME"))
#else
	#define EXPORT_WITH_NAME(name, ordinal) \
	        __pragma(comment(linker, "/export:" #name "=_" #name "@0,@" #ordinal))
	#define EXPORT_WITH_ORDINAL(name, ordinal) \
	        __pragma(comment(linker, "/export:" #name "=_" #name "@0,@" #ordinal ",NONAME"))
#endif

//==================================================
// 导出函数实现
//==================================================
static volatile unsigned short g_state = 0;

// 按函数名导出
#define X_BY_NAME(name, ordinal) \
    extern "C" __declspec(noinline) \
    unsigned long __stdcall name() \
    { \
        g_state = ordinal; \
        return ordinal; \
    } \
    EXPORT_WITH_NAME(name, ordinal)

// 按序号导出
#define X_BY_ORDINAL(name, ordinal) \
    extern "C" __declspec(noinline) \
    unsigned long __stdcall name() \
    { \
        g_state = ordinal; \
        return ordinal; \
    } \
    EXPORT_WITH_ORDINAL(name, ordinal)

// 根据模式选择导出方式
#define X(name, ordinal, mode) \
    X_##mode(name, ordinal)

EXPORTS

#undef X
#undef X_BY_NAME
#undef X_BY_ORDINAL

//==================================================
// JMP 指令结构（紧凑对齐）
//==================================================
#pragma pack(push, 1)

#ifdef _WIN64
struct Jmp
{
	unsigned short op;   // FF 25
	unsigned int pad;    // 00 00 00 00
	void* dst;           // 目标地址
};
#define MAKE_JMP(dst) Jmp{ 0x25FF, 0, dst }
#else
struct Jmp
{
	unsigned char op;    // E9
	int offset;          // 相对偏移
};
inline Jmp MakeJmp(void* src, void* dst)
{
	return Jmp{ 0xE9, (int)((char*)dst - (char*)src - 5) };
}
#define MAKE_JMP(dst) MakeJmp(src, dst)
#endif

#pragma pack(pop)

//==================================================
// 函数映射条目
//==================================================
struct FunctionEntry
{
	void* addr;
	const char* name;    // 函数名（用于查找）
	WORD ordinal;        // 序号
	bool useOrdinal;     // 是否按序号查找
};

//==================================================
// 代理加载器类
//==================================================
class ProxyLoader
{
public:
	// 初始化代理加载器，加载原始 DLL 并重定向所有函数
	static bool Initialize()
	{
		// 获取原始 DLL 路径
		wchar_t path[MAX_PATH] = {0};
		if (!GetOriginalDllPath(path, MAX_PATH))
			return false;

		// 加载原始 DLL
		HMODULE h = LoadLibraryW(path);
		if (!h)
			return false;

		// 遍历函数映射表，重定向到原始函数
		FunctionEntry* funcs = GetFunctionTable();
		for (auto* p = funcs; p->addr; ++p)
		{
			FARPROC f = nullptr;
			
			// 优先按序号查找（如果标记为仅序号导出）
			if (p->useOrdinal)
			{
				f = GetProcAddress(h, MAKEINTRESOURCEA(p->ordinal));
			}
			
			// 如果序号查找失败或者不是仅序号模式，尝试按函数名查找
			if (!f && p->name)
			{
				f = GetProcAddress(h, p->name);
			}
			
			if (!f)
				continue;

			WriteJmp(p->addr, (void*)f);
		}

		return true;
	}

private:
	static void WriteJmp(void* src, void* dst)
	{
		Jmp jmp = MAKE_JMP(dst);

		DWORD old;
		if (!VirtualProtect(src, sizeof(jmp), PAGE_EXECUTE_READWRITE, &old))
			return;

		memcpy(src, &jmp, sizeof(jmp));
		VirtualProtect(src, sizeof(jmp), old, &old);
	}

	static FunctionEntry* GetFunctionTable()
	{
		static FunctionEntry g_funcs[] =
		{
			#define X(name, ordinal, mode) { (void*)&name, #name, ordinal, (mode == BY_ORDINAL) },
			EXPORTS
			#undef X
			{ nullptr, nullptr, 0, false }
		};

		return g_funcs;
	}
	
	static bool GetOriginalDllPath(wchar_t* buffer, size_t bufferSize)
	{
		if (!buffer || bufferSize < MAX_PATH)
			return false;

#if LOAD_FROM_SYSTEM_DIR
		// 从系统目录加载
		if (GetSystemDirectoryW(buffer, (UINT)bufferSize) == 0)
			return false;
#else
		// 从当前 DLL 同级目录加载
		HMODULE hm = NULL;
		if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | 
		                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		                        (LPCWSTR)&GetOriginalDllPath, &hm))
			return false;

		if (GetModuleFileNameW(hm, buffer, (DWORD)bufferSize) == 0)
			return false;

		// 移除文件名，只保留目录路径
		wchar_t* lastSlash = wcsrchr(buffer, L'\\');
		if (lastSlash)
			*lastSlash = L'\0';
		else
			return false;
#endif

		// 拼接目标 DLL 名称
		if (wcscat_s(buffer, bufferSize, L"\\") != 0)
			return false;

		if (wcscat_s(buffer, bufferSize, TARGET_DLL_NAME) != 0)
			return false;

		return true;
	}
};