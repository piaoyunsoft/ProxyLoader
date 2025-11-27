// dllmain.cpp : 定义 DLL 应用程序的入口点。

#include "ProxyLoader.hpp"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		if (!ProxyLoader::Initialize())
			return FALSE;
	}

	return TRUE;
}